#ifndef MESH_H
#define MESH_H

#include "config.h"

class Mesh
{
protected:
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    unsigned int vertexCount = 0;
    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f); //TODO for movement
    glm::vec3 orientation = glm::vec3(0.0f, 0.0f, 0.0f); //TODO for movement

public:
    Mesh() = default;
    virtual void init(const float* vertices, unsigned int vertexCount, const std::vector<glm::vec3>& vertexColors);
    Mesh(
        const float* vertices,
        unsigned int vertexCount,
        const std::vector<glm::vec3>& vertexColors
    );
    virtual ~Mesh();
    virtual void render() const = 0;
};

#endif