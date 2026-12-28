#include <core/graphics/mesh.hpp>


ASE::Mesh3D::Mesh3D(std::vector<ASE::Vertex3D> vertices) {
    glGenBuffers(1, &VBO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(ASE::Vertex3D), vertices.data(), GL_STATIC_DRAW);
}