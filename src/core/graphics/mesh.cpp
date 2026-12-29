#include <core/graphics/mesh.hpp>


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

ASE::Mesh3D::~Mesh3D() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void ASE::Mesh3D::Draw(ASE::MeshRenderType type) {
    glBindVertexArray(VAO);

    glDrawArrays((GLenum)type, 0, countVertex);
}
