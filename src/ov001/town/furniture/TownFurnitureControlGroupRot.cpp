// Dragon Quest V only: the furniture control that turns a group of map
// objects (those whose flags have a bit of the mask) a step each frame
#include "ov000/town/TownFurnitureControl.hpp"
#include "ov000/town/TownStageManager.hpp"

THUMB TownFurnitureControlGroupRot::TownFurnitureControlGroupRot()
{
}

THUMB TownFurnitureControlGroupRot::~TownFurnitureControlGroupRot()
{
}

THUMB void TownFurnitureControlGroupRot::setGroupRot(int mask, int frame, dss::Fix32Vector3& vec)
{
    add_ = vec;
    TownFurnitureControlBase::setup(mask, frame);
}

THUMB void TownFurnitureControlGroupRot::execute()
{
    if (enable_) {
        counter_++;
        TownStageManager::getSingleton()->addGroupRot(uid_, add_);
        if (counter_ >= frame_) {
            enable_ = 0;
        }
    }
}

THUMB void TownFurnitureControlGroupRot::cleanup()
{
    TownFurnitureControlBase::cleanup();
}

ARM bool TownFurnitureControlBase::isEnd()
{
    return enable_ == 0;
}
