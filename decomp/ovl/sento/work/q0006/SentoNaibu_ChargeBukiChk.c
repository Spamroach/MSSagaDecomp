#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_KogekiCmdChk(u8 id);
extern s32 SentoNaibu_GetNowCharge(u8 id);
/* code */
/* Checks whether a charge skill can be used with a weapon (weapon kind fits the skill, weapon charge cost within the skill level): 0 = yes, -1 = no. */
s32 SentoNaibu_ChargeBukiChk(u8 id, u16 bukiNo, u16 chargeNo)
{
    u16 bukiIdx;
    u8 kind;
    u8 needCharge;

    if (SentoNaibu_KogekiCmdChk(id) == -1) {
        return -1;
    }
    bukiIdx = GLB_DATA->unk22FC[bukiNo].unk20;
    needCharge = GLB_DATA->unkBFA8[bukiIdx].unk0;
    kind = GLB_DATA->unkBFA8[bukiIdx].unkF;
    SentoNaibu_GetNowCharge(id);
    switch (chargeNo) {
    case 0x15:
    case 0x16:
        if (!(kind >= 5 && kind <= 0x1A) && !(kind >= 0x1F && kind <= 0x22)) {
            if (kind != 0x24) {
                return -1;
            }
        }
        if (needCharge > 3) {
            return -1;
        }
        return 0;
    case 0x17:
    case 0x18:
        if (!(kind >= 5 && kind <= 0x1A) && !(kind >= 0x1F && kind <= 0x22)) {
            if (kind != 0x24) {
                return -1;
            }
        }
        if (needCharge > 4) {
            return -1;
        }
        return 0;
    case 0x19:
        if (!(kind >= 5 && kind <= 0x1A) && !(kind >= 0x1F && kind <= 0x22)) {
            if (kind != 0x24) {
                return -1;
            }
        }
        if (needCharge > 5) {
            return -1;
        }
        return 0;
    case 0x1A:
    case 0x1B:
        if (!(kind >= 5 && kind <= 0x1A) && !(kind >= 0x1F && kind <= 0x22)) {
            if (kind != 0x24) {
                return -1;
            }
        }
        return 0;
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
        if (!(kind >= 5 && kind <= 0x10)) {
            return -1;
        }
        if (needCharge > 3) {
            return -1;
        }
        return 0;
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x39:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x48:
    case 0x49:
    case 0x4C:
    case 0x4D:
    case 0x4F:
    case 0x52:
    case 0x53:
    case 0x55:
    case 0x59:
    case 0x60:
    case 0x64:
    case 0x66:
    case 0x69:
    case 0x6B:
    case 0x6E:
        return 0;
    default:
        return -1;
    }
}
