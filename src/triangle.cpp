#include "triangle.h"

void Triangle::init(const float* vertices, unsigned int vertexCount, const std::vector<glm::vec3>& color, bool fill, glm::vec3 initialPosition, glm::mat4 initialOrientation)
{
    if(vertexCount != 3) {
        throw std::invalid_argument("Triangle must have exactly 3 vertices.");
    }
    Mesh::init(vertices, vertexCount, color, fill, initialPosition, initialOrientation);
}

void Triangle::render(unsigned int modelLoc, const glm::mat4& parentTransform) const
{
    const glm::mat4 transform = parentTransform * getTransform();
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(transform));
    glBindVertexArray(VAO);
    if (fill) {
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    } else {
        glDrawArrays(GL_LINE_LOOP, 0, vertexCount);
    }

    glBindVertexArray(0);
}
