#include "../include/Render3DPipeline.h"

#include "../include/Drawable3D.h"
#include "../include/GraphicsManager.h"
#include "../include/RenderTarget.h"


namespace GGE
{

void Render3DPipeline::beginFrame(const Camera3D& camera, RenderTarget* target)
{
    GraphicsManager* gm = GraphicsManager::getInstance();

    gm->setRenderTarget(target);

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    // Preserva a cor existente; beginFrame decide quando limpar o color buffer.
    glClear(GL_DEPTH_BUFFER_BIT);

    projection = camera.getProjectionMatrix();
    view = camera.getViewMatrix();
    renderer.begin();
}

void Render3DPipeline::draw(Drawable3D* object)
{
    renderer.submit(object);
}

void Render3DPipeline::draw(const std::vector<Drawable3D*>& objects)
{
    for (size_t i = 0; i < objects.size(); ++i)
    {
        draw(objects[i]);
    }
}

void Render3DPipeline::endFrame()
{
    renderer.flush(projection, view);
    glUseProgram(0);
    glDisable(GL_DEPTH_TEST);
}

const Renderer3D::FrameStats& Render3DPipeline::getLastStats() const
{
    return renderer.getLastStats();
}

}
