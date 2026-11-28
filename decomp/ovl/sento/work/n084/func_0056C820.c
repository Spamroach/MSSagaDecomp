#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_0059E1CC;
typedef struct EvpfPachiChara { s32 charaNo; s32 model; B3dV3d pos[8]; } EvpfPachiChara;
typedef struct EvpfPachiSlot { s32 handle; s16 state; u16 timer; u16 flags; u16 sleepTime; void *anim; u8 pad10[2]; s16 unk12; u8 pad14[8]; } EvpfPachiSlot;
typedef struct EvpfPachiWork { EvpfPachiChara chara[12]; u8 pad4E0[0x68]; EvpfPachiSlot slot[12]; } EvpfPachiWork;
typedef struct EvpfPachiNode { u8 pad0[0x10]; B3dQuat rot; B3dV3d from; B3dV3d to; f32 duration; f32 time; s32 flags; } EvpfPachiNode;
typedef struct EvpfPachiFaceModel { s32 model; u8 pad4[0x19C]; EvpfPachiNode node[14]; } EvpfPachiFaceModel;
extern B3dQuat D_005CD138[3];
extern void func_0056C820(void);
/* code */
/* Collects the characters that have a face model and sets up their face animation slots. */
void func_0056C820(void)
{
    EvpfPachiWork *work;
    EvpfPachiChara *chara;
    EvpfPachiSlot *slot;
    EvpfPachiFaceModel *face;
    s16 list[32];
    s32 charaNo;
    s32 handle;
    s32 i;
    s32 j;

    if (D_0059E1CC == NULL) {
        return;
    }
    work = (EvpfPachiWork *)D_0059E1CC->state;
    func_0(list);
    chara = work->chara;
    for (i = 0; i < 12; i++) {
        charaNo = list[i];
        if (charaNo < 0) {
            chara->charaNo = -1;
            break;
        }
        handle = func_0(charaNo);
        if (handle >= 0 && B3D_ModelGetFrame(handle, 12) != NULL) {
            chara->charaNo = charaNo;
            chara->model = handle;
            chara++;
        }
    }
    if (i == 12) {
        work->chara[12].charaNo = -1;
    }
    slot = work->slot;
    chara = work->chara;
    for (i = 0; i < 12 && chara->charaNo >= 0; i++, chara++, slot++) {
        slot->handle = i;
        slot->state = 0;
        slot->timer = 0;
        face = (EvpfPachiFaceModel *)func_0(i);
        ((void (*)(s32))func_0)(slot->handle); /* unresolved import, returns nothing */
        face->model = chara->model;
        B3D_GetModel(face->model)->unk54 = (s32)func_0;
        for (j = 7; j >= 0; j--) {
            face->node[j].flags = 0xC0000000;
        }
        face->node[8].rot = D_005CD138[0];
        face->node[9].rot = D_005CD138[1];
        face->node[10].rot = D_005CD138[2];
    }
}
