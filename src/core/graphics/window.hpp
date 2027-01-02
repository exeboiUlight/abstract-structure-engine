#pragma once

#include <array>
#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

namespace ASE {
    class Window {
        private:
            GLFWwindow* window = nullptr;

            std::array<bool, GLFW_KEY_LAST + 1> held{};
            std::array<bool, GLFW_KEY_LAST + 1> justPressed{};
            std::array<bool, GLFW_KEY_LAST + 1> justReleased{};

            static void resizing(GLFWwindow *window, int width, int height);
            static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

        public:
            Window(int width, int height, const char* title);
            ~Window();

            void setTitle(const char* title);

            bool isClosed();
            void startFrame();
            void endFrame();
            glm::vec2 getSize();

            bool isKeyDown(int key) const;
            bool isKeyPressed(int key) const;
            bool isKeyReleased(int key) const;

            void setVSync(bool state);
    };
}