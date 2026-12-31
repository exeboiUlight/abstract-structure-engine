#pragma once

#include <iostream>
#include <vector>
#include <fastgltf/core.hpp>
#include <fastgltf/types.hpp>
#include <fastgltf/tools.hpp>
#include <core/ecs/assets/textures/texture.hpp>
#include <core/graphics/mesh.hpp>
#include <core/graphics/shader.hpp>

namespace ASE {

    struct Model {
        std::vector<ASE::Mesh3D> mesh;
        std::vector<ASE::Texture> textures;

        Model(const char* path, const char* directory, bool loadTexture);
        void Draw();
    };
};