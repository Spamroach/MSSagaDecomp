#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0059AD24;
typedef struct EvpfPachiNode { u8 pad0[0x10]; B3dQuat rot; B3dV3d from; B3dV3d to; f32 duration; f32 time; s32 flags; } EvpfPachiNode;
typedef struct EvpfPachiFace { s32 model; u8 pad4[0x19C]; EvpfPachiNode node[14]; } EvpfPachiFace;
extern B3dQuat D_005A5EA8[3];
/* code */
/* Collects the characters that have a face model and sets up their face animation slots. */
void func_0057C0F8(void)
{
    EvpfPachiWork *work;
    EvpfPachiChara *chara;
    EvpfPachiSlot *slot;
    EvpfPachiFace *face;
    s16 list[32];
    s32 charaNo;
    s32 handle;
    s32 i;
    s32 j;

    if (D_0059AD24 == NULL) {
        return;
    }
    work = (EvpfPachiWork *)D_0059AD24->state;
    FMAP_getCharaALL(list);
    chara = work->chara;
    for (i = 0; i < 12; i++) {
        charaNo = list[i];
        if (charaNo < 0) {
            chara->charaNo = -1;
            break;
        }
        handle = FMAP_MlHandleSerch(charaNo);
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
        face = (EvpfPachiFace *)LFaceAnimGetBuf(i);
        LFaceAnimSetDefaultBuf(slot->handle);
        face->model = chara->model;
        B3D_GetModel(face->model)->unk54 = (s32)LFaceAnimCallbackFunc;
        for (j = 7; j >= 0; j--) {
            face->node[j].flags = 0xC0000000;
        }
        face->node[8].rot = D_005A5EA8[0];
        face->node[9].rot = D_005A5EA8[1];
        face->node[10].rot = D_005A5EA8[2];
    }
}
