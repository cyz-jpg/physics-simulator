#include "triangle.h"

void Triangle::init(const float* vertices, unsigned int vertexCount, const std::vector<glm::vec3>& color)
{
    if(vertexCount != 3) {
        throw std::invalid_argument("Triangle must have exactly 3 vertices.");
    }
    Mesh::init(vertices, vertexCount, color);
}

void Triangle::render() const
{
    glBindVertexArray(VAO);

    glDrawArrays(GL_TRIANGLES, 0, vertexCount);

    glBindVertexArray(0);
}

void Triangle::step(float deltaTime)
{
    // TODO
}