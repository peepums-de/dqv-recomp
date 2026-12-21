// Dragon Quest V: not in DQIV. A world map symbol's texture animated from an
// archive's frames (Thumb, ov005; the water gate's, watergate.pack): every 8
// update calls the next of 8 frames is copied over the symbol's texture, and
// after the last the archive is let go.
#pragma ipa file
#include "ov001/Commands/FieldScriptCommand.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/dss/UnkMemory.hpp"

THUMB DqvFieldTexAnim::DqvFieldTexAnim() : active_(0)
{
}

THUMB DqvFieldTexAnim::~DqvFieldTexAnim()
{
}

THUMB void DqvFieldTexAnim::load(const char* name)
{
    data_.setup(name, 1, 0);
    active_ = 1;
    frame_ = 0;
}

THUMB void DqvFieldTexAnim::update(TextureObject* texture)
{
    if (active_ != 0 && texture != NULL) {
        int n = frame_ / 8;
        if (n == 8) {
            unload();
            return;
        }
        if (frame_ % 8 == 0) {
            texture->transferFrom((TextureObject*)getArchiveFile(data_.getAddr(), n), 0);
        }
        frame_++;
    }
}

THUMB void DqvFieldTexAnim::unload()
{
    data_.cleanup();
    active_ = 0;
}

// DQV: not used by any code (its static initializer is ARM)
ARM
DataObject data_ov005_0216d990;
