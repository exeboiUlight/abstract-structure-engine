#include <core/graphics/mesh.hpp>
#include <iostream>

ASE::Mesh2D::Mesh2D(const std::vector<ASE::Vertex2D>& vertices) {

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(ASE::Vertex3D), vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, false, sizeof(ASE::Vertex3D), reinterpret_cast<const void *>(offsetof(ASE::Vertex3D, pos)));
    glVertexAttribPointer(1, 2, GL_FLOAT, false, sizeof(ASE::Vertex3D), reinterpret_cast<const void *>(offsetof(ASE::Vertex3D, texCoord)));

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);

    countVertex = vertices.size();
}

ASE::Mesh2D::Mesh2D(ASE::Mesh2D&& other) noexcept
    : countVertex(other.countVertex), VAO(other.VAO), VBO(other.VBO) {
    other.countVertex = 0;
    other.VAO = 0;
    other.VBO = 0;
}

ASE::Mesh2D& ASE::Mesh2D::operator=(ASE::Mesh2D&& other) noexcept {
    if (this != &other) {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        countVertex = other.countVertex;
        VAO = other.VAO;
        VBO = other.VBO;
        other.countVertex = 0;
        other.VAO = 0;
        other.VBO = 0;
    }
    return *this;
}

ASE::Mesh2D::~Mesh2D() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void ASE::Mesh2D::Draw(ASE::MeshRenderType type) const {
    glBindVertexArray(VAO);

    glDrawArrays((GLenum)type, 0, countVertex);
}

ASE::Mesh3D::Mesh3D(const std::vector<ASE::Vertex3D>& vertices, const std::vector<unsigned int>& indeces) {

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indeces.size()*sizeof(unsigned int), indeces.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(ASE::Vertex3D), vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, false, sizeof(ASE::Vertex3D), reinterpret_cast<const void *>(offsetof(ASE::Vertex3D, pos)));
    glVertexAttribPointer(1, 3, GL_FLOAT, false, sizeof(ASE::Vertex3D), reinterpret_cast<const void *>(offsetof(ASE::Vertex3D, normal)));
    glVertexAttribPointer(2, 2, GL_FLOAT, false, sizeof(ASE::Vertex3D), reinterpret_cast<const void *>(offsetof(ASE::Vertex3D, texCoord)));

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);

    countVertex = indeces.size();
}

ASE::Mesh3D::Mesh3D(const std::vector<ASE::Vertex3D>& vertices) {

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(ASE::Vertex3D), vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, false, sizeof(ASE::Vertex3D), reinterpret_cast<const void *>(offsetof(ASE::Vertex3D, pos)));
    glVertexAttribPointer(1, 3, GL_FLOAT, false, sizeof(ASE::Vertex3D), reinterpret_cast<const void *>(offsetof(ASE::Vertex3D, normal)));
    glVertexAttribPointer(2, 2, GL_FLOAT, false, sizeof(ASE::Vertex3D), reinterpret_cast<const void *>(offsetof(ASE::Vertex3D, texCoord)));

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);

    countVertex = vertices.size();
}

ASE::Mesh3D::Mesh3D(ASE::Mesh3D&& other) noexcept
    : countVertex(other.countVertex), VAO(other.VAO), VBO(other.VBO), EBO(other.EBO) {
    other.countVertex = 0;
    other.VAO = 0;
    other.VBO = 0;
    other.EBO = 0;
}

ASE::Mesh3D& ASE::Mesh3D::operator=(ASE::Mesh3D&& other) noexcept {
    if (this != &other) {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        if (EBO != 0) glDeleteBuffers(1, &EBO);
        countVertex = other.countVertex;
        VAO = other.VAO;
        VBO = other.VBO;
        EBO = other.EBO;
        other.countVertex = 0;
        other.VAO = 0;
        other.VBO = 0;
        other.EBO = 0;
    }
    return *this;
}

ASE::Mesh3D::~Mesh3D() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    if (EBO != 0) glDeleteBuffers(1, &EBO);
}

void ASE::Mesh3D::Draw(ASE::MeshRenderType type) const {
    glBindVertexArray(VAO);

    if (EBO == 0) {
        glDrawArrays((GLenum)type, 0, countVertex);
    } else {
        glDrawElements((GLenum)type, countVertex, GL_UNSIGNED_INT, NULL);
    }
}
