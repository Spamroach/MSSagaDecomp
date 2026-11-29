#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_0();
extern B3dQuat D_005CD138[3];
/* code */
/* Adds the characters that appeared since the face task started: gives each new one with a face model a free face slot. */
void EVPF_PachiReset(void)
{
    EvpfPachiWork *work;
    EvpfPachiChara *chara;
    EvpfPachiFace *slot;
    LFaceAnimBuf *face;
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
        slot = &work->face[i];
        slot->faceNo = -1;
        /* find a face handle no other slot uses */
        for (j = 0; j < 12; j++) {
            found = 0;
            for (k = 0; k < 12 && work->chara[k].charaNo >= 0; k++) {
                if (work->face[k].faceNo == j) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                slot->faceNo = j;
                break;
            }
        }
        if (slot->faceNo < 0) {
            slot->faceNo = 0;
            return;
        }
        slot->state = 0;
        slot->unk6 = 0;
        face = (LFaceAnimBuf *)func_0(slot->faceNo);
        ((void (*)(s32))func_0)(slot->faceNo); /* unresolved import, returns nothing */
        face->handle = work->chara[i].model;
        B3D_GetModel(face->handle)->unk54 = (s32)func_0;
        for (k = 7; k >= 0; k--) {
            face->joint[k + 6].flags = 0xC0000000;
        }
        face->joint[14].rotTo = D_005CD138[0];
        face->joint[15].rotTo = D_005CD138[1];
        face->joint[16].rotTo = D_005CD138[2];
    }
}
