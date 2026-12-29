#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <core/graphics/mesh.hpp>
#include <core/graphics/shader.hpp>
#include <core/graphics/window.hpp>

int main(void)
{
    ASE::Window window(1200, 600, "abstract structure engine");

    ASE::Shader shader("shaders/base.frag", "shaders/base.vert");

    ASE::Mesh3D mesh({
        ASE::Vertex3D{glm::vec3{0, 1, 0}, glm::vec3{1, 0, 0}, glm::vec2{0, 0}},
        ASE::Vertex3D{glm::vec3{1, -1, 0}, glm::vec3{0, 1, 0}, glm::vec2{0, 0}},
        ASE::Vertex3D{glm::vec3{-1, -1, 0}, glm::vec3{0, 0, 1}, glm::vec2{0, 0}},
    });

    glClearColor(0.1, 0.1, 0.1, 1);
    while (window.isClosed()) {
        window.startFrame();

        shader.Use();
        mesh.Draw();

        window.endFrame();
    }

    glfwTerminate();
    return 0;
}