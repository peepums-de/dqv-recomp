// Dragon Quest V: from DQIV-DECOMP's src/main/object/ModelObject.cpp, changed to DQV's: the model
// in a base class of its own (ModelObjectSimple), new setups, the animation file flag
#include "main/object/ModelObject.hpp"

extern int g_modelSkipTexSetup;  // ModelResource.cpp: the next model load keeps the textures

dss::Fix32 ModelObject::defaultScale(FX32_ONE * 6);

// DQV: a class of its own (ModelObjectSimple) holds the model
ARM void ModelObjectSimple::setup(const char* name, int flag)
{
    modelData_.setup(name, flag, 0);
    modelResource_.setup(modelData_.getAddr());
    unkfunc_02085370(&modelResource_);
    vf00();
}

ARM void ModelObjectSimple::vf00()
{
    ModelObjectBase::vf00();
}

ARM void ModelObjectSimple::vf04()
{
    ModelObjectBase::vf04();
    modelData_.cleanup();
    modelResource_.cleanup();
}

ARM void ModelObject::setup(const char* name, const char* animName, int flag)
{
    modelData_.setup(name, flag, 0);
    modelResource_.setup(modelData_.getAddr());
    unkfunc_02085370(&modelResource_);
}

ARM void ModelObject::setup(void* model, int flag)
{
    modelData_.setup(model);
    if (flag == 0) {
        g_modelSkipTexSetup = 1;
    }
    modelResource_.setup(modelData_.getAddr());
    unkfunc_02085370(&modelResource_);
    vf00();
}

ARM void ModelObject::vf00()
{
    m_play_flag = 0;
    m_animation_index = 0;
}

ARM void ModelObject::unkfunc_020587d4(const char* name, int index, int flag)
{
    DataObject& data = animData_[index];
    data.setup(name, flag, 0);
    if (data.getAddr() == 0) {
        return;
    }
    animation_[index].unkfunc_02082b18(data.getAddr(), modelResource_.getModel());
    unkfunc_0208569c(animation_[index].obj_);
    if (index == 0) {
        animation_[index].obj_->ratio = FX32_ONE;
    } else {
        animation_[index].obj_->ratio = 0;
    }
}

ARM void ModelObject::unkfunc_0205887c(void* animation, int index)
{
    DataObject& data = animData_[index];
    data.setup(animation);
    if (data.getAddr() == 0) {
        return;
    }
    animation_[index].unkfunc_02082b18(data.getAddr(), modelResource_.getModel());
    unkfunc_0208569c(animation_[index].obj_);
}

ARM void ModelObject::cleanup(int flag)
{
    for (int i = 0; i < 6; i++) {
        if (animData_[i].getAddr()) {
            unkfunc_020856ac(animation_[i].obj_);
            animation_[i].unkfunc_02082b7c();
        }
    }
    ModelObjectBase::vf04();
    modelData_.cleanup();
    for (int i = 0; i < 6; i++) {
        animData_[i].cleanup();
    }
    if (flag) {
        modelResource_.cleanup();
    }
}

ARM void ModelObject::draw()
{
    if (!m_play_flag) {
        return;
    }
    ModelObjectBase::draw();
    if (!m_pause_flag) {
        for (int i = 0; i < 6; i++) {
            if (animData_[i].getAddr()) {
                animation_[i].unkfunc_02082bb4();
            }
        }
    }
    if (animation_[m_animation_index].unkfunc_02082bfc()) {
        m_play_flag = 0;
    }
}

ARM void ModelObject::start(int loop)
{
    m_play_flag = 1;
    for (int i = 0; i < 6; i++) {
        if (animData_[i].getAddr()) {
            animation_[i].unkfunc_02082b90(loop);
        }
    }
}

ARM void ModelObject::startAnimation(int index, int loop)
{
    for (int i = 0; i < 6; i++) {
        if (animData_[i].getAddr()) {
            if (i == index) {
                animation_[i].obj_->ratio = FX32_ONE;
            } else {
                animation_[i].obj_->ratio = 0;
            }
        }
    }
    m_animation_index = index;
    start(loop);
}

ARM void ModelObject::setScale(dss::Fix32 scale)
{
    dss::Fix32Vector3 v(defaultScale, defaultScale, defaultScale);
    v *= scale;
    unkfunc_020856bc(v);
}

ARM void ModelObject::setScale(const dss::Fix32Vector3& scale)
{
    unkfunc_020856bc(scale);
}

ARM void ModelObject::setPosition(const dss::Fix32Vector3& position)
{
    unkfunc_020856cc(position);
}

ARM void ModelObject::setRotationIdx(const dss::Vector3<short>& rotation)
{
    unkfunc_020856e0(rotation);
}

ARM void ModelObject::pause(int flag)
{
    m_pause_flag = flag;
}
