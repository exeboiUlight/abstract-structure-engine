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
        Near    = GL_LINEAR,
        Nearest = GL_NEAREST,
    };

    struct Texture {
        unsigned int texture;
        int width;
        int height;

        Texture(const char* path, ASE::TextureType type, ASE::Filter filter = ASE::Filter::Near);
        ~Texture();

        void Bind(unsigned int unit = 0);
    };
};
