#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_0();
extern Task *D_0059E1CC;
extern Task *D_0059E1C8;
typedef struct EvpfPachiChara { s32 charaNo; u8 pad4[0x64]; } EvpfPachiChara;
typedef struct EvpfPachiSlot { s32 handle; s16 state; u8 pad6[2]; u16 flags; u16 sleepTime; u8 padC[6]; s16 unk12; u8 pad14[8]; } EvpfPachiSlot;
typedef struct EvpfPachiWork { EvpfPachiChara chara[12]; u8 pad4E0[0x68]; EvpfPachiSlot slot[12]; } EvpfPachiWork;
typedef struct EvpfPakWork { void *data; f32 speed; s32 unk8; s32 unkC; u32 flags; u8 pad14[0x34]; s16 charaNo; s16 unk4A; s16 unk4C; u8 pad4E[2]; } EvpfPakWork;
typedef struct EvpfPakData { u8 pad0[8]; f32 rate; u16 frames; } EvpfPakData;
typedef struct EvpfPakMorph { u8 pad0[0x40]; s32 flags; } EvpfPakMorph;
typedef struct EvpfPakModel { u8 pad0[0x448]; EvpfPakMorph morph[4]; } EvpfPakModel;
extern void func_0056BC28(Task *task);
extern s32 func_0056BA48(s32 charaNo, void *data, s32 mode, s32 arg3);
/* code */
/* Starts the lip-sync pack `data` on a character's face model; returns its frame count (0 on failure). */
s32 func_0056BA48(s32 charaNo, void *data, s32 mode, s32 arg3)
{
    EvpfPakData *pak = (EvpfPakData *)data;
    EvpfPachiWork *pachi;
    EvpfPakWork *work;
    EvpfPakModel *model;
    EvpfPakMorph *morph;
    Task *task;
    s32 handle;
    s32 i;
    s32 ch;

    handle = -1;
    if (D_0059E1CC == NULL) {
        return 0;
    }
    pachi = (EvpfPachiWork *)D_0059E1CC->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == pachi->chara[i].charaNo) {
            if (pachi->slot[i].unk12 == -1) {
                return 0;
            }
            handle = pachi->slot[i].handle;
            break;
        }
    }
    if (handle < 0) {
        return 0;
    }
    if (D_0059E1C8 == NULL) {
        task = SYS_RgstTask(func_0056BC28, 0x50, 1);
        memset(task->state, 0, 0x50);
        D_0059E1C8 = task;
    }
    work = (EvpfPakWork *)D_0059E1C8->state;
    work->data = pak;
    work->speed = (f32)pak->frames / pak->rate;
    work->unkC = handle;
    work->charaNo = charaNo;
    work->unk4A = arg3;
    work->flags = 0x80000000;
    work->unk8 = 0;
    work->unk4C = 0;
    if (mode != 0) {
        work->flags = 0xC0000000;
    }
    model = (EvpfPakModel *)func_0(work->unkC);
    morph = model->morph;
    for (ch = 0; ch < 4; ch++, morph++) {
        if (ch == 0) {
            morph->flags = 0xA0000000;
        } else {
            morph->flags = 0xC0000000;
        }
    }
    return pak->frames;
}
