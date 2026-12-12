#include "../include/Text.h"
#include "../include/TextRenderer.h"

namespace GGE
{

Text::Text()
    : textSize(0.0f), font(nullptr), vao(0),
      textVertexBufferID(0), textUVBufferID(0), shader(nullptr)
{
}

Text::~Text()
{
    if (vao)
        glDeleteVertexArrays(1, &vao);
    if (textUVBufferID)
        glDeleteBuffers(1, &textUVBufferID);
    if (textVertexBufferID)
        glDeleteBuffers(1, &textVertexBufferID);
}

void Text::initText(const char* textName, Font* textFont, Shader* textShader,
                    std::string textureRegionName, TextureAtlas* textureAtlas,
                    int x, int y)
{
    if (!textureAtlas || !textFont || !textShader ||
        textureAtlas->regions.find(textureRegionName) == textureAtlas->regions.end())
        return;

    this->textName = textName;
    this->shader = textShader;
    this->textureAtlas = textureAtlas;
    this->textureRegionName = textureRegionName;
    this->x = static_cast<float>(x);
    this->y = static_cast<float>(y);
    this->font = textFont;
    this->textSize = font ? static_cast<float>(font->getOriginalSize()) : 0.0f;

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &textVertexBufferID);
    glGenBuffers(1, &textUVBufferID);
}

void Text::printText(Camera2D* camera)
{
    // Compatibility entry point: all layout and drawing live in TextRenderer.
    static TextRenderer renderer;
    renderer.render(this, camera);
}

}
