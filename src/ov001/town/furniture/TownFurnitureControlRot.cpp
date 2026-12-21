// Dragon Quest V only: the furniture control that turns a map object from
// one rotation to another (like TownFurnitureControlMove for positions)
#include "ov000/town/TownFurnitureControl.hpp"
#include "ov000/town/TownStageManager.hpp"

THUMB TownFurnitureControlRot::TownFurnitureControlRot()
{
}

THUMB TownFurnitureControlRot::~TownFurnitureControlRot()
{
}

THUMB void TownFurnitureControlRot::setFurnitureRot(int uid, int frame, dss::Fix32Vector3& start, dss::Fix32Vector3& goal)
{
    start_ = start;
    goal_ = goal;
    TownFurnitureControlBase::setup(uid, frame);
}

THUMB void TownFurnitureControlRot::execute()
{
    if (enable_) {
        counter_++;
        dss::Fix32Vector3 diff = goal_ - start_;
        dss::Fix32Vector3 rot = start_ + (diff * counter_ / frame_);
        TownStageManager::getSingleton()->setMapUidRot(uid_, rot);
        if (counter_ >= frame_) {
            enable_ = 0;
        }
    }
}

THUMB void TownFurnitureControlRot::cleanup()
{
    TownFurnitureControlBase::cleanup();
}
