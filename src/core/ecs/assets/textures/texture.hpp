#pragma once

#include <stb_image.h>
#include <glad/gl.h>

namespace ASE {

    enum class TextureType {
        repeat          = GL_REPEAT,
        mirror          = GL_MIRRORED_REPEAT,
        clamp_to_edge   = GL_CLAMP_TO_EDGE,
        CLAMP_TO_BORDER = GL_CLAMP_TO_BORDER,
    };

    enum class Filter {
        Linear                  = GL_LINEAR,
        Nearest                 = GL_NEAREST,
        LinearMipmapNearest     = GL_LINEAR_MIPMAP_NEAREST,
        LinearMipmapLinear      = GL_LINEAR_MIPMAP_LINEAR,
        NearestMipmapNearest    = GL_NEAREST_MIPMAP_NEAREST,
        NearestMipmapLinear     = GL_NEAREST_MIPMAP_LINEAR,
    };

    struct Texture {
        unsigned int texture = 0;
        int width = 0;
        int height = 0;

        Texture() = default;
        Texture(const char* path, ASE::TextureType type, ASE::Filter filter = ASE::Filter::Linear, bool flipVertically = true);
        Texture(const unsigned char* bytes, size_t size, ASE::TextureType type, ASE::Filter filter = ASE::Filter::Linear, bool flipVertically = true);
        Texture(int width, int height, const unsigned char* pixels, ASE::TextureType type, ASE::Filter filter = ASE::Filter::Linear);
        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;
        Texture(Texture&& other) noexcept;
        Texture& operator=(Texture&& other) noexcept;
        ~Texture();

        void Bind(unsigned int unit = 0);
    };
};
