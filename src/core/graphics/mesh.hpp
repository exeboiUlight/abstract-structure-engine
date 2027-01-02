#pragma once

#include <vector>
#include <cstdint>
#include <glad/gl.h>

#include <glm/glm.hpp>

namespace ASE {

    enum class MeshRenderType {
        triangle = GL_TRIANGLES,
        triangleFan = GL_TRIANGLE_FAN,
        triangleStrip = GL_TRIANGLE_STRIP,
    };

    struct Vertex3D {
        glm::vec3 pos;
        glm::vec3 normal;
        glm::vec2 texCoord;
    };

    struct Mesh3D {

        GLsizei countVertex = 0;

        unsigned int VAO = 0;
        unsigned int VBO = 0;
        unsigned int EBO = 0;

        Mesh3D() = default;
        Mesh3D(const std::vector<ASE::Vertex3D>& vertices, const std::vector<unsigned int>& indeces);
        Mesh3D(const std::vector<ASE::Vertex3D>& vertices);
        Mesh3D(const Mesh3D&) = delete;
        Mesh3D& operator=(const Mesh3D&) = delete;
        Mesh3D(Mesh3D&& other) noexcept;
        Mesh3D& operator=(Mesh3D&& other) noexcept;
        ~Mesh3D();
        void Draw(ASE::MeshRenderType type = ASE::MeshRenderType::triangleFan) const;
    };

    struct Vertex2D {
        glm::vec2 pos;
        glm::vec2 texCoord;
    };

    struct Mesh2D {

        GLsizei countVertex = 0;

        unsigned int VAO = 0;
        unsigned int VBO = 0;
        // unsigned int EBO;

        Mesh2D() = default;
        Mesh2D(const std::vector<ASE::Vertex2D>& vertices);
        Mesh2D(const Mesh2D&) = delete;
        Mesh2D& operator=(const Mesh2D&) = delete;
        Mesh2D(Mesh2D&& other) noexcept;
        Mesh2D& operator=(Mesh2D&& other) noexcept;
        ~Mesh2D();
        void Draw(ASE::MeshRenderType type = ASE::MeshRenderType::triangleFan) const;
    };
};