#include <core/graphics/window.hpp>

ASE::Window::Window(int width, int height, const char* title) {
    if (!glfwInit()) { std::cout << "ERROR! GLFW NOT INIT!!!"; return; }
    window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (!window) glfwTerminate();

    glfwMakeContextCurrent(window);

    glfwSetWindowUserPointer(window, this);
    glfwSetKeyCallback(window, &ASE::Window::keyCallback);
    glfwSetFramebufferSizeCallback(window, &ASE::Window::resizing);

    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return;
    }

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

ASE::Window::~Window() {
    glfwTerminate();
}

void ASE::Window::setTitle(const char* title) {
    glfwSetWindowTitle(window, title);
}

bool ASE::Window::isClosed() {
    return !glfwWindowShouldClose(window);
}

void ASE::Window::startFrame() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void ASE::Window::endFrame() {
    glfwSwapBuffers(window);

    justPressed.fill(false);
    justReleased.fill(false);
    glfwPollEvents();
}

void ASE::Window::resizing(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);
}

void ASE::Window::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key < 0 || key > GLFW_KEY_LAST) return;

    auto* self = static_cast<ASE::Window*>(glfwGetWindowUserPointer(window));
    if (!self) return;

    if (action == GLFW_PRESS) {
        self->held[key] = true;
        self->justPressed[key] = true;
    } else if (action == GLFW_RELEASE) {
        self->held[key] = false;
        self->justReleased[key] = true;
    }
}

bool ASE::Window::isKeyDown(int key) const {
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return held[key];
}

bool ASE::Window::isKeyPressed(int key) const {
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return justPressed[key];
}

bool ASE::Window::isKeyReleased(int key) const {
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return justReleased[key];
}

glm::vec2 ASE::Window::getSize() {
    int width, height;
    glfwGetWindowSize(window, &width, &height);
    return {width, height};
}

void ASE::Window::setVSync(bool state) {
    glfwSwapInterval(state);
}