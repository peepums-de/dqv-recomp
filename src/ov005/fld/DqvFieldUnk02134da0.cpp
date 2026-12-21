// Dragon Quest V: not in DQIV. The world map's effect manager (Thumb, ov005):
// up to 16 CommonEffectScreens from its CommonEffectResource, started at a
// place by id, drawn every other frame and let go when they end; FieldSystem
// runs it in each of its phases.
#pragma ipa file
#include "ov005/fld/FieldParts.hpp"
#include "main/dss/Display.hpp"

int DqvFieldUnk02134da0::s_count;

THUMB DqvFieldUnk02134da0::DqvFieldUnk02134da0()
{
}

THUMB DqvFieldUnk02134da0::~DqvFieldUnk02134da0()
{
}

THUMB DqvFieldUnk02134da0* DqvFieldUnk02134da0::getSingleton()
{
    static DqvFieldUnk02134da0 instance;
    return &instance;
}

THUMB void DqvFieldUnk02134da0::initialize()
{
    pool_.clear();
    resource_.initialize();
    s_count = 0;
}

THUMB void DqvFieldUnk02134da0::terminate()
{
    for (int i = 0; i < 16; i++) {
        if (effect_[i] != NULL) {
            stopEffect(i);
        }
    }
    pool_.unkfunc_dqv_021350d4();
    resource_.terminate();
}

THUMB int DqvFieldUnk02134da0::startEffect(int id, dss::Fix32Vector3 pos)
{
    for (int i = 0; i < 16; i++) {
        if (effect_[i] == NULL) {
            effect_[i] = pool_.get(0);
            effect_[i]->setup(resource_.getResource(id));
            effect_[i]->start(id);
            dss::Fix32Vector3 position = pos;
            effect_[i]->setPosition(position);
            s_count++;
            return i;
        }
    }
    return 0;
}

THUMB void DqvFieldUnk02134da0::stopEffect(int index)
{
    pool_.release(effect_[index]->unkvirt_10());
    resource_.restoreResource(effect_[index]->id_);
    effect_[index]->stop();
    effect_[index] = NULL;
    s_count--;
}

THUMB void DqvFieldUnk02134da0::draw()
{
    if (s_count != 0) {
        for (int i = 0; i < 16; i++) {
            if (effect_[i] != NULL) {
                if (getDisplayFrame() & 1) {
                    effect_[i]->draw();
                }
                if (effect_[i]->active_ == 0) {
                    stopEffect(i);
                }
            }
        }
    }
}

THUMB void DqvFieldUnk02134da0::execute()
{
    if (s_count != 0) {
        for (int i = 0; i < 16; i++) {
            if (effect_[i] != NULL) {
                effect_[i]->execute();
                if (effect_[i]->active_ == 0) {
                    stopEffect(i);
                }
            }
        }
    }
}

THUMB DqvFieldEffectScreen::DqvFieldEffectScreen()
{
}

THUMB DqvFieldEffectScreen::~DqvFieldEffectScreen()
{
}

THUMB void DqvFieldEffectScreen::start(int id)
{
    DqvFieldEffect::start(id);
    effect_.start();
}

THUMB void DqvFieldEffectScreen::setup(cmn::CommonEffectData* data)
{
    effect_.setup(data, 1);
}

THUMB void DqvFieldEffectScreen::execute()
{
}

THUMB void DqvFieldEffectScreen::draw()
{
    if (active_ != 0) {
        effect_.draw();
        if (effect_.isEnd()) {
            active_ = 0;
        }
    }
}

THUMB void DqvFieldEffectScreen::stop()
{
    DqvFieldEffect::stop();
    effect_.cleanup(1);
}

THUMB void DqvFieldEffectScreen::setPosition(dss::Fix32Vector3& pos)
{
    position_ = pos;
    effect_.setPosition(position_);
}

THUMB int DqvFieldEffectScreen::isEnd()
{
    if (effect_.isEnd()) {
        return 1;
    }
    return 0;
}
