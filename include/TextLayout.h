#ifndef TEXTLAYOUT_H_INCLUDED
#define TEXTLAYOUT_H_INCLUDED

#include <vector>
#include <glm/glm.hpp>

namespace GGE
{

class Text;

// Builds glyph geometry in text-local coordinates. It does no graphics API work.
class TextLayout
{
public:
    static bool build(Text& text, std::vector<glm::vec2>& vertices,
                      std::vector<glm::vec2>& uvs);
};

}

#endif // TEXTLAYOUT_H_INCLUDED
