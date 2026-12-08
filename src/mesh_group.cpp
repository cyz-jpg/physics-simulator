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
    // Child transforms are local, fixed parts of the composite. Only this
    // group's transform changes while it moves as a whole.
    Mesh::step(deltaTime);
}

void MeshGroup::render(unsigned int modelLoc, const glm::mat4& parentTransform) const
{
    const glm::mat4 transform = parentTransform * getTransform();
    for (const auto& child : children) {
        child->render(modelLoc, transform);
    }
}
