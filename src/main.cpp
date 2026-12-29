#include <iostream>
#include <chrono>
#include <core/graphics/mesh.hpp>
#include <core/graphics/shader.hpp>
#include <core/graphics/window.hpp>
#include <core/ecs/assets/textures/texture.hpp>

int main(void)
{

    using Clock = std::chrono::steady_clock;

    ASE::Window window(1200, 600, "abstract structure engine");

    ASE::Shader shader("shaders/base.frag", "shaders/base.vert");

    shader.Use();
    shader.setInt("ourTexture", 0);

    ASE::Mesh3D mesh({
        ASE::Vertex3D{glm::vec3{-1, 1, 0}, glm::vec3{1, 0, 0}, glm::vec2{-1, 1}},
        ASE::Vertex3D{glm::vec3{1, 1, 0}, glm::vec3{0, 1, 0}, glm::vec2{1, 1}},
        ASE::Vertex3D{glm::vec3{1, -1, 0}, glm::vec3{0, 0, 1}, glm::vec2{1, -1}},
        ASE::Vertex3D{glm::vec3{-1, -1, 0}, glm::vec3{0, 0, 1}, glm::vec2{-1, -1}},
    });

    ASE::Texture tex("health_icon.png", ASE::TextureType::repeat);

    glClearColor(0.1, 0.1, 0.1, 1);

    auto last = Clock::now();

    while (window.isClosed()) {
        window.startFrame();

        tex.Bind(0);

        shader.Use();
        mesh.Draw();

        window.endFrame();

        auto now = Clock::now();
        std::chrono::duration<float> dt = now - last;
        last = now;

        float deltaTime = dt.count();

        // window.setTitle(std::to_string(deltaTime).c_str());
    }

    glfwTerminate();
    return 0;
}