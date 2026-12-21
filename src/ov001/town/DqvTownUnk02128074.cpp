// Dragon Quest V: not in DQIV (name not known). After a member was renamed
// (data_020ef2f0.unk_3c), the darkness mask closes a circle on the player, the
// jingle plays, and the circle opens again (include/ov000/town/TownStageManager.hpp).
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/object/BillboardCharacter.hpp"

THUMB DqvTownUnk02128074::DqvTownUnk02128074()
    : done_(1), closing_(0), size_(0), alpha_(0)
{
}

THUMB DqvTownUnk02128074::~DqvTownUnk02128074()
{
}

THUMB DqvTownUnk02128074* unkfunc_dqv_02128074()
{
    static DqvTownUnk02128074 singleton;
    return &singleton;
}

THUMB void DqvTownUnk02128074::unkfunc_dqv_021280b0()
{
    size_ = 0x80;
    alpha_ = 0;
    done_ = 0;
    closing_ = 1;
    DqvTownUnk02152b9c::getSingleton()->setMaskAround(&TownPlayerManager::getSingleton()->getPosition());
    DqvTownUnk02152b9c::getSingleton()->setMaskHoleSize(size_);
    DqvTownUnk02152b9c::getSingleton()->setMaskHoleAlpha(1);
    DqvTownUnk02152b9c::getSingleton()->setMaskAlpha(alpha_);
}

THUMB void DqvTownUnk02128074::unkfunc_dqv_02128100()
{
    if (data_020ef2f0.unk_3c) {
        if (data_020c3d30.unk_20 == 1) {
            data_020c3d30.unkfunc_dqv_02030a84();
            return;
        }
        if (closing_ == 1) {
            if (alpha_ == 0) {
                TownPlayerManager::getSingleton()->setLock(1);
                TownStageManager::getSingleton()->unkfunc_dqv_02141be0(1);
                BillboardCharacter::setAllCharaAnim(0);
            }
            if (size_ < 0x40) {
                data_020c3d30.unkfunc_dqv_02030944(1, 0);
                closing_ = 0;
                return;
            }
            if (alpha_ < 0x30) {
                alpha_++;
                DqvTownUnk02152b9c::getSingleton()->setMaskAlpha(alpha_ / 2);
            }
            size_--;
            DqvTownUnk02152b9c::getSingleton()->setMaskHoleSize(size_);
        } else if (size_ < 0x80) {
            if (alpha_ != 0) {
                alpha_--;
                DqvTownUnk02152b9c::getSingleton()->setMaskAlpha(alpha_ / 2);
            }
            size_++;
            DqvTownUnk02152b9c::getSingleton()->setMaskHoleSize(size_);
        } else {
            DqvTownUnk02152b9c::getSingleton()->clearMask();
            data_020ef2f0.unk_3c = 0;
            TownPlayerManager::getSingleton()->setLock(0);
            TownStageManager::getSingleton()->unkfunc_dqv_02141be0(0);
            BillboardCharacter::setAllCharaAnim(1);
            done_ = 1;
        }
    }
}
