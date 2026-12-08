#include "renderer.h"
#include "shaders.h"
#include "config.h"
#include <utility>

Renderer::Renderer()
{
    glEnable(GL_DEPTH_TEST);
    shaderProgram = createShaderProgram("basic.vert", "basic.frag");

    // initialize uniform locations
    viewLoc = glGetUniformLocation(shaderProgram, "view");
    projLoc = glGetUniformLocation(shaderProgram, "projection");
    modelLoc = glGetUniformLocation(shaderProgram, "model");
}

Renderer::~Renderer()
{
    meshes.clear();
    glDeleteProgram(shaderProgram);
}

void Renderer::render(Camera& camera)
{   
    glUseProgram(shaderProgram);

    glm::mat4 view = camera.getViewMatrix();

    glm::mat4 projection = glm::perspective(
        glm::radians(45.0f),
        (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT,
        0.1f,
        100.0f
    );

    glm::mat4 model = glm::mat4(1.0f);

    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    for (auto& mesh : meshes)
    {
        mesh->render(modelLoc);
    }
}

void Renderer::addMesh(std::unique_ptr<Mesh> mesh)
{
    if (mesh == nullptr)
    {
        throw std::invalid_argument("Cannot add a null mesh to the renderer.");
    }
    meshes.push_back(std::move(mesh));
}

void Renderer::step(float deltaTime)
{
    for (auto& mesh : meshes)
    {
        mesh->step(deltaTime);
    }
}
