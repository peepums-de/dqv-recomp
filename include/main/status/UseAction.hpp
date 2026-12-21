#pragma once 
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/UseItem.hpp"
#include "main/status/HaveStatusInfo.hpp"

namespace status
{
    struct UseAction {
        enum UseType {
            Myself = 0,
            Friend = 1,
            Enemy = 2,
            Both = 3,
            None = 4
        };
        enum ActionType {
            ActionTypeNone = 0,
            ActionTypeMagic = 1,
            ActionTypeSkill = 2
        };
        enum AIType {
            Attack = 0,
            Defence = 1,
            Assist = 2,
            Recovery = 3,
            Invalid = 4
        };
        enum DamageType {
            DamageTypeNone = 0,
            DamageTypeDamage = 1,
            DamageTypeRecovery = 2,
            DamageTypeInstantDeath = 3,
            DamageTypeRebirth = 4,
            DamageTypeAddMp = 5,
            DamageTypeSubMp = 6,
            DamageTypeStatusClear = 7,
            DamageTypeAstoron = 8,
            DamageTypeSpazz = 9,
            DamageTypeSleep = 10,
            DamageTypeManusa = 11,
            DamageTypeBaikiruto = 12,
            DamageTypeFubaha = 13,
            DamageTypeMahokanta = 14,
            DamageTypeMahosute = 15,
            DamageTypeMosyasu = 16,
            DamageTypePowerSave = 17,
            DamageTypeMahoton = 18,
            DamageTypeDragoram = 19,
            DamageTypeConfusion = 20,
            DamageTypePath1 = 21,
            DamageTypePoison = 22,
            DamageTypeMOUDOKU = 23,
            DamageTypeDefenceChange = 24,
            DamageTypeAgilityChange = 25,
            DamageTypeFeather = 26,
            DamageTypeKOORITSUKI = 27,
            DamageTypeLight = 28,
            DamageTypeWOOLGUARD = 29,
            DamageTypeMAHOTAN = 30,
            DamageTypeMAHOKITE = 31,
            DamageTypeOIKAZE = 32,
            DamageTypeHENSHIN = 33,
            DamageTypeMIKAWASHIKYAKU = 34,
            DamageTypeSEIREINOUTA = 35,
            DamageTypeODORIFUUJI = 36,
            DamageTypeKUSUGURINOKEI = 37,
            DamageTypeMDEF_HENKA = 38,
            DamageTypeDefence = 39,
            DamageTypeFizzleZone = 40,
            DamageTypeTimeStop = 41,
            DamageTypeHIKARI = 42,
            DamageTypeMAX = 43
        };

        static void func_02021b4c(int index);      // DQV: reads the action into data_020a3138
        static void initialize();
        static int func_02021b9c(int actionIndex);
        static int func_02021bb0(int actionIndex);
        static int func_02021bc4(int actionIndex);
        static bool func_02021be0(int actionIndex);
        static bool func_02021c08(int actionIndex);
        static int getUseMp(int actionIndex);
        static int getMenuMessage(int actionIndex);
        static int getWordDBIndex(int actionIndex);
        static UseItem::UseType getUseType(int itemIndex);
        static UseItem::UseArea getUseArea(int itemIndex);
        static int getEffectValueToMonster(int actionIndex);
        static int getEffectValueToPlayer(int actionIndex);
        static int getEffectValueForAvarage(int actionIndex);
        static int getEffectValueToMonsterMin(int actionIndex);
        static int getEffectValueToPlayerMin(int actionIndex);
        static DamageType getDamageType(int actionIndex);
        static bool func_02021e80(int actionIndex);
        static bool func_02021ea0(int actionIndex);
        static bool func_02021ec4(int actionIndex);
        static bool func_02021ee8(int actionIndex);
        static bool func_02021f0c(int actionIndex);
        static bool func_02021f30(int actionIndex);
        static bool func_02021f54(int actionIndex);
        static bool func_02021f78(int actionIndex);
        static bool func_02021f98(int actionIndex);
        static bool func_02021fbc(int actionIndex);
        static bool func_02021fe0(int actionIndex);
        static bool func_02022004(int actionIndex);
        static bool func_02022028(int actionIndex);
        static bool func_0202204c(int actionIndex);
        static bool func_0202206c(int actionIndex);
        static bool func_02022090(int actionIndex);
        static bool func_020220b4(int actionIndex);
        static bool func_020220d8(int actionIndex);
        static bool isMahoton(int actionIndex);
        static bool func_02022120(int actionIndex);
        static bool func_02022144(int actionIndex);
        static bool isUse(int actionIndex, status::HaveStatusInfo* actorStatusInfo);
        static AIType getAIType(int actionIndex);
        static ActionType getActionType(int actionIndex);
        static void execUse(UseActionParam* useActionParam);
    };

}
