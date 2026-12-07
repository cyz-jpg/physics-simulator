#ifndef TERRAIN_H
#define TERRAIN_H
#include "renderer.h"
#include "mesh.h"
#include "meshgroup.h"
class Terrain: Meshgroup {
    public:
        Terrain();
        virtual void render() const override;
        virtual void step(float deltaTime) override;
};
#endif