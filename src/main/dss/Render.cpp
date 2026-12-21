// Dragon Quest V: from DQIV-DECOMP's src/main/dss/Render.cpp, changed to DQV's
#include "main/dss/Render.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/Billboard.hpp"
#include "main/dss/Camera.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/Pad.hpp"
#include "main/object/ModelObject.hpp"
#include "main/object/DSSAObject.hpp"

unsigned long long s_renderStepTimes[10];

ARM Render::Render()
{
    unk_604 = 0;
}

ARM void Render::setupRender()
{
    camera_ = NULL;
    for (int i = 0; i < 32; i++) {
        scenes_[i] = NULL;
    }
    for (int i = 0; i < 64; i++) {
        objects_[i] = NULL;
    }
    for (int i = 0; i < 128; i++) {
        animations_[i] = NULL;
    }
}

ARM void Render::cleanupRender()
{
    camera_ = NULL;
    for (int i = 0; i < 32; i++) {
        scenes_[i] = NULL;
    }
    for (int i = 0; i < 64; i++) {
        objects_[i] = NULL;
    }
    for (int i = 0; i < 128; i++) {
        animations_[i] = NULL;
    }
}

ARM void Render::drawAll()
{
    unsigned long long start = OS_GetTick();
    VecFx32 scale = { FX32_ONE, FX32_ONE, FX32_ONE };
    VecFx32 trans = { 0, 0, 0 };
    func_0206ae30(&scale);
    func_0206ae08((dss::Fix32Vector3*)&trans);
    func_0206adcc();
    dss::g_Pad.edge();
    s_renderStepTimes[0] = OS_GetTick() - start;
    setupOrtho2DBackground();
    drawBackgroundGradient();
    s_renderStepTimes[1] = OS_GetTick() - start;
    drawSprites();
    s_renderStepTimes[2] = OS_GetTick() - start;
    applyCamera();
    s_renderStepTimes[3] = OS_GetTick() - start;
    drawScenes();
    s_renderStepTimes[4] = OS_GetTick() - start;
    func_0206adcc();
    func_0206dcf0();
    drawObjects();
    unkfunc_02085254();
    s_renderStepTimes[5] = OS_GetTick() - start;
    drawSubScreenShade();
    s_renderStepTimes[6] = OS_GetTick() - start;
    updateAnimations();
    s_renderStepTimes[7] = OS_GetTick() - start;
    func_0206dcf0();
}

ARM void Render::addScene(RenderScene* model)
{
    for (int i = 0; i < 32; i++) {
        if (scenes_[i] == NULL) {
            scenes_[i] = model;
            return;
        }
    }
}

ARM void Render::removeScene(RenderScene* model)
{
    for (int i = 0; i < 32; i++) {
        if (scenes_[i] == model) {
            scenes_[i] = NULL;
            return;
        }
    }
}

ARM void Render::applyCamera()
{
    if (camera_ != NULL) {
        camera_->applyCamera();
    }
}

ARM void Render::drawScenes()
{
    for (int i = 0; i < 32; i++) {
        if (scenes_[i] != NULL) {
            scenes_[i]->draw();
        }
    }
    func_0206dcf0();
}

ARM void Render::addObject(RenderObject* object)
{
    for (int i = 0; i < 64; i++) {
        if (objects_[i] == NULL) {
            objects_[i] = object;
            return;
        }
    }
}

ARM void Render::removeObject(RenderObject* object)
{
    for (int i = 0; i < 64; i++) {
        if (objects_[i] != NULL && objects_[i] == object) {
            objects_[i] = NULL;
            return;
        }
    }
}

ARM void Render::drawObjects()
{
    for (int i = 0; i < 64; i++) {
        if (objects_[i] != NULL) {
            objects_[i]->draw();
        }
    }
}

ARM void Render::unkfunc_02085254()
{
    if (camera_ == NULL) {
        return;
    }
    for (int i = 0; i < 32; i++) {
        if (unk_184[i] != NULL) {
            unk_184[i]->draw();
        }
    }
}

ARM void Render::updateAnimations()
{
    for (int i = 0; i < 128; i++) {
        if (animations_[i] != NULL) {
            animations_[i]->unkfunc_02082bb4();
        }
    }
}

ARM void Render::addSprite(RenderObject* object)
{
    for (int i = 0; i < 128; i++) {
        if (sprites_[i] == NULL) {
            sprites_[i] = object;
            return;
        }
    }
}

ARM void Render::removeSprite(RenderObject* object)
{
    for (int i = 0; i < 128; i++) {
        if (sprites_[i] != NULL && sprites_[i] == object) {
            sprites_[i] = NULL;
            return;
        }
    }
}

ARM void Render::drawSprites()
{
    setupOrtho2D();
    for (int i = 0; i < 128; i++) {
        if (sprites_[i] != NULL) {
            sprites_[i]->draw();
        }
    }
}

ARM void RenderScene::attachRender(Render* render)
{
    render_ = render;
    render->addScene(this);
}

ARM void RenderScene::detachRender()
{
    if (render_ != NULL) {
        render_->removeScene(this);
        render_ = NULL;
    }
}
