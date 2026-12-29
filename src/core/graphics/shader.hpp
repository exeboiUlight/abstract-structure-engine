#pragma once

#include <iostream>
#include <vector>
#include <fstream>
#include <glad/gl.h>

namespace ASE {
    struct Shader {
        unsigned int shaderProgramm;

        Shader(const char* fragment, const char* vertex);
        ~Shader();
        void Use();
    };
};