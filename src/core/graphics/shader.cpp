#include <core/graphics/shader.hpp>

ASE::Shader::Shader(const char* fragment, const char* vertex) {

    // load shader files
    std::ifstream f;
    f.open(fragment, std::ios::binary | std::ios::ate);

    std::streamsize size = f.tellg();
    f.tellg();

    f.seekg(0, std::ios::beg);

    std::vector<char> _frag(size);

    if (!f.read(_frag.data(), size)) {
        std::cout << "fuck you about shader!";
    }

    std::ifstream v;
    v.open(vertex, std::ios::binary | std::ios::ate);

    std::streamsize size2 = v.tellg();
    v.tellg();

    v.seekg(0, std::ios::beg);

    std::vector<char> _vert(size2);

    if (!v.read(_vert.data(), size2)) {
        std::cout << "fuck you about shader!";
    }

    // in this shaders binding

    // fragment
    unsigned int fragmentShader;
    const char* __frag = _frag.data();

    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &__frag, NULL);
    glCompileShader(fragmentShader);

    // vertex
    unsigned int vertexShader;
    const char* __vert = _vert.data();

    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &__vert, NULL);
    glCompileShader(vertexShader);

    // programm
    shaderProgramm = glCreateProgram();

    glAttachShader(shaderProgramm, fragmentShader);
    glAttachShader(shaderProgramm, vertexShader);
    glLinkProgram(shaderProgramm);

    // clean up whole shaders
    glDetachShader(shaderProgramm, vertexShader);
    glDetachShader(shaderProgramm, fragmentShader);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

ASE::Shader::~Shader() {
    glDeleteProgram(shaderProgramm);
}

void ASE::Shader::Use() {
    glUseProgram(shaderProgramm);
}