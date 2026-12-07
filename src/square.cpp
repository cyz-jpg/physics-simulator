#include "square.h"

void Square::init(const float* vertices, unsigned int vertexCount, const std::vector<glm::vec3>& color)
{
    if(vertexCount != 4) {
        throw std::invalid_argument("Square must have exactly 4 vertices.");
    }
    std::vector<float> newVertices(vertices, vertices + 12);
    newVertices.insert(newVertices.end(), vertices, vertices + 3);
    newVertices.insert(newVertices.end(), vertices + 6, vertices + 12);
    std::vector<glm::vec3> newColors = color;
    newColors.push_back(color[0]);
    newColors.push_back(color[2]);
    Mesh::init(newVertices.data(), 6, newColors);
}

void Square::render() const
{
    glBindVertexArray(VAO);

    glDrawArrays(GL_TRIANGLES, 0, vertexCount);

    glBindVertexArray(0);
}

void Square::step(float deltaTime)
{
    static float rotationAngle = 0.0f;
    rotationAngle += 120.0f * deltaTime;
    rotationAngle = std::fmod(rotationAngle, 360.0f);
    Mesh::orientation = glm::rotate(glm::mat4(1.0f), glm::radians(rotationAngle), glm::vec3(0.0f, 1.0f, 0.0f)) * glm::rotate(glm::mat4(1.0f), glm::radians(rotationAngle),   glm::vec3(1.0f, 0.0f, 0.0f));
}