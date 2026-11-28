#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_KogekiCmdChk(u8 id);
extern s32 SentoNaibu_GetNowCharge(u8 id);
/* code */
/* Checks whether a unit can use a weapon now (attack command allowed, special weapon enabled, enough charge): 0 = yes, -1 = no. */
s32 SentoNaibu_BukiShiyoChk(u8 id, u16 bukiNo)
{
    u16 bukiIdx;
    u8 needCharge;
    u8 nowCharge;

    if (SentoNaibu_KogekiCmdChk(id) == -1) {
        return -1;
    }
    bukiIdx = GLB_DATA->unk22FC[bukiNo].unk20;
    needCharge = GLB_DATA->unkBFA8[bukiIdx].unk0;
    nowCharge = SentoNaibu_GetNowCharge(id);
    if (bukiNo >= 0x19C && bukiNo < 0x1BE && GLB_DATA->unkBFA8[bukiIdx].unk4 == 0) {
        return -1;
    }
    return (nowCharge < needCharge) ? -1 : 0;
}
