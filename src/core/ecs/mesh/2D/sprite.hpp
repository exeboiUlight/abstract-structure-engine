#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <core/graphics/mesh.hpp>
#include <core/graphics/shader.hpp>
#include <core/ecs/assets/textures/texture.hpp>

namespace ASE {
    struct Sprite2D {

        ASE::Mesh2D mesh;
        ASE::Shader* shade;
        ASE::Texture texture;

        glm::vec2 pos = {0, 0};
        glm::vec2 size = {1, 1};
        float rot = 0;

        Sprite2D(const char* path, bool isPixel);
        void Init();
        void Draw(const glm::mat4& proj);
    };
};
