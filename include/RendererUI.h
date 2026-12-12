#ifndef RENDERERUI_H_INCLUDED
#define RENDERERUI_H_INCLUDED

#include <map>
#include <string>
#include <vector>

namespace GGE
{

class Camera2D;
class Drawable2D;
class Render2DPass;
class Shader;
class Text;
class TextRenderer;
class UIObject;
class RenderTarget;

// Collects non-owning UI drawables and text, then renders them over the
// current framebuffer using the shared 2D pass.
class RendererUI
{
public:
    void clear();
    void addDrawable(Drawable2D* drawable);
    void addText(Text* text);
    void addObject(const std::string& name, UIObject* object);
    void removeObject(const std::string& name);
    void render(Render2DPass& pass, const Camera2D& camera, Shader& shader,
                TextRenderer& textRenderer, RenderTarget* target = nullptr);

private:
    std::vector<Drawable2D*> drawables;
    std::vector<Text*> texts;
    std::map<std::string, UIObject*> objects;
};

}

#endif // RENDERERUI_H_INCLUDED
