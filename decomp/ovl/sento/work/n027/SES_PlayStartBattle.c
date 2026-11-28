#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005950B4;
typedef struct SesMainWork { u8 unk0; u8 unk1; u8 step; u8 unk3; u8 unk4; u8 unk5; u8 unk6; u8 pad7[3]; u8 unkA; } SesMainWork;
typedef struct SesAnimSlot { u8 unk0; u8 pad1; u16 fileNo; } SesAnimSlot;
extern SesAnimSlot D_005E0F64[];
extern SesAnimSlot D_005E1084[];
typedef struct SesBattleInfo { u8 pad0[4]; u16 unk4; u16 unk6; u8 pad8[0x20]; } SesBattleInfo;
extern u16 D_005DFD10[];
extern SesBattleInfo D_005DFD28[];
typedef struct SesCamEntry { s32 unk0; s32 unk4; } SesCamEntry;
extern s32 D_005997C8[];
extern SesCamEntry D_00599BC8[];
extern s32 D_00599BE8;
extern s32 D_005E0E9C;
extern f32 D_005E0EA0;
extern f32 D_005E0EA4;
extern u8 D_005E0EA8[11];
/* code */
/* Starts battle playback for the given scene: binds the requested animations and sets up the scene camera. */
void SES_PlayStartBattle(u8 scene)
{
    SesMainWork *work = (SesMainWork *)D_005950B4->state;
    SesAnimSlot *slot;
    SesAnimSlot *req;
    SesBattleInfo *info;
    s32 i;

    work->step = 1;
    work->unk5 = 0;
    work->unk3 = 0;
    work->unk6 = scene;
    slot = D_005E0F64;
    req = D_005E1084;
    for (i = 0x24; i < 0x49; i++, slot++, req++) {
        slot->fileNo = req->fileNo;
        slot->unk0 = req->unk0;
        if (slot->fileNo != 0xFFFF) {
            B3D_SetAnimation(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo))), i);
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
            req->fileNo = 0xFFFF;
        }
    }
    info = &D_005DFD28[D_005DFD10[scene]];
    if (info->unk4 == 0x2A || info->unk4 == 0x4C) {
        D_005E0E9C = D_005997C8[info->unk6];
        D_005E0EA4 = D_005E0EA0 = 0.0f;
        for (i = 0; i < 11; i++) {
            D_005E0EA8[i] = 0;
        }
    } else if (info->unk4 == 0x5E) {
        if (info->unk6 == 0x42) {
            D_005E0E9C = D_00599BE8;
        } else {
            D_005E0E9C = D_00599BC8[info->unk6 - 0x28].unk0;
        }
        D_005E0EA4 = D_005E0EA0 = 0.0f;
        for (i = 0; i < 11; i++) {
            D_005E0EA8[i] = 0;
        }
    }
}
