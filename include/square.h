#ifndef SQUARE_H
#define SQUARE_H
#include "mesh.h"
class Square : public Mesh {
private:
    float rotationAngle = 0.0f;
public:
    Square() = default;
    void render(unsigned int modelLoc, const glm::mat4& parentTransform = glm::mat4(1.0f)) const override;
    virtual void init(const float* vertices, unsigned int vertexCount, const std::vector<glm::vec3>& vertexColors, bool fill = true, glm::vec3 initialPosition = glm::vec3(0.0f, 0.0f, 0.0f), glm::mat4 initialOrientation = glm::mat4(1.0f)) override;
    virtual void step(float deltaTime) override;
};
#endif
