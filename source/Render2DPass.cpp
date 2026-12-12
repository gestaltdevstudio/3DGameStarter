#include "../include/Render2DPass.h"
#include "../include/Render2DPipeline.h"
#include "../include/TextureRenderTarget.h"
#include "../include/Camera2D.h"
#include "../include/Shader.h"
#include "../include/Drawable2D.h"
#include "../include/GraphicsManager.h"

namespace GGE
{

Render2DPass::Render2DPass(int width, int height)
        : pipeline(new Render2DPipeline()),
            target(new TextureRenderTarget(width, height))
{
}

Render2DPass::~Render2DPass()
{
        delete pipeline;
        delete target;
}

void Render2DPass::render(const Camera2D& camera, Shader& shader,
                          const std::vector<Drawable2D*>& drawables)
{
    render(camera, shader, drawables, target);
}

void Render2DPass::render(const Camera2D& camera, Shader& shader,
                          const std::vector<Drawable2D*>& drawables,
                          RenderTarget* renderTarget)
{
    renderInternal(camera, shader, drawables, renderTarget, true);
}

void Render2DPass::renderIntoTarget(const Camera2D& camera, Shader& shader,
                                    const std::vector<Drawable2D*>& drawables,
                                    RenderTarget* renderTarget)
{
    renderInternal(camera, shader, drawables, renderTarget, false);
}

void Render2DPass::renderInternal(const Camera2D& camera, Shader& shader,
                                  const std::vector<Drawable2D*>& drawables,
                                  RenderTarget* renderTarget, bool clearTarget)
{
    if (!pipeline)
        return;

    pipeline->beginFrame(camera, shader, renderTarget, clearTarget);
    pipeline->draw(drawables);
    pipeline->endFrame();
}

void Render2DPass::presentToScreen(RenderTarget* source)
{
    RenderTarget* resolvedSource = source ? source : target;
    if (!resolvedSource)
        return;

    const Viewport& viewport = GraphicsManager::getInstance()->getViewport();

    // Blit FBO conteúdo para tela
    glBindFramebuffer(GL_READ_FRAMEBUFFER, resolvedSource->getFramebuffer());
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);

    glBlitFramebuffer(
        0, 0, resolvedSource->getWidth(), resolvedSource->getHeight(),
        viewport.x, viewport.y,
        viewport.x + viewport.width, viewport.y + viewport.height,
        GL_COLOR_BUFFER_BIT,
        GL_LINEAR
    );

    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
}

}
