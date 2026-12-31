#include <core/ecs/mesh/3D/model.hpp>

static fastgltf::Parser& getGltfParser() {
    static fastgltf::Parser pars;
    return pars;
}

static bool _loadTexture(const fastgltf::Primitive& premetiv, const fastgltf::Asset& asset, std::vector<ASE::Texture>& tex) {
    if (!premetiv.materialIndex) {
        return false;
    }

    auto& material = asset.materials[premetiv.materialIndex.value()];

    auto& _textu = material.pbrData.baseColorTexture;

    if (!_textu) {
        // FIXME: this crazy code

        tex.emplace_back("void.png", ASE::TextureType::repeat, ASE::Filter::Nearest);
        return false;
    }

    auto& metadata = asset.textures[_textu->textureIndex];

    auto& samp = metadata.samplerIndex;
    if (!samp) {tex.emplace_back("void.png", ASE::TextureType::repeat, ASE::Filter::Nearest); return false;}

    auto& _image = metadata.imageIndex;
    if (!_image) {tex.emplace_back("void.png", ASE::TextureType::repeat, ASE::Filter::Nearest); return false;}

    auto& image = asset.images[_image.value()];
    auto& sampler = asset.samplers[samp.value()];

    auto* auraFarmer = std::get_if<fastgltf::sources::BufferView>(&image.data);
    if (!auraFarmer) {tex.emplace_back("void.png", ASE::TextureType::repeat, ASE::Filter::Nearest); return false;}

    auto IMAGE = fastgltf::DefaultBufferDataAdapter()(asset, auraFarmer->bufferViewIndex);

    // glTF texture coordinates have (0,0) in the top-left corner of the image,
    // so the image must NOT be flipped vertically on load.
    tex.emplace_back(reinterpret_cast<const unsigned char*>(IMAGE.data()), IMAGE.size(), (ASE::TextureType)sampler.wrapS, (ASE::Filter)sampler.minFilter.value_or(ASE::Filter::Nearest), false);
    return true;
}

ASE::Model::Model(const char* path, const char* directory, bool loadTexture) {

    fastgltf::Expected<fastgltf::GltfDataBuffer> expectedData = fastgltf::GltfDataBuffer::FromPath(path);
    if (expectedData.error() != fastgltf::Error::None) {std::cout << "error parsing 3D model"; return;}

    fastgltf::Expected<fastgltf::Asset> expectedAsset = getGltfParser().loadGltfBinary(expectedData.get(), directory);
    if (expectedAsset.error() != fastgltf::Error::None) {std::cout << "error parsing asset folder in model"; return;}

    fastgltf::Asset &asset = expectedAsset.get();

    fastgltf::iterateSceneNodes(asset, asset.defaultScene.has_value() ? asset.defaultScene.value() : 0, fastgltf::math::nmat4x4(), [&](const fastgltf::Node &node, const fastgltf::math::nmat4x4 &worldTransform) {
        if (!node.meshIndex.has_value()) { return; }
        for (const fastgltf::Primitive& primaPrime : asset.meshes[node.meshIndex.value()].primitives) {
            const std::vector<fastgltf::Attribute>::const_iterator pos = primaPrime.findAttribute("POSITION");
            if (pos == primaPrime.attributes.end()) {std::cout << "error in loading position mesh"; return;}

            const std::vector<fastgltf::Attribute>::const_iterator n = primaPrime.findAttribute("NORMAL");
            if (n == primaPrime.attributes.end()) {std::cout << "error in loading normal mesh"; return;}

            const std::vector<fastgltf::Attribute>::const_iterator texcoord = primaPrime.findAttribute("TEXCOORD_0");
            if (texcoord == primaPrime.attributes.end()) {std::cout << "error in loading uv mesh"; return;}

            const fastgltf::Accessor &positionAccessor = asset.accessors[pos->accessorIndex];
            const fastgltf::Accessor &normalAccessor = asset.accessors[n->accessorIndex];
            const fastgltf::Accessor &uvAccessor = asset.accessors[texcoord->accessorIndex];

            if (normalAccessor.count != positionAccessor.count || uvAccessor.count != positionAccessor.count) {
                std::cout << "error: vertex attribute count mismatch";
                return;
            }

            std::vector<ASE::Vertex3D> vertices = std::vector<ASE::Vertex3D>(positionAccessor.count);
            fastgltf::iterateAccessorWithIndex<fastgltf::math::f32vec3>(asset, positionAccessor, [&](fastgltf::math::f32vec3 position, size_t index) {
                fastgltf::math::f32vec4 pos = /* worldTransform **/ fastgltf::math::f32vec4(position.x(), position.y(), position.z(), 1.0f);
                vertices[index].pos.x = pos.x();
                vertices[index].pos.y = pos.y();
                vertices[index].pos.z = pos.z();
            });

            fastgltf::iterateAccessorWithIndex<fastgltf::math::f32vec3>(asset, normalAccessor, [&](fastgltf::math::f32vec3 normal, size_t index) {
                fastgltf::math::f32vec4 norm = /* worldTransform **/ fastgltf::math::f32vec4(normal.x(), normal.y(), normal.z(), 0.0f);
                vertices[index].normal.x = norm.x();
                vertices[index].normal.y = norm.y();
                vertices[index].normal.z = norm.z();
            });

            fastgltf::iterateAccessorWithIndex<fastgltf::math::f32vec2>(asset, uvAccessor, [&](fastgltf::math::f32vec2 uv, size_t index) {
                vertices[index].texCoord.x = uv.x();
                vertices[index].texCoord.y = uv.y();
            });

            const auto& _acsesor_for_ebobo = primaPrime.indicesAccessor;
            if (_acsesor_for_ebobo) {
                const fastgltf::Accessor &ebobo = asset.accessors[_acsesor_for_ebobo.value()];
                std::vector<unsigned int> ebo = std::vector<unsigned int>(ebobo.count);

                bool badIndex = false;
                fastgltf::iterateAccessorWithIndex<uint32_t>(asset, ebobo, [&](uint32_t uv, size_t index) {
                    if (uv >= vertices.size()) badIndex = true;
                    ebo[index] = uv;
                });
                if (badIndex) {
                    std::cout << "error: mesh index out of range";
                    return;
                }
                this->mesh.emplace_back(vertices, ebo);
            } else {
                this->mesh.emplace_back(vertices);
            }

            if (loadTexture) {
                _loadTexture(primaPrime, asset, textures);
            }

        }
    });
}

void ASE::Model::Draw() {
    for (size_t i = 0; i < this->mesh.size(); ++i) {
        if (i < this->textures.size()) {
            this->textures[i].Bind(0);
        }
        this->mesh[i].Draw(ASE::MeshRenderType::triangle);
    }
}