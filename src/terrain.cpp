#include "terrain.h"
#include "square.h"
void Terrain::render() const {
    for (const auto& mesh : meshes) {
        mesh->render();
    }
}

Terrain::Terrain() {
    // Initialize the terrain with some meshes (e.g., squares, triangles)
    // For demonstration, let's create a simple square mesh
    float squareVertices[] = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.5f,  0.5f, 0.0f,
        -0.5f,  0.5f, 0.0f
    };
    std::vector<glm::vec3> squareColors = {
        glm::vec3(1.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 1.0f),
        glm::vec3(1.0f, 1.0f, 1.0f)
    };
    
    std::vector<Mesh*> meshes;
    Square* squareMesh = new Square();
    squareMesh->init(squareVertices, 4, squareColors);
    meshes.push_back(squareMesh);
}

void Terrain::step(float deltaTime) {
    for (auto& mesh : meshes) {
        mesh->step(deltaTime);
    }
}