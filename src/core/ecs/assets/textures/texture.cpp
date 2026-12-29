#define STB_IMAGE_IMPLEMENTATION
#include <core/ecs/assets/textures/texture.hpp>
#include <iostream>

ASE::Texture::Texture(const char* path, ASE::TextureType type, ASE::Filter filter) {
    texture = 0;

    unsigned char* data = stbi_load(path, &width, &height, NULL, STBI_rgb_alpha);
    if (!data) {std::cout << "ERROR! TEXTURE NOT LOADED: " << path; return;}

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, (GLint)type);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, (GLint)type);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, (GLint)filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, (GLint)filter);

    if (type == ASE::TextureType::CLAMP_TO_BORDER) {
        float borderColor[] = {0, 0, 0, 1};
        glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
    }

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

    std::cout << width;
    std::cout << "\n";
    std::cout << height;

    stbi_image_free(data);
}

ASE::Texture::~Texture() {
    if (texture) glDeleteTextures(1, &texture);
}

void ASE::Texture::Bind(unsigned int unit) {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, texture);
}
