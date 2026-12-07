#ifndef TERRAIN_H
#define TERRAIN_H
#include "renderer.h"
#include "mesh.h"
class Terrain: Mesh {
    private:
        std::vector<Mesh*> meshes;
    public:
        Terrain();
        virtual void render() const override;
        virtual void step(float deltaTime) override;
};
#endif