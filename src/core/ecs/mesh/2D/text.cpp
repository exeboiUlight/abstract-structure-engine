#include <core/ecs/mesh/2D/text.hpp>

#include <vector>
#include <algorithm>
#include <iostream>

ASE::Text::Text(const char* path, const std::string& text, unsigned int fontSize)
    : content(text), fontSize(fontSize) {
    FT_Error error = FT_Init_FreeType(&lib);
    if (error) {
        std::cout << "ERROR! FUCKING FREETYPE NOT INIT!!!" << std::endl;
        return;
    }

    error = FT_New_Face(lib, path, 0, &face);
    if (error) {
        std::cout << "ERROR! FONT NOT LOAD!!! YOURE MOM FAT?!?" << std::endl;
        return;
    }

    FT_Set_Pixel_Sizes(face, 0, fontSize);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    unsigned int atlasW = std::max(512u, fontSize * 2);
    unsigned int atlasH = 512;
    std::vector<unsigned char> pixels((size_t)atlasW * atlasH * 4, 0);

    unsigned int cursorX = 0;
    unsigned int cursorY = 0;
    unsigned int rowH = 0;

    for (unsigned char c = 32; c < 127; c++) {
        if (FT_Load_Char(face, c, FT_LOAD_RENDER)) continue;

        FT_GlyphSlot slot = face->glyph;
        unsigned int w = slot->bitmap.width;
        unsigned int h = slot->bitmap.rows;

        if (cursorX + w + 1 > atlasW) {
            cursorX = 0;
            cursorY += rowH + 1;
            rowH = 0;
        }

        while (cursorY + h + 1 > atlasH) {
            atlasH *= 2;
            pixels.resize((size_t)atlasW * atlasH * 4, 0);
        }

        for (unsigned int row = 0; row < h; row++) {
            for (unsigned int col = 0; col < w; col++) {
                unsigned char a = slot->bitmap.buffer[(int)row * slot->bitmap.pitch + (int)col];
                if (a == 0) continue;

                size_t index = ((size_t)(cursorY + row) * atlasW + (cursorX + col)) * 4;
                pixels[index + 0] = 255;
                pixels[index + 1] = 255;
                pixels[index + 2] = 255;
                pixels[index + 3] = a;
            }
        }

        Glyph glyph;
        glyph.uv0 = {(float)cursorX, (float)cursorY};
        glyph.uv1 = {(float)(cursorX + w), (float)(cursorY + h)};
        glyph.size = {(int)w, (int)h};
        glyph.bearing = {slot->bitmap_left, slot->bitmap_top};
        glyph.advance = slot->advance.x;

        glyphs.insert({(char)c, glyph});

        cursorX += w + 1;
        rowH = std::max(rowH, h);
    }

    for (auto& [c, glyph] : glyphs) {
        glyph.uv0 /= glm::vec2(atlasW, atlasH);
        glyph.uv1 /= glm::vec2(atlasW, atlasH);
    }

    texture = ASE::Texture(atlasW, atlasH, pixels.data(), ASE::TextureType::clamp_to_edge, ASE::Filter::Linear);

    build();
}

ASE::Text::~Text() {
    if (face) {
        FT_Done_Face(face);
    }

    if (lib) {
        FT_Done_FreeType(lib);
    }
}

void ASE::Text::Init() {
    shade->Use();
    shade->setInt("ourTexture", 0);
}

void ASE::Text::Draw(const glm::mat4& proj) {
    if (built != content) {
        build();
    }

    glm::mat4 _pos = glm::translate(glm::mat4(1.0f), {pos.x, pos.y, 0});
    glm::mat4 _rot = glm::rotate(glm::mat4(1.0f), rot, {0, 0, 1});
    glm::mat4 _size = glm::scale(glm::mat4(1.0f), {size.x, size.y, 1});

    shade->Use();
    shade->setMat4("proj", proj);
    shade->setMat4("model", _pos * _rot * _size);
    shade->setVec3("textColor", color);

    texture.Bind(0);
    mesh.Draw(ASE::MeshRenderType::triangle);
}

void ASE::Text::build() {
    std::vector<ASE::Vertex2D> vertices;

    float penX = 0.0f;

    for (char c : content) {
        if (glyphs.find(c) == glyphs.end()) continue;

        ASE::Glyph glyph = glyphs[c];

        float x0 = penX + glyph.bearing.x;
        float y1 = glyph.bearing.y;
        float x1 = x0 + glyph.size.x;
        float y0 = y1 - glyph.size.y;

        vertices.push_back({{x0, y1}, {glyph.uv0.x, glyph.uv0.y}});
        vertices.push_back({{x1, y1}, {glyph.uv1.x, glyph.uv0.y}});
        vertices.push_back({{x1, y0}, {glyph.uv1.x, glyph.uv1.y}});

        vertices.push_back({{x0, y1}, {glyph.uv0.x, glyph.uv0.y}});
        vertices.push_back({{x1, y0}, {glyph.uv1.x, glyph.uv1.y}});
        vertices.push_back({{x0, y0}, {glyph.uv0.x, glyph.uv1.y}});

        penX += (glyph.advance >> 6);
    }

    float centerX = penX * 0.5f;
    float centerY = (face->size->metrics.ascender + face->size->metrics.descender) / 2.0f / 64.0f;

    for (auto& vertex : vertices) {
        vertex.pos.x = (vertex.pos.x - centerX) / (float)fontSize;
        vertex.pos.y = (vertex.pos.y - centerY) / (float)fontSize;
    }

    mesh = ASE::Mesh2D(vertices);
    built = content;
}
