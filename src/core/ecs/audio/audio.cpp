#define MINIMP3_IMPLEMENTATION
#include <core/ecs/audio/audio.hpp>
#include <minimp3.h>
#include <stb_vorbis.h>

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <string>

static std::string GetExtension(const char* path) {
    std::string str(path);
    size_t dot = str.find_last_of('.');
    if (dot == std::string::npos) return "";

    std::string ext = str.substr(dot + 1);
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return (char)std::tolower(c); });
    return ext;
}

static bool LoadFile(const char* path, std::vector<uint8_t>& data) {
    std::ifstream f;
    f.open(path, std::ios::binary | std::ios::ate);
    if (!f.is_open()) { std::cout << "ERROR! AUDIO FILE NOT OPENED: " << path << std::endl; return false; }

    std::streamsize size = f.tellg();
    f.seekg(0, std::ios::beg);

    if (size <= 0) { std::cout << "ERROR! AUDIO FILE EMPTY: " << path << std::endl; return false; }

    data.resize(static_cast<size_t>(size));
    if (!f.read(reinterpret_cast<char*>(data.data()), size)) {
        std::cout << "ERROR! AUDIO FILE NOT READ: " << path << std::endl;
        return false;
    }
    return true;
}

static bool DecodeMp3(const char* path, std::vector<int16_t>& pcm, int& channels, int& sampleRate) {
    std::vector<uint8_t> data;
    if (!LoadFile(path, data)) return false;

    mp3dec_t mp3d;
    mp3dec_init(&mp3d);

    mp3dec_frame_info_t info{};
    mp3d_sample_t frame[MINIMP3_MAX_SAMPLES_PER_FRAME];

    size_t offset = 0;
    bool gotInfo = false;

    while (offset < data.size()) {
        int available = static_cast<int>(data.size() - offset);
        int samples = mp3dec_decode_frame(&mp3d, data.data() + offset, available, frame, &info);

        if (info.frame_bytes <= 0) break;
        offset += info.frame_bytes;

        if (samples <= 0) continue;

        if (!gotInfo) {
            channels = info.channels;
            sampleRate = info.hz;
            gotInfo = true;
        }

        pcm.insert(pcm.end(), frame, frame + samples * info.channels);
    }

    if (!gotInfo) { std::cout << "ERROR! MP3 NOT DECODED: " << path << std::endl; return false; }
    return true;
}

static bool DecodeOgg(const char* path, std::vector<int16_t>& pcm, int& channels, int& sampleRate) {
    int ch = 0;
    int rate = 0;
    short* output = nullptr;

    int samples = stb_vorbis_decode_filename(path, &ch, &rate, &output);
    if (samples < 0 || !output) { std::cout << "ERROR! OGG NOT DECODED: " << path << std::endl; return false; }

    channels = ch;
    sampleRate = rate;
    pcm.assign(output, output + static_cast<size_t>(samples) * ch);

    std::free(output);

    if (pcm.empty()) { std::cout << "ERROR! OGG EMPTY: " << path << std::endl; return false; }
    return true;
}

ASE::AudioInit::AudioInit() {
    device = alcOpenDevice(NULL);
    if (!device) { std::cout << "ERROR! AUDIO DEVICE NOT OPENED" << std::endl; return; }

    context = alcCreateContext(device, NULL);
    if (!context) {
        std::cout << "ERROR! AUDIO CONTEXT NOT CREATED" << std::endl;
        alcCloseDevice(device);
        device = nullptr;
        return;
    }

    if (!alcMakeContextCurrent(context)) {
        std::cout << "ERROR! AUDIO CONTEXT NOT CURRENT" << std::endl;
        alcDestroyContext(context);
        context = nullptr;
        alcCloseDevice(device);
        device = nullptr;
    }
}

ASE::AudioInit::~AudioInit() {
    if (context) {
        if (alcGetCurrentContext() == context) alcMakeContextCurrent(NULL);
        alcDestroyContext(context);
        context = nullptr;
    }
    if (device) {
        alcCloseDevice(device);
        device = nullptr;
    }
}

void ASE::AudioInit::SetListenerPosition(const glm::vec3& pos) {
    alListener3f(AL_POSITION, pos.x, pos.y, pos.z);
}

void ASE::AudioInit::SetListenerVelocity(const glm::vec3& vel) {
    alListener3f(AL_VELOCITY, vel.x, vel.y, vel.z);
}

void ASE::AudioInit::SetListenerDirection(const glm::vec3& dir) {
    ALfloat orientation[6] = {dir.x, dir.y, dir.z, 0.0f, 1.0f, 0.0f};
    alListenerfv(AL_ORIENTATION, orientation);
}

ASE::AudioCreate::AudioCreate(const char* path) {
    buffer = 0;
    source = 0;
    channels = 0;
    sampleRate = 0;
    duration = 0;

    if (!alcGetCurrentContext()) { std::cout << "ERROR! AUDIO CONTEXT NOT CREATED" << std::endl; return; }

    std::vector<int16_t> pcm;
    std::string ext = GetExtension(path);

    bool ok = false;
    if (ext == "ogg") {
        ok = DecodeOgg(path, pcm, channels, sampleRate);
    } else if (ext == "mp3") {
        ok = DecodeMp3(path, pcm, channels, sampleRate);
    } else {
        std::cout << "ERROR! AUDIO FORMAT NOT SUPPORTED: " << path << std::endl;
    }

    if (!ok || pcm.empty()) return;
    if (channels < 1 || channels > 2) {
        std::cout << "ERROR! AUDIO CHANNELS NOT SUPPORTED: " << channels << std::endl;
        return;
    }

    ALenum format = (channels == 1) ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16;

    alGenBuffers(1, &buffer);
    if (!buffer) { std::cout << "ERROR! AUDIO BUFFER NOT CREATED: " << path << std::endl; return; }

    alBufferData(buffer, format, pcm.data(), static_cast<ALsizei>(pcm.size() * sizeof(int16_t)), sampleRate);
    if (alGetError() != AL_NO_ERROR) {
        std::cout << "ERROR! AUDIO BUFFER NOT FILLED: " << path << std::endl;
        alDeleteBuffers(1, &buffer);
        buffer = 0;
        return;
    }

    alGenSources(1, &source);
    if (!source) {
        std::cout << "ERROR! AUDIO SOURCE NOT CREATED: " << path << std::endl;
        alDeleteBuffers(1, &buffer);
        buffer = 0;
        return;
    }

    alSourcei(source, AL_BUFFER, buffer);
    if (alGetError() != AL_NO_ERROR) {
        std::cout << "ERROR! AUDIO SOURCE NOT FILLED: " << path << std::endl;
        alDeleteSources(1, &source);
        alDeleteBuffers(1, &buffer);
        source = 0;
        buffer = 0;
        return;
    }

    duration = static_cast<float>(pcm.size() / channels) / static_cast<float>(sampleRate);
}

ASE::AudioCreate::~AudioCreate() {
    if (!alcGetCurrentContext()) return;

    if (source) {
        alSourceStop(source);
        alSourcei(source, AL_BUFFER, 0);
        alDeleteSources(1, &source);
        source = 0;
    }
    if (buffer) {
        alDeleteBuffers(1, &buffer);
        buffer = 0;
    }
}

void ASE::AudioCreate::Play() {
    if (!source) return;

    ALint state = AL_STOPPED;
    alGetSourcei(source, AL_SOURCE_STATE, &state);

    if (state == AL_PLAYING) return;
    if (state == AL_PAUSED) { alSourcePlay(source); return; }

    alSourceRewind(source);
    alSourcePlay(source);
}

void ASE::AudioCreate::Pause() {
    if (!source) return;
    alSourcePause(source);
}

void ASE::AudioCreate::Stop() {
    if (!source) return;
    alSourceStop(source);
    alSourceRewind(source);
}

bool ASE::AudioCreate::IsPlaying() const {
    if (!source) return false;

    ALint state = AL_STOPPED;
    alGetSourcei(source, AL_SOURCE_STATE, &state);
    return state == AL_PLAYING;
}

void ASE::AudioCreate::SetVolume(float volume) {
    if (!source) return;
    alSourcef(source, AL_GAIN, volume);
}

void ASE::AudioCreate::SetPitch(float pitch) {
    if (!source) return;
    alSourcef(source, AL_PITCH, pitch);
}

void ASE::AudioCreate::SetLoop(bool loop) {
    if (!source) return;
    alSourcei(source, AL_LOOPING, loop ? AL_TRUE : AL_FALSE);
}

void ASE::AudioCreate::SetRelative(bool relative) {
    if (!source) return;
    alSourcei(source, AL_SOURCE_RELATIVE, relative ? AL_TRUE : AL_FALSE);
}

void ASE::AudioCreate::SetPosition(const glm::vec3& pos) {
    if (!source) return;
    alSource3f(source, AL_POSITION, pos.x, pos.y, pos.z);
}

void ASE::AudioCreate::SetVelocity(const glm::vec3& vel) {
    if (!source) return;
    alSource3f(source, AL_VELOCITY, vel.x, vel.y, vel.z);
}

void ASE::AudioCreate::SetDirection(const glm::vec3& dir) {
    if (!source) return;
    alSource3f(source, AL_DIRECTION, dir.x, dir.y, dir.z);
}

float ASE::AudioCreate::GetDuration() const {
    return duration;
}
