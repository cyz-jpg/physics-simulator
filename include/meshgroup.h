#ifndef MESHGROUP_H
#define MESHGROUP_H
#include "mesh.h"
class Meshgroup:Mesh {

    protected:
        std::vector<Mesh*> meshes;
    public:
        Meshgroup() = default;
        void addMesh(Mesh* mesh);
};
#endif