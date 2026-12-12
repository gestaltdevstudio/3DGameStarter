#include "../include/TextRenderer.h"
#include "../include/Text.h"
#include "../include/TextLayout.h"
#include "../include/Camera2D.h"
#include "../include/GLPlatform.h"

namespace GGE
{

TextRenderer::TextRenderer()
{
}

TextRenderer::~TextRenderer()
{
}

void TextRenderer::render(Text* text, const Camera2D* camera)
{
    if (!text)
        return;

    const float width = camera ? camera->getWidth() : SCREEN_X;
    const float height = camera ? camera->getHeight() : SCREEN_Y;
    const float x = camera ? camera->getX() : 0.0f;
    const float y = camera ? camera->getY() : 0.0f;

    const glm::mat4 projection = glm::ortho(-width / 2.0f, width / 2.0f,
                                            -height / 2.0f, height / 2.0f);
    const glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(-x, -y, 0.0f));
    const glm::mat4 model = glm::translate(glm::mat4(1.0f),
                                           glm::vec3(text->getX(), text->getY(), text->getZ()))
                          * glm::scale(glm::mat4(1.0f),
                                       glm::vec3(text->getScaleX(), text->getScaleY(), 1.0f));
    render(text, projection * view * model, false);
}

void TextRenderer::render(Text* text, const glm::mat4& mvp, bool depthTest)
{
    if (!text || !text->isVisible() || !text->getShader())
        return;

    updateBuffers(text);

    if (!text->getTextureAtlas() || text->vao == 0 || text->vertices.empty())
        return;

    const GLuint shaderID = text->getShader()->getShaderID();
    if (shaderID == 0)
        return;

    glUseProgram(shaderID);
    if (depthTest)
        glEnable(GL_DEPTH_TEST);
    else
        glDisable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    const GLint mvpID = glGetUniformLocation(shaderID, "MVP");
    glUniformMatrix4fv(mvpID, 1, GL_FALSE, &mvp[0][0]);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, text->getTextureAtlas()->textureID);
    const GLint textureID = glGetUniformLocation(shaderID, "textTexture");
    glUniform1i(textureID, 0);

    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glBindVertexArray(text->vao);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, text->textVertexBufferID);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);

    glEnableVertexAttribArray(1);
    glBindBuffer(GL_ARRAY_BUFFER, text->textUVBufferID);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);

    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(text->vertices.size()));

    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
}

void TextRenderer::updateBuffers(Text* text)
{
    if (!text || !text->isVisible() || text->vao == 0)
        return;

    if (!TextLayout::build(*text, text->vertices, text->UVs))
        return;

    glBindVertexArray(text->vao);
    glBindBuffer(GL_ARRAY_BUFFER, text->textVertexBufferID);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(text->vertices.size() * sizeof(glm::vec2)),
                 text->vertices.empty() ? nullptr : text->vertices.data(),
                 GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, text->textUVBufferID);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(text->UVs.size() * sizeof(glm::vec2)),
                 text->UVs.empty() ? nullptr : text->UVs.data(),
                 GL_STATIC_DRAW);

    glBindVertexArray(0);
}

}
