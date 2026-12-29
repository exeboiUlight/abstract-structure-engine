#pragma once

#include <vector>
#include <cstdint>
#include <glad/gl.h>

#include <glm/glm.hpp>

namespace ASE {
    struct Vertex3D {
        glm::vec3 pos;
        glm::vec3 normal;
        glm::vec2 texCoord;
    };

    struct Texture {
        unsigned int id;
        uint16_t type;
    };

    struct Mesh3D {

        GLsizei countVertex;

        unsigned int VAO;
        unsigned int VBO;
        // unsigned int EBO;

        Mesh3D(const std::vector<ASE::Vertex3D>& vertices);
        ~Mesh3D();
        void Draw();
    };
};