#include <core/graphics/shader.hpp>

#include <glm/gtc/type_ptr.hpp>

ASE::Shader::Shader(const char* fragment, const char* vertex) {
    shaderProgramm = 0;

    // load shader files
    std::ifstream f;
    f.open(fragment, std::ios::binary | std::ios::ate);
    if (!f.is_open()) {
        std::cout << "ERROR! SHADER FILE NOT OPENED: " << fragment << std::endl;
        return;
    }

    std::streamsize size = f.tellg();
    f.seekg(0, std::ios::beg);

    // +1 so the source is always null-terminated for glShaderSource
    std::vector<char> _frag(static_cast<size_t>(size) + 1, '\0');

    if (!f.read(_frag.data(), size)) {
        std::cout << "ERROR! SHADER FILE NOT READ: " << fragment << std::endl;
    }

    std::ifstream v;
    v.open(vertex, std::ios::binary | std::ios::ate);
    if (!v.is_open()) {
        std::cout << "ERROR! SHADER FILE NOT OPENED: " << vertex << std::endl;
        return;
    }

    std::streamsize size2 = v.tellg();
    v.seekg(0, std::ios::beg);

    std::vector<char> _vert(static_cast<size_t>(size2) + 1, '\0');

    if (!v.read(_vert.data(), size2)) {
        std::cout << "ERROR! SHADER FILE NOT READ: " << vertex << std::endl;
    }

    // in this shaders binding

    // fragment
    unsigned int fragmentShader;
    const char* __frag = _frag.data();

    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &__frag, NULL);
    glCompileShader(fragmentShader);
    GLint ok = 0;
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &ok);
    if (!ok) { char log[2048]; glGetShaderInfoLog(fragmentShader, sizeof(log), NULL, log); std::cout << "FRAG ERROR: " << log << std::endl; }

    // vertex
    unsigned int vertexShader;
    const char* __vert = _vert.data();

    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &__vert, NULL);
    glCompileShader(vertexShader);
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &ok);
    if (!ok) { char log[2048]; glGetShaderInfoLog(vertexShader, sizeof(log), NULL, log); std::cout << "VERT ERROR: " << log << std::endl; }

    // programm
    shaderProgramm = glCreateProgram();

    glAttachShader(shaderProgramm, fragmentShader);
    glAttachShader(shaderProgramm, vertexShader);
    glLinkProgram(shaderProgramm);
    glGetProgramiv(shaderProgramm, GL_LINK_STATUS, &ok);
    if (!ok) { char log[2048]; glGetProgramInfoLog(shaderProgramm, sizeof(log), NULL, log); std::cout << "LINK ERROR: " << log << std::endl; }

    // clean up whole shaders
    glDetachShader(shaderProgramm, vertexShader);
    glDetachShader(shaderProgramm, fragmentShader);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

ASE::Shader::Shader(ASE::Shader&& other) noexcept
    : shaderProgramm(other.shaderProgramm) {
    other.shaderProgramm = 0;
}

ASE::Shader& ASE::Shader::operator=(ASE::Shader&& other) noexcept {
    if (this != &other) {
        glDeleteProgram(shaderProgramm);
        shaderProgramm = other.shaderProgramm;
        other.shaderProgramm = 0;
    }
    return *this;
}

ASE::Shader::~Shader() {
    if (shaderProgramm != 0) glDeleteProgram(shaderProgramm);
}

void ASE::Shader::Use() {
    glUseProgram(shaderProgramm);
}

void ASE::Shader::setFloat(const char* name, const float pos) {
    glUniform1f(glGetUniformLocation(shaderProgramm, name), pos);
}
void ASE::Shader::setInt(const char* name, const int pos) {
    glUniform1i(glGetUniformLocation(shaderProgramm, name), pos);
}
void ASE::Shader::setBool(const char* name, const bool pos) {
    glUniform1i(glGetUniformLocation(shaderProgramm, name), pos);
}

void ASE::Shader::setVec4(const char* name, const glm::vec4& pos) {
    glUniform4f(glGetUniformLocation(shaderProgramm, name), pos.x, pos.y, pos.z, pos.w);
}
void ASE::Shader::setVec3(const char* name, const glm::vec3& pos) {
    glUniform3f(glGetUniformLocation(shaderProgramm, name), pos.x, pos.y, pos.z);
}
void ASE::Shader::setVec2(const char* name, const glm::vec2& pos) {
    glUniform2f(glGetUniformLocation(shaderProgramm, name), pos.x, pos.y);
}

void ASE::Shader::setMat4(const char* name, const glm::mat4& pos) {
    glUniformMatrix4fv(glGetUniformLocation(shaderProgramm, name), 1, false, glm::value_ptr(pos));
}
