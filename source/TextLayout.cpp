#include "../include/TextLayout.h"
#include "../include/Text.h"

namespace GGE
{

bool TextLayout::build(Text& text, std::vector<glm::vec2>& vertices,
                       std::vector<glm::vec2>& uvs)
{
    if (!text.textureAtlas || !text.font || text.textToPrint == text.textPrinted)
        return false;

    std::map<std::string, AtlasRegion*>::const_iterator regionIt =
        text.textureAtlas->regions.find(text.textureRegionName);
    if (regionIt == text.textureAtlas->regions.end())
        return false;

    text.textPrinted = text.textToPrint;
    vertices.clear();
    uvs.clear();

    const AtlasRegion* atlasRegion = regionIt->second;
    const float scaleFactor = text.textSize / static_cast<float>(text.font->getOriginalSize());
    float letterX = 0.0f;
    const float baselineY = 0.0f;

    for (std::size_t i = 0; i < text.textToPrint.length(); ++i)
    {
        const unsigned char character = static_cast<unsigned char>(text.textToPrint[i]);
        const FontChar fontChar = text.font->fontChars[character];

        if (fontChar.width == 0 || fontChar.height == 0)
        {
            letterX += fontChar.xadvance * scaleFactor;
            continue;
        }

        const float uvX = (atlasRegion->x + fontChar.x) / static_cast<float>(text.textureAtlas->width);
        const float uvY = (atlasRegion->y + fontChar.y) / static_cast<float>(text.textureAtlas->height);
        const float uvW = fontChar.width / static_cast<float>(text.textureAtlas->width);
        const float uvH = fontChar.height / static_cast<float>(text.textureAtlas->height);

        const float x0 = letterX + fontChar.xoffset * scaleFactor;
        const float x1 = x0 + fontChar.width * scaleFactor;
        const float y1 = baselineY - fontChar.yoffset * scaleFactor;
        const float y0 = y1 - fontChar.height * scaleFactor;

        vertices.push_back(glm::vec2(x0, y1));
        vertices.push_back(glm::vec2(x0, y0));
        vertices.push_back(glm::vec2(x1, y1));
        vertices.push_back(glm::vec2(x1, y0));
        vertices.push_back(glm::vec2(x1, y1));
        vertices.push_back(glm::vec2(x0, y0));

        const glm::vec2 uvUL(uvX, uvY);
        const glm::vec2 uvUR(uvX + uvW, uvY);
        const glm::vec2 uvDR(uvX + uvW, uvY + uvH);
        const glm::vec2 uvDL(uvX, uvY + uvH);
        uvs.push_back(uvUL);
        uvs.push_back(uvDL);
        uvs.push_back(uvUR);
        uvs.push_back(uvDR);
        uvs.push_back(uvUR);
        uvs.push_back(uvDL);

        letterX += fontChar.xadvance * scaleFactor;
    }

    return true;
}

}
