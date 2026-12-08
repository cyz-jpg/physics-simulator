#ifndef TERRAIN_H
#define TERRAIN_H
#include "mesh.h"

class Terrain : public Mesh {
    private:
        unsigned int indexBuffer = 0;
        unsigned int indexCount = 0;
    public:
        Terrain();
        ~Terrain() override;
        virtual void render(unsigned int modelLoc, const glm::mat4& parentTransform = glm::mat4(1.0f)) const override;
};
#endif
