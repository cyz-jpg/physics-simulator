#ifndef TRIANGLE_H
#define TRIANGLE_H
#include "mesh.h"
class Triangle : public Mesh {
public:
    Triangle() = default;
    void render() const override;
    virtual void init(const float* vertices, unsigned int vertexCount, const std::vector<glm::vec3>& color, bool fill = true) override;
    virtual void step(float deltaTime) override;
};
#endif
