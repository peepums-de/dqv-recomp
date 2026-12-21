#pragma once
#include <globaldefs.h>
#include "main/status/UseActionParam.hpp"

// Dragon Quest V: an action's checks on its current target
// (src/main/status/DqvActionCheck.cpp, main 0x02039B8C-0x0203B854)
void unkfunc_dqv_02039b8c(status::UseActionParam* param);
status::CharacterStatus* unkfunc_dqv_02039bf8(status::UseActionParam* param);
int checkMahokantaReflect(status::UseActionParam* param);
int checkTargetBeforeHit(status::UseActionParam* param);
int checkTargetZaoraruZaoriku(status::UseActionParam* param);
int checkNotOnDead(status::UseActionParam* param);
void checkTargetBaikiruto(status::UseActionParam* param);
int checkTargetAstoron(status::UseActionParam* param);
void checkTargetFubaha(status::UseActionParam* param);
void checkTargetDefence(status::UseActionParam* param);
int checkTargetJouk(status::UseActionParam* param);
int unkfunc_dqv_0203a278(status::UseActionParam* param);
int checkPoisonAgain(status::UseActionParam* param);
void setMonsterChangeByMp(status::UseActionParam* param);
int checkTargetMahokanta(status::UseActionParam* param);
int checkCarriageArea(status::UseActionParam* param);
int execFieldAction(status::UseActionParam* param);
void unkfunc_dqv_0203a448(status::UseActionParam* param);
void checkTargetAfterHit(status::UseActionParam* param);
void checkTargetReleaseConfusionSleep(status::UseActionParam* param);
void unkfunc_dqv_0203a5b4(status::UseActionParam* param);
void applyMahokite(status::UseActionParam* param);
int checkActorStatusChangeRelease(status::UseActionParam* param);
void checkConfusion(status::UseActionParam* param);
void checkActorKaishin(status::UseActionParam* param);
void unkfunc_dqv_0203aa48(status::UseActionParam* param);
int execBefore(status::UseActionParam* param);
int checkActorAstoron(status::UseActionParam* param);
int checkSpazz(status::UseActionParam* param);
int checkSleep(status::UseActionParam* param);
int checkActorRest(status::UseActionParam* param);
int checkTimeStop(status::UseActionParam* param);
int unkfunc_dqv_0203ae40(status::UseActionParam* param);
int checkMahoton(status::UseActionParam* param);
int checkActorInCarriage(status::UseActionParam* param);
int checkUseMp(status::UseActionParam* param);
int checkFizzleZone(status::UseActionParam* param);
int checkActorCurses(status::UseActionParam* param);
int checkMinadein(status::UseActionParam* param);
void useMp(status::UseActionParam* param);
int isUseMp(status::UseActionParam* param);
void applyTame(status::UseActionParam* param);
void checkActorManusa(status::UseActionParam* param);
void checkActorBaikiruto(status::UseActionParam* param);
void applyActorEffectModifiers(status::UseActionParam* param);
void applyMissAttack(status::UseActionParam* param);
void checkActorDouble(status::UseActionParam* param);
void applySlayerWeapons(status::UseActionParam* param);
void unkfunc_dqv_0203b664(status::UseActionParam* param);
void applyDrainWeapon(status::UseActionParam* param);
void applyTargetEffectModifiers(status::UseActionParam* param);
void unkfunc_dqv_0203b668(status::UseActionParam* param);
int checkSelfTargetAlive(status::UseActionParam* param);

// Dragon Quest V: base_action.cpp's (main 0x0203CEC8-0x0203E380)
void unkfunc_dqv_0203cec8();
void unkfunc_dqv_0203cf30(int flag);
int unkfunc_dqv_0203cf50(status::UseActionParam* param);    // the action's param is not read
void unkfunc_dqv_0203cfc4(int actionIndex);
void unkfunc_dqv_0203cfd4();
void unkfunc_dqv_0203cff0(status::UseActionParam* param);
void unkfunc_dqv_0203d008(status::UseActionParam* param);
void unkfunc_dqv_0203d078(status::UseActionParam* param);
void unkfunc_dqv_0203d088(status::UseActionParam* param, int ratio);
void unkfunc_dqv_0203d0a0(status::UseActionParam* param, int flag);
void unkfunc_dqv_0203d0d4(status::UseActionParam* param);
void unkfunc_dqv_0203d10c(status::UseActionParam* param);
void unkfunc_dqv_0203d144(status::UseActionParam* param);
void unkfunc_dqv_0203d1b4(status::UseActionParam* param, int ratio, int offset);
void unkfunc_dqv_0203d208(status::UseActionParam* param);
void unkfunc_dqv_0203d218(status::UseActionParam* param);
void unkfunc_dqv_0203d398(status::UseActionParam* param);
void unkfunc_dqv_0203d864(status::UseActionParam* param);
void setActionEffectValueException(status::UseActionParam* param);
void unkfunc_dqv_0203dcac(status::UseActionParam* param);
int unkfunc_dqv_0203dd18(status::UseActionParam* param);
int unkfunc_dqv_0203de70(status::UseActionParam* param);
int execActionAfterOne(status::UseActionParam* param);
int execActionAfter(status::UseActionParam* param, int flag);

// Dragon Quest V: DqvActionEffectExec.cpp's (main 0x02043B38-0x02044330)
int unkfunc_dqv_02043b38(status::UseActionParam* param);    // the effect by the damage type (DQIV: execActionEffect)
void execActionAddDamage(status::UseActionParam* param);   // actions 0x53-0x55 (DQIV: execAddDamage)
void execActionAddDamageItemForceE(status::UseActionParam* param);   // the weapons (DQIV: execAddDamageItemForceE)
