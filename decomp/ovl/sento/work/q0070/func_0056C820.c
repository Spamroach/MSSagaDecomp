#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern B3dQuat D_005CD138[3];
extern void func_0056C820(void);
/* code */
/* Collects the characters that have a face model and sets up their face animation slots. */
void func_0056C820(void)
{
    EvpfPachiWork *work;
    EvpfPachiChara *chara;
    EvpfPachiFace *slot;
    LFaceAnimBuf *face;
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
    slot = work->face;
    chara = work->chara;
    for (i = 0; i < 12 && chara->charaNo >= 0; i++, chara++, slot++) {
        slot->faceNo = i;
        slot->state = 0;
        slot->unk6 = 0;
        face = (LFaceAnimBuf *)func_0(i);
        ((void (*)(s32))func_0)(slot->faceNo); /* unresolved import, returns nothing */
        face->handle = chara->model;
        B3D_GetModel(face->handle)->unk54 = (s32)func_0;
        for (j = 7; j >= 0; j--) {
            face->joint[j + 6].flags = 0xC0000000;
        }
        face->joint[14].rotTo = D_005CD138[0];
        face->joint[15].rotTo = D_005CD138[1];
        face->joint[16].rotTo = D_005CD138[2];
    }
}
