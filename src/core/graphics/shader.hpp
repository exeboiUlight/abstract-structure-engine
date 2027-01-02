#pragma once

#include <iostream>
#include <vector>
#include <fstream>
#include <glad/gl.h>
#include <glm/glm.hpp>

namespace ASE {
    struct Shader {
        unsigned int shaderProgramm = 0;

        Shader() = default;
        Shader(const char* fragment, const char* vertex);
        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;
        Shader(Shader&& other) noexcept;
        Shader& operator=(Shader&& other) noexcept;
        ~Shader();
        void Use();

        void setFloat(const char* name, const float pos);
        void setInt(const char* name, const int pos);
        void setBool(const char* name, const bool pos);

        void setVec4(const char* name, const glm::vec4& pos);
        void setVec3(const char* name, const glm::vec3& pos);
        void setVec2(const char* name, const glm::vec2& pos);

        void setMat4(const char* name, const glm::mat4& pos);
    };
};