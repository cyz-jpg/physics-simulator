#include "terrain.h"
#include <cstddef>

void Terrain::render(unsigned int modelLoc, const glm::mat4& parentTransform) const {
    const glm::mat4 transform = parentTransform * getTransform();
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(transform));
    glBindVertexArray(VAO);
    glDrawElements(GL_LINES, static_cast<GLsizei>(indexCount), GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

Terrain::Terrain() {
    constexpr int gridSize = 150;
    constexpr float tileSize = 0.5f;
    const float halfSize = gridSize * tileSize * 0.5f;
    orientation = glm::rotate(glm::mat4(1.0f), glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));

    const glm::vec3 colors[] = {
        glm::vec3(0.25f, 0.55f, 0.25f),
        glm::vec3(0.35f, 0.65f, 0.30f)
    };

    const unsigned int gridSide = static_cast<unsigned int>(gridSize + 1);
    const std::size_t gridVertexCount = static_cast<std::size_t>(gridSide) * gridSide;
    std::vector<float> vertices;
    std::vector<glm::vec3> vertexColors;
    std::vector<unsigned int> indices;

    vertices.reserve(gridVertexCount * 3);
    vertexColors.reserve(gridVertexCount);
    indices.reserve(4 * static_cast<std::size_t>(gridSize) * gridSide);

    // Shared grid points also share a color, so each point needs one vertex.
    for (unsigned int gridY = 0; gridY < gridSide; ++gridY) {
        for (unsigned int gridX = 0; gridX < gridSide; ++gridX) {
            vertices.push_back(-halfSize + gridX * tileSize);
            vertices.push_back(-halfSize + gridY * tileSize);
            vertices.push_back(0.0f);
            const unsigned int colorIndex = (gridX + gridY) % 2 == 0 ? 0 : 1;
            vertexColors.push_back(colors[colorIndex]);
        }
    }

    // Emit each horizontal and vertical grid segment once.
    for (unsigned int gridY = 0; gridY < gridSide; ++gridY) {
        for (unsigned int gridX = 0; gridX < static_cast<unsigned int>(gridSize); ++gridX) {
            const unsigned int start = gridY * gridSide + gridX;
            indices.push_back(start);
            indices.push_back(start + 1);
        }
    }
    for (unsigned int gridX = 0; gridX < gridSide; ++gridX) {
        for (unsigned int gridY = 0; gridY < static_cast<unsigned int>(gridSize); ++gridY) {
            const unsigned int start = gridY * gridSide + gridX;
            indices.push_back(start);
            indices.push_back(start + gridSide);
        }
    }

    Mesh::init(
        vertices.data(),
        static_cast<unsigned int>(vertexColors.size()),
        vertexColors,
        false,
        glm::vec3(0.0f),
        orientation
    );

    indexCount = static_cast<unsigned int>(indices.size());
    glGenBuffers(1, &indexBuffer);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(unsigned int),
        indices.data(),
        GL_STATIC_DRAW
    );
    glBindVertexArray(0);
}

Terrain::~Terrain() {
    glDeleteBuffers(1, &indexBuffer);
}
