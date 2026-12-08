#ifndef RENDERER_H
#define RENDERER_H

#include "camera.h"
#include "mesh.h"
#include <memory>
class Renderer {
    private:
        unsigned int shaderProgram = 0;
        unsigned int viewLoc;
        unsigned int projLoc;
        unsigned int modelLoc;
        std::vector<std::unique_ptr<Mesh>> meshes;
    public:
        void addMesh(std::unique_ptr<Mesh> mesh);
        Renderer();
        ~Renderer();
        void render(Camera& camera);
        void step(float deltaTime);
};

#endif
