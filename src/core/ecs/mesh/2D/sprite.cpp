#include <core/ecs/mesh/2D/sprite.hpp>

ASE::Sprite2D::Sprite2D(const char* path, bool isPixel) {
    mesh = ASE::Mesh2D({
        ASE::Vertex2D({-1,  1}, {0, 1}),
        ASE::Vertex2D({ 1,  1}, {1, 1}),
        ASE::Vertex2D({ 1, -1}, {1, 0}),
        ASE::Vertex2D({-1, -1}, {0, 0}),
    });

    ASE::Filter type;

    if (isPixel) {
        type = ASE::Filter::Nearest;
    } else {
        type = ASE::Filter::Linear;
    }

    texture = ASE::Texture(path, ASE::TextureType::repeat, type, true);
}

void ASE::Sprite2D::Init() {
    shade->Use();
    shade->setInt("ourTexture", 0);
}

void ASE::Sprite2D::Draw(const glm::mat4& proj) {

    glm::mat4 _pos = glm::translate(glm::mat4(1.0f), {pos.x, pos.y, 0});
    glm::mat4 _rot = glm::rotate(glm::mat4(1.0f), rot, {0, 0, 1});
    glm::mat4 _size = glm::scale(glm::mat4(1.0f), {size.x, size.y, 1});

    shade->Use();
    shade->setMat4("proj", proj);
    shade->setMat4("model", _pos * _rot * _size);

    texture.Bind(0);
    mesh.Draw();
}