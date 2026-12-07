#ifndef SQUARE_H
#define SQUARE_H
#include "mesh.h"
class Square : public Mesh {
public:
    Square() = default;
    void render() const override;
    virtual void init(const float* vertices, unsigned int vertexCount, const std::vector<glm::vec3>& vertexColors, bool fill = true) override;
    virtual void step(float deltaTime) override;
};
#endif