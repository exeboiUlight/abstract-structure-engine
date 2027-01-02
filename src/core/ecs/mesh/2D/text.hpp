#pragma once

#include <map>
#include <string>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <core/graphics/mesh.hpp>
#include <core/graphics/shader.hpp>
#include <core/ecs/assets/textures/texture.hpp>
#include <ft2build.h>
#include FT_FREETYPE_H

namespace ASE {
    struct Glyph {
        glm::vec2 uv0 = {0, 0};
        glm::vec2 uv1 = {0, 0};
        glm::ivec2 size = {0, 0};
        glm::ivec2 bearing = {0, 0};
        unsigned int advance = 0;
    };

    struct Text {
        ASE::Mesh2D mesh;
        ASE::Shader* shade = nullptr;
        ASE::Texture texture;

        glm::vec2 pos = {0, 0};
        glm::vec2 size = {1, 1};
        float rot = 0;

        std::string content = "";
        glm::vec3 color = {1, 1, 1};

        FT_Library lib = nullptr;
        FT_Face face = nullptr;
        std::map<char, Glyph> glyphs;
        unsigned int fontSize = 48;

        std::string built = "";

        Text(const char* path, const std::string& text = "", unsigned int fontSize = 48);
        ~Text();

        void Init();
        void Draw(const glm::mat4& proj);
        void build();
    };
};
