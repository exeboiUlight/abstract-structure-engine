#pragma once

#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

namespace ASE {
    class Window {
        private:
            GLFWwindow* window;

            static void resizing(GLFWwindow *window, int width, int height);

        public:
            Window(int width, int height, const char* title);
            ~Window();

            void setTitle(const char* title);

            bool isClosed();
            void startFrame();
            void endFrame();
    };
};