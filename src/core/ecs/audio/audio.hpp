#pragma once
#include <AL/al.h>
#include <AL/alc.h>
#include <vector>
#include <cstdint>
#include <glm/glm.hpp>
#include <iostream>

namespace ASE {
    struct AudioInit {
        ALCdevice* device = nullptr;
        ALCcontext* context = nullptr;

        AudioInit();
        ~AudioInit();

        void SetListenerPosition(const glm::vec3& pos);
        void SetListenerVelocity(const glm::vec3& vel);
        void SetListenerDirection(const glm::vec3& dir);
    };

    struct AudioCreate {
        unsigned int buffer = 0;
        unsigned int source = 0;
        int channels = 0;
        int sampleRate = 0;
        float duration = 0;

        AudioCreate(const char* path);
        ~AudioCreate();

        void Play();
        void Pause();
        void Stop();
        bool IsPlaying() const;

        void SetVolume(float volume);
        void SetPitch(float pitch);
        void SetLoop(bool loop);
        void SetRelative(bool relative);
        void SetPosition(const glm::vec3& pos);
        void SetVelocity(const glm::vec3& vel);
        void SetDirection(const glm::vec3& dir);
        float GetDuration() const;
    };
};
