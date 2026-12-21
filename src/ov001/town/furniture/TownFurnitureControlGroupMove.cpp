// Dragon Quest V only: the furniture control that moves a group of map
// objects (those whose flags have a bit of the mask) a step each frame
#include "ov000/town/TownFurnitureControl.hpp"
#include "ov000/town/TownStageManager.hpp"

THUMB TownFurnitureControlGroupMove::TownFurnitureControlGroupMove()
{
}

THUMB TownFurnitureControlGroupMove::~TownFurnitureControlGroupMove()
{
}

THUMB void TownFurnitureControlGroupMove::setGroupMove(int mask, int frame, dss::Fix32Vector3& vec)
{
    add_ = vec;
    TownFurnitureControlBase::setup(mask, frame);
}

THUMB void TownFurnitureControlGroupMove::execute()
{
    if (enable_) {
        counter_++;
        TownStageManager::getSingleton()->addGroupPos(uid_, add_);
        if (counter_ >= frame_) {
            enable_ = 0;
        }
    }
}

THUMB void TownFurnitureControlGroupMove::cleanup()
{
    TownFurnitureControlBase::cleanup();
}
