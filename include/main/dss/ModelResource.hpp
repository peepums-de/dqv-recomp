#pragma once
#include <globaldefs.h>
#include "nnsys/g3d.hpp"

// model file of a model object: binds its textures (loaded in VRAM) to its model set
struct ModelResource {
    void* modelFile_;                               // 0x00 model file
    NNSG3dResMdl* model_;                       // 0x04 last model of the set
    NNSG3dResTex* texture_;                       // 0x08 textures

    ModelResource();
    void setup(void* data);         // set the model file
    void cleanup();                    // release
    void reloadTexture();                    // reload the textures
    void setModelFile(void* data);
    void unloadTexture();
    void loadTexture();                    // load the textures
    void releaseTexture();                    // release the textures
    void* getModelFile();
    NNSG3dResMdl* getModel();
};

extern NNSG3dResTex* g_lastLoadedTex;             // last loaded textures

NNSG3dResTex* getLastModelTexture();
