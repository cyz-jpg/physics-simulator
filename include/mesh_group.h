#ifndef MESH_GROUP_H
#define MESH_GROUP_H

#include "mesh.h"
#include <memory>

// A transformable hierarchy node that owns and updates its child meshes.
class MeshGroup : public Mesh {
private:
    std::vector<std::unique_ptr<Mesh>> children;
    bool internalMovementEnabled = true;

public:
    void addMesh(std::unique_ptr<Mesh> mesh);
    std::size_t size() const { return children.size(); }
    // Controls whether children update their own transforms during step().
    // When disabled, the group's transform can still move the composite.
    void setInternalMovementEnabled(bool enabled) { internalMovementEnabled = enabled; }
    bool isInternalMovementEnabled() const { return internalMovementEnabled; }
    void step(float deltaTime) override;
    void render(unsigned int modelLoc, const glm::mat4& parentTransform = glm::mat4(1.0f)) const override;
};

#endif
