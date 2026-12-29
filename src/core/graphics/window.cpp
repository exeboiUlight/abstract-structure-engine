#include <core/graphics/window.hpp>

ASE::Window::Window(int width, int height, const char* title) {
    if (!glfwInit()) {std::cout << "ERROR! GLFW NOT INIT!!!"; return;}
    window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (!window) glfwTerminate();

    glfwMakeContextCurrent(window);

    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return;
    }

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND);
}

ASE::Window::~Window() {
    glfwTerminate();
    return;
}

void ASE::Window::setTitle(const char* title) {
    glfwSetWindowTitle(window, title);
}

bool ASE::Window::isClosed() {
    return !glfwWindowShouldClose(window);
}

void ASE::Window::startFrame() {
    glClear(GL_COLOR_BUFFER_BIT);
    glfwSetFramebufferSizeCallback(window, ASE::Window::resizing);
}

void ASE::Window::endFrame() {
    glfwSwapBuffers(window);
    glfwPollEvents();
}

void ASE::Window::resizing(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);
}
