#define STB_IMAGE_IMPLEMENTATION
#include <core/ecs/assets/textures/texture.hpp>
#include <iostream>

// Sets wrap/filter parameters and returns true if mipmaps need to be generated after upload.
static bool applyTextureParameters(ASE::TextureType type, ASE::Filter filter) {
    GLint minFilter = (GLint)filter;
    GLint magFilter = GL_LINEAR;
    bool needsMipmaps = false;

    switch (minFilter) {
        case GL_NEAREST:
            magFilter = GL_NEAREST;
            break;
        case GL_LINEAR:
            magFilter = GL_LINEAR;
            break;
        case GL_NEAREST_MIPMAP_NEAREST:
        case GL_NEAREST_MIPMAP_LINEAR:
            magFilter = GL_NEAREST;
            needsMipmaps = true;
            break;
        case GL_LINEAR_MIPMAP_NEAREST:
        case GL_LINEAR_MIPMAP_LINEAR:
            magFilter = GL_LINEAR;
            needsMipmaps = true;
            break;
        default:
            minFilter = GL_LINEAR;
            magFilter = GL_LINEAR;
            break;
    }

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, (GLint)type);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, (GLint)type);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);

    if (type == ASE::TextureType::CLAMP_TO_BORDER) {
        float borderColor[] = {0, 0, 0, 1};
        glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
    }

    return needsMipmaps;
}

ASE::Texture::Texture(int width, int height, const unsigned char* pixels, ASE::TextureType type, ASE::Filter filter)
    : width(width), height(height) {
    texture = 0;

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    const bool needsMipmaps = applyTextureParameters(type, filter);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    if (needsMipmaps) glGenerateMipmap(GL_TEXTURE_2D);
}

ASE::Texture::Texture(const unsigned char* bytes, size_t size, ASE::TextureType type, ASE::Filter filter, bool flipVertically) {
    texture = 0;
    width = 0;
    height = 0;

    stbi_set_flip_vertically_on_load(flipVertically);

    unsigned char* data = stbi_load_from_memory(bytes, (int)size, &width, &height, NULL, STBI_rgb_alpha);
    if (!data) {
        std::cout << "ERROR! TEXTURE NOT DECODED: " << stbi_failure_reason() << std::endl;
        width = 0;
        height = 0;
        return;
    }

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    const bool needsMipmaps = applyTextureParameters(type, filter);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    if (needsMipmaps) glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
}

ASE::Texture::Texture(const char* path, ASE::TextureType type, ASE::Filter filter, bool flipVertically) {
    texture = 0;
    width = 0;
    height = 0;

    stbi_set_flip_vertically_on_load(flipVertically);

    unsigned char* data = stbi_load(path, &width, &height, NULL, STBI_rgb_alpha);
    if (!data) {
        std::cout << "ERROR! TEXTURE NOT LOADED: " << path << " (" << stbi_failure_reason() << ")" << std::endl;
        width = 0;
        height = 0;
        return;
    }

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    const bool needsMipmaps = applyTextureParameters(type, filter);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    if (needsMipmaps) glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
}

ASE::Texture::~Texture() {
    if (texture) glDeleteTextures(1, &texture);
}

void ASE::Texture::Bind(unsigned int unit) {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, texture);
}

ASE::Texture::Texture(ASE::Texture&& other) noexcept
    : texture(other.texture), width(other.width), height(other.height) {
    other.texture = 0;
    other.width = 0;
    other.height = 0;
}

ASE::Texture& ASE::Texture::operator=(ASE::Texture&& other) noexcept {
    if (this != &other) {

        glDeleteTextures(1, &texture);

        texture = other.texture;
        width = other.width;
        height = other.height;
        other.texture = 0;
        other.width = 0;
        other.height = 0;
    }
    return *this;
}
