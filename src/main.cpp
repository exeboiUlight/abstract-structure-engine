#include <iostream>
#include <chrono>
#include <core/graphics/mesh.hpp>
#include <core/graphics/shader.hpp>
#include <core/graphics/window.hpp>
#include <core/ecs/assets/textures/texture.hpp>
#include <core/ecs/audio/audio.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <core/input/keyboard.hpp>
#include <core/ecs/mesh/3D/model.hpp>

#define LEGENDARY_MUSIC "48bb90af8e1e401.mp3"

int main(void) {
    using Clock = std::chrono::steady_clock;

    ASE::Window window(1200, 600, "abstract structure engine");

    ASE::AudioInit audio;
    ASE::AudioCreate music(LEGENDARY_MUSIC);
    music.SetLoop(true);
    music.Play();

    ASE::Shader shader("shaders/base3D.frag", "shaders/base3D.vert");

    shader.Use();
    shader.setInt("ourTexture", 0);

    ASE::Mesh3D mesh({
        ASE::Vertex3D{glm::vec3{-1, 1, 0}, glm::vec3{1, 0, 0}, glm::vec2{0, 1}},
        ASE::Vertex3D{glm::vec3{1, 1, 0}, glm::vec3{0, 1, 0}, glm::vec2{1, 1}},
        ASE::Vertex3D{glm::vec3{1, -1, 0}, glm::vec3{0, 0, 1}, glm::vec2{1, 0}},
        ASE::Vertex3D{glm::vec3{-1, -1, 0}, glm::vec3{0, 0, 1}, glm::vec2{0, 0}},
    });

    // ASE::Texture tex("health_icon.png", ASE::TextureType::repeat, ASE::Filter::Nearest);

    glClearColor(0.1, 0.1, 0.1, 1);

    auto last = Clock::now();

    ASE::Model model("./shrek_dancing.glb", "./", true);

    float rot = 0;

    while (window.isClosed()) {
        window.startFrame();

        glm::mat4 proj = glm::perspective(glm::radians(70.0f), window.getSize().x/window.getSize().y, 0.01f, 10000.0f);
        shader.setMat4("proj", proj);

        glm::mat4 position = glm::translate(glm::mat4(1.0f), {0.0f, 0.0f, -5.0f});
        glm::mat4 rotate = glm::rotate(glm::mat4(1.0f), glm::radians(rot), {1.0f, 1.0f, 1.0f});
        shader.setMat4("model", position*rotate);

        // tex.Bind(0);

        shader.Use();
        // mesh.Draw();
        model.Draw();

        window.endFrame();

        auto now = Clock::now();
        std::chrono::duration<float> dt = now - last;
        last = now;

        float deltaTime = dt.count();

        if (window.isKeyDown((int)ASE::Keyboard::W)) {
            rot += 100 * deltaTime;
        }

        window.setTitle(std::to_string(deltaTime).c_str());
    }

    glfwTerminate();
    return 0;
}