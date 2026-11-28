#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_0();
extern Task *D_0059E1CC;
typedef struct EvpfPachiChara { s32 charaNo; s32 model; B3dV3d pos[8]; } EvpfPachiChara;
typedef struct EvpfPachiSlot { s32 handle; s16 state; u16 timer; u16 flags; u16 sleepTime; void *anim; s16 unk10; s16 unk12; u8 pad14[8]; } EvpfPachiSlot;
typedef struct EvpfPachiWork { EvpfPachiChara chara[12]; u8 pad4E0[0x68]; EvpfPachiSlot slot[12]; } EvpfPachiWork;
typedef struct EvpfPachiNode { u8 pad0[0x10]; B3dQuat rot; B3dV3d from; B3dV3d to; f32 duration; f32 time; s32 flags; } EvpfPachiNode;
typedef struct EvpfPachiFace { s32 model; u8 pad4[0x19C]; EvpfPachiNode node[14]; } EvpfPachiFace;
extern B3dQuat D_005CD138[3];
/* code */
/* Adds the characters that appeared since the face task started: gives each new one with a face model a free face slot. */
void EVPF_PachiReset(void)
{
    EvpfPachiWork *work;
    EvpfPachiChara *chara;
    EvpfPachiSlot *slot;
    EvpfPachiFace *face;
    s16 list[32];
    s32 n;
    s32 charaNo;
    s32 handle;
    s32 found;
    s32 i;
    s32 j;
    s32 k;

    if (D_0059E1CC == NULL) {
        return;
    }
    work = (EvpfPachiWork *)D_0059E1CC->state;
    func_0(list);
    found = 0;
    for (n = 0; (charaNo = list[n]) >= 0; n++, found = 0) {
        for (i = 0; i < 12 && work->chara[i].charaNo >= 0; i++) {
            if (work->chara[i].charaNo == charaNo) {
                found = 1;
                break;
            }
        }
        if (i == 12) {
            work->chara[12].charaNo = -1;
        }
        if (found || i >= 12) {
            continue;
        }
        handle = func_0(charaNo);
        if (handle < 0 || B3D_ModelGetFrame(handle, 12) == NULL) {
            continue;
        }
        chara = &work->chara[i];
        chara->charaNo = charaNo;
        chara->model = handle;
        chara[1].charaNo = -1;
        slot = &work->slot[i];
        slot->handle = -1;
        /* find a face handle no other slot uses */
        for (j = 0; j < 12; j++) {
            found = 0;
            for (k = 0; k < 12 && work->chara[k].charaNo >= 0; k++) {
                if (work->slot[k].handle == j) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                slot->handle = j;
                break;
            }
        }
        if (slot->handle < 0) {
            slot->handle = 0;
            return;
        }
        slot->state = 0;
        slot->timer = 0;
        face = (EvpfPachiFace *)func_0(slot->handle);
        ((void (*)(s32))func_0)(slot->handle); /* unresolved import, returns nothing */
        face->model = work->chara[i].model;
        B3D_GetModel(face->model)->unk54 = (s32)func_0;
        for (k = 7; k >= 0; k--) {
            face->node[k].flags = 0xC0000000;
        }
        face->node[8].rot = D_005CD138[0];
        face->node[9].rot = D_005CD138[1];
        face->node[10].rot = D_005CD138[2];
    }
}
