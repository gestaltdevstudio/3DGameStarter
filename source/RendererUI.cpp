#include "../include/RendererUI.h"

#include "../include/Camera2D.h"
#include "../include/Drawable2D.h"
#include "../include/Render2DPass.h"
#include "../include/Shader.h"
#include "../include/Text.h"
#include "../include/TextRenderer.h"
#include "../include/GLPlatform.h"
#include "../include/UIObject.h"

namespace GGE
{

void RendererUI::clear()
{
    drawables.clear();
    texts.clear();
}

void RendererUI::addDrawable(Drawable2D* drawable)
{
    if (drawable)
        drawables.push_back(drawable);
}

void RendererUI::addText(Text* text)
{
    if (text)
        texts.push_back(text);
}

void RendererUI::addObject(const std::string& name, UIObject* object)
{
    if (object)
        objects[name] = object;
}

void RendererUI::removeObject(const std::string& name)
{
    objects.erase(name);
}

void RendererUI::render(Render2DPass& pass, const Camera2D& camera, Shader& shader,
                        TextRenderer& textRenderer, RenderTarget* target)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    std::vector<Drawable2D*> frameDrawables = drawables;
    for (std::map<std::string, UIObject*>::const_iterator it = objects.begin();
         it != objects.end(); ++it)
    {
        UIObject* object = it->second;
        if (!object || !object->getDrawable() || !object->getPosition())
            continue;

        Drawable2D* drawable = object->getDrawable();
        drawable->setX(static_cast<float>(object->getPosition()->x));
        drawable->setY(static_cast<float>(object->getPosition()->y));
        frameDrawables.push_back(drawable);
    }

    pass.renderIntoTarget(camera, shader, frameDrawables, target);

    for (Text* text : texts)
        textRenderer.render(text, &camera);
}

}
