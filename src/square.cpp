#include "square.h"
#include <cmath>

// vertexCount is assumed to be 4 (if changed , check the constants)

void Square::init(const float* vertices, unsigned int vertexCount, const std::vector<glm::vec3>& color, bool fill, glm::vec3 initialPosition, glm::mat4 initialOrientation)
{
    if(vertexCount != 4) {
        throw std::invalid_argument("Square must have exactly 4 vertices.");
    }
    if (color.size() != 4) {
        throw std::invalid_argument("Square must have exactly 4 vertex colors.");
    }
    std::vector<glm::vec3> newColors = color;

    this->fill = fill;
    if (fill) {
        std::vector<float> triangleVertices(vertices, vertices + 9);
        triangleVertices.insert(triangleVertices.end(), vertices, vertices + 3);
        triangleVertices.insert(triangleVertices.end(), vertices + 6, vertices + 12);

        newColors.push_back(color[0]);
        newColors.push_back(color[2]);
        Mesh::init(triangleVertices.data(), 6, newColors, fill, initialPosition, initialOrientation);
    } else {
        Mesh::init(vertices, 4, newColors, fill, initialPosition, initialOrientation);
    }
}

void Square::render(unsigned int modelLoc, const glm::mat4& parentTransform) const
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

void Square::step(float deltaTime)
{
    rotationAngle += 120.0f * deltaTime;
    rotationAngle = std::fmod(rotationAngle, 360.0f);
    Mesh::orientation = glm::rotate(glm::mat4(1.0f), glm::radians(rotationAngle), glm::vec3(0.0f, 1.0f, 0.0f)) * glm::rotate(glm::mat4(1.0f), glm::radians(rotationAngle),   glm::vec3(1.0f, 0.0f, 0.0f));
}
