#include "../include/GraphicsManager.h"
#include "../include/GraphicsUtils.h"
#include "../include/Render2DPass.h"
#include "../include/Render3DPass.h"
#include "../include/TextureRenderTarget.h"

#include <algorithm>

namespace GGE
{

GraphicsManager* GraphicsManager::instance = nullptr;

GraphicsManager* GraphicsManager::getInstance()
{
    if (!instance)
        instance = new GraphicsManager();
    return instance;
}

void GraphicsManager::setRenderTarget(RenderTarget* target)
{
    currentRenderTarget = target;

    if (currentRenderTarget)
        currentRenderTarget->bind();
    else
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glViewport(currentViewport.x, currentViewport.y,
                   currentViewport.width, currentViewport.height);
    }
}

RenderTarget* GraphicsManager::getRenderTarget() const
{
    return currentRenderTarget;
}

void GraphicsManager::beginFrame()
{
    setRenderTarget(currentRenderTarget);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void GraphicsManager::endFrame()
{
    // por enquanto vazio
    // futuramente: renderpasses, debug, stats
}

void GraphicsManager::setViewport(const Viewport& vp)
{
    currentViewport = vp;

    glViewport(
        vp.x,
        vp.y,
        vp.width,
        vp.height
    );
}

void GraphicsManager::submit(const InstanceData2D& i)
{
    batch.submit(i);//, currentViewport);
}

const Viewport& GraphicsManager::getViewport() const
{
    return currentViewport;
}

void GraphicsManager::clear2DDrawables()
{
    queued2DDrawables.clear();
}

void GraphicsManager::add2DDrawable(Drawable2D* drawable)
{
    if (!drawable)
        return;
    queued2DDrawables.push_back(drawable);
}

void GraphicsManager::set2DPipeline(Render2DPass* pipeline)
{
    if (!pipeline)
        return;

    delete active2DPass;
    active2DPass = pipeline;
}

void GraphicsManager::render2DDrawables(const Camera2D& camera, Shader& shader)
{
    if (active2DPass)
    {
        active2DPass->renderIntoTarget(camera, shader, queued2DDrawables, currentRenderTarget);
        return;
    }

    Render2DPass localPass(currentViewport.width, currentViewport.height);
    localPass.renderIntoTarget(camera, shader, queued2DDrawables, currentRenderTarget);
}

void GraphicsManager::renderText(Text* text, Camera2D* camera)
{
    textRenderer.render(text, camera);
}

void GraphicsManager::renderText(Text* text, const glm::mat4& mvp, bool depthTest)
{
    textRenderer.render(text, mvp, depthTest);
}

void GraphicsManager::clearUIDrawables()
{
    uiRenderer.clear();
}

void GraphicsManager::addUIDrawable(Drawable2D* drawable)
{
    uiRenderer.addDrawable(drawable);
}

void GraphicsManager::addUIText(Text* text)
{
    uiRenderer.addText(text);
}

void GraphicsManager::addUIObject(const std::string& name, UIObject* object)
{
    uiRenderer.addObject(name, object);
}

void GraphicsManager::removeUIObject(const std::string& name)
{
    uiRenderer.removeObject(name);
}

void GraphicsManager::renderUI(const Camera2D& camera, Shader& shader)
{
    if (active2DPass)
    {
        uiRenderer.render(*active2DPass, camera, shader, textRenderer, currentRenderTarget);
        return;
    }

    Render2DPass fallbackPass(currentViewport.width, currentViewport.height);
    uiRenderer.render(fallbackPass, camera, shader, textRenderer, currentRenderTarget);
}

void GraphicsManager::set3DPipeline(Render3DPass* pipeline)
{
    if (!pipeline)
        return;

    delete active3DPass;
    active3DPass = pipeline;
}

void GraphicsManager::set3DCamera(const Camera3D& camera)
{
    camera3D = camera;
}

Camera3D& GraphicsManager::get3DCamera()
{
    return camera3D;
}

const Camera3D& GraphicsManager::get3DCamera() const
{
    return camera3D;
}

void GraphicsManager::addGraphicsObject3D(const std::string& name, Drawable3D* object)
{
    if (!object)
        return;

    registered3DObjects[name] = object;
}

void GraphicsManager::removeGraphicsObject3D(const std::string& name)
{
    std::map<std::string, Drawable3D*>::iterator it = registered3DObjects.find(name);
    if (it == registered3DObjects.end())
        return;

    registered3DObjects.erase(it);
}

void GraphicsManager::render3DFrame()
{
    const int renderWidth = currentRenderTarget
        ? currentRenderTarget->getWidth() : currentViewport.width;
    const int renderHeight = currentRenderTarget
        ? currentRenderTarget->getHeight() : currentViewport.height;

    if (renderWidth > 0 && renderHeight > 0)
    {
        const float aspect = static_cast<float>(renderWidth) / static_cast<float>(renderHeight);
        camera3D.setPerspective(camera3D.getFovDegrees(), aspect, camera3D.getNearPlane(), camera3D.getFarPlane());
    }

    queued3DObjects.clear();
    for (std::map<std::string, Drawable3D*>::iterator it = registered3DObjects.begin();
         it != registered3DObjects.end();
         ++it)
    {
        if (it->second)
            queued3DObjects.push_back(it->second);
    }

    std::stable_sort(queued3DObjects.begin(), queued3DObjects.end(),
        [](Drawable3D* left, Drawable3D* right)
        {
            if (!left || !right)
                return left < right;

            return left->getRenderOrder() < right->getRenderOrder();
        });

    if (active3DPass)
    {
        active3DPass->render(camera3D, queued3DObjects, currentRenderTarget);
        return;
    }

    Render3DPass localPass;
    localPass.render(camera3D, queued3DObjects, currentRenderTarget);
}

const Renderer3D::FrameStats& GraphicsManager::get3DStats() const
{
    static const Renderer3D::FrameStats emptyStats;

    if (!active3DPass)
        return emptyStats;

    return active3DPass->getLastStats();
}

void GraphicsManager::onFramebufferResize(int w, int h)
{
    surface.screenSize = { w, h };
    surface.renderAreaSize = surface.screenSize;

    // mantém aspect ratio fixo
    GraphicsUtils::calculateViewportSize(surface.renderAreaSize);

    surface.renderAreaPosition.x =
        (surface.screenSize.x - surface.renderAreaSize.x) / 2;

    surface.renderAreaPosition.y =
        (surface.screenSize.y - surface.renderAreaSize.y) / 2;

    // viewport default = área útil
    currentViewport.x = surface.renderAreaPosition.x;
    currentViewport.y = surface.renderAreaPosition.y;
    currentViewport.width  = surface.renderAreaSize.x;
    currentViewport.height = surface.renderAreaSize.y;

    glViewport(
        currentViewport.x,
        currentViewport.y,
        currentViewport.width,
        currentViewport.height
    );
}

const RenderSurface& GraphicsManager::getSurface() const
{
    return surface;
}

} // namespace GGE
