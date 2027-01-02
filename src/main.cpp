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
#include <core/ecs/mesh/2D/sprite.hpp>
#include <core/ecs/mesh/2D/text.hpp>


#define LEGENDARY_MUSIC "48bb90af8e1e401.mp3"

int main(void) {
    using Clock = std::chrono::steady_clock;

    ASE::Window window(1200, 600, "abstract structure engine");
    window.setVSync(0);

    ASE::AudioInit audio;
    ASE::AudioCreate music(LEGENDARY_MUSIC);
    music.SetVolume(0.1);
    music.SetLoop(true);
    // music.Play();

    ASE::Shader shader("shaders/base3D.frag", "shaders/base3D.vert");
    ASE::Shader shader2("shaders/base2D.frag", "shaders/base2D.vert");

    shader.setInt("ourTexture", 0);

    glClearColor(0.1, 0.1, 0.1, 1);

    auto last = Clock::now();
    auto FPSold = Clock::now();

    ASE::Model model("./shrek_dancing.glb", "./", true);
    ASE::Sprite2D sprite("void.png", true);

    sprite.pos = {-0.8, 0.8};
    sprite.size = {0.01, 0.01};
    sprite.shade = &shader2;

    sprite.Init();

    ASE::Text text("Pekin-Regular4.otf", "Hello, engine");

    text.shade = &shader2;
    text.pos = {-0.8, -0.8};
    text.size = {0.2, 0.2};

    text.Init();

    float rot = 0;

    int FPScurrent = 0;
    int FPS = 0;

    while (window.isClosed()) {

        FPScurrent+=1;

        auto FPSlast = Clock::now();

        std::chrono::duration<float> FPStime = FPSlast-FPSold;

        if (FPStime.count() >= 1) {
            FPSold = Clock::now();
            FPS = FPScurrent;
            FPScurrent = 0;
        }

        window.startFrame();

        shader.Use();
        glm::mat4 proj = glm::perspective(glm::radians(70.0f), window.getSize().x/window.getSize().y, 0.01f, 10000.0f);
        glm::mat4 ortho = glm::ortho(-window.getSize().x/window.getSize().y, window.getSize().x/window.getSize().y, -1.0f, 1.0f, -1.0f, 1.0f);
        shader.setMat4("proj", proj);

        glm::mat4 position = glm::translate(glm::mat4(1.0f), {0.0f, 0.0f, -5.0f});
        glm::mat4 rotate = glm::rotate(glm::mat4(1.0f), glm::radians(rot), {1.0f, 1.0f, 1.0f});
        shader.setMat4("model", position*rotate);

        model.Draw();
        
        // for (int i = 0; i < 100; i++) {
        //     for (int j = 0; j < 100; j++) {
        //         sprite.pos = {i*(sprite.size[0]*2), j*(sprite.size[1]*2)};
        //         sprite.Draw(ortho);
        //     }
        // }

        // sprite.Draw(ortho);

        text.content = std::to_string(FPS);
        text.Draw(ortho);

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