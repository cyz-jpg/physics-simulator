#ifndef MESH_H
#define MESH_H

#include "config.h"

class Mesh
{
protected:
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    unsigned int vertexCount = 0;
    bool fill = true;
    glm::vec3 anchor = glm::vec3(0.0f); // relative position of the anchor point for rotation and scaling
    glm::mat4 getTransform() const {
        return glm::translate(glm::mat4(1.0f), position)
            * glm::translate(glm::mat4(1.0f), anchor)
            * orientation
            * glm::translate(glm::mat4(1.0f), -anchor);
    }
public:
    virtual void step(float deltaTime) {}
    void setAnchor(const glm::vec3& value) { anchor = value; }
    const glm::vec3& getAnchor() const { return anchor; }
    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::mat4 orientation = glm::mat4(1.0f);
    Mesh() = default;
    virtual void init(const float* vertices,
        unsigned int vertexCount,
        const std::vector<glm::vec3>& vertexColors,
        bool fill = true,
        glm::vec3 initialPosition = glm::vec3(0.0f, 0.0f, 0.0f),
        glm::mat4 initialOrientation = glm::mat4(1.0f)
        );

    virtual ~Mesh();
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    virtual void render(unsigned int modelLoc, const glm::mat4& parentTransform = glm::mat4(1.0f)) const = 0;
};

#endif
