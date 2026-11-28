#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoActHit { u8 result; u8 pad1[0xB]; } SentoActHit;
typedef struct SentoActResult { u8 chara[0xD]; u8 kind; u16 waza; u8 pad10[2]; u8 unk12; u8 pad13[0x15]; u8 unk28; u8 pad29[9]; u8 unk32; u8 pad33[0x35]; u8 unk68; SentoActHit hit[11]; u8 unkED[11][12]; u8 pad171[3]; s32 unk174[11][12]; s16 unk384[11][12]; u8 unk48C[11][12]; s32 hp[11][12]; s16 tp[11][12]; s32 unk828[11][12]; u8 padA38[0x210]; } SentoActResult;
/* code */
/* Returns 1 when the battle is decided after this action (one side wiped out or a hit result says so). */
s32 func_00562018(SentoActResult *act)
{
    s32 i;
    u8 no;
    u8 mikata;
    u8 teki;

    for (i = 0; i < 11; i++) {
        if (act->hit[i].result == 8) {
            return 1;
        }
        if (act->hit[i].result == 9) {
            return 0;
        }
    }
    mikata = 0;
    for (no = 0; no < 3; no++) {
        if (Naibu_GetNowHp(no) > 0) {
            mikata++;
        }
    }
    teki = 0;
    for (no = 6; no < 11; no++) {
        if (GLB_DATA->unk12F60[no - 6].unk0 != 0xFFFF && Naibu_GetNowHp(no) > 0) {
            teki++;
        }
    }
    if (mikata != 0 && teki != 0) {
        return 0;
    }
    return 1;
}
