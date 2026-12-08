#include "mesh_group.h"
#include <utility>

void MeshGroup::addMesh(std::unique_ptr<Mesh> mesh)
{
    if (!mesh) {
        throw std::invalid_argument("Cannot add a null mesh to a mesh group.");
    }
    children.push_back(std::move(mesh));
}

void MeshGroup::step(float deltaTime)
{
    Mesh::step(deltaTime);
    if (internalMovementEnabled) {
        for (const auto& child : children) {
            child->step(deltaTime);
        }
    }
}

void MeshGroup::render(unsigned int modelLoc, const glm::mat4& parentTransform) const
{
    const glm::mat4 transform = parentTransform * getTransform();
    for (const auto& child : children) {
        child->render(modelLoc, transform);
    }
}
