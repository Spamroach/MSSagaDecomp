#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct EvpfPachiChara { s32 charaNo; s32 model; B3dV3d pos[8]; } EvpfPachiChara;
typedef struct EvpfPachiFace { s32 faceNo; s16 state; u16 unk6; u16 flags; s16 wait; s32 face; s16 unk10; u16 anime; u8 pad14[8]; } EvpfPachiFace;
extern B3dV3d D_005CD078[2][8];
extern void func_0056D218(EvpfPachiChara *chara, EvpfPachiFace *slot);
extern void func_0056CC08(Task *task);
/* code */
/* Face animation task: drives each character's blinking (eye node blend) and drops characters whose model is gone. */
void func_0056CC08(Task *task)
{
    EvpfPachiWork *work;
    EvpfPachiChara *chara;
    EvpfPachiFace *slot;
    LFaceAnimBuf *face;
    LFaceAnimJoint *node;
    LFaceAnimJoint *joint;
    B3dModel *model;
    s32 closeFrom;
    s32 closeTo;
    u16 flags;
    s32 i;
    s32 j;

    work = (EvpfPachiWork *)task->state;
    slot = work->face;
    chara = work->chara;
    for (i = 0; i < 12; i++, slot++, chara++) {
        closeFrom = 0;
        closeTo = 0;
        face = (LFaceAnimBuf *)func_0(slot->faceNo);
        if (chara->charaNo < 0) {
            break;
        }
        model = B3D_GetModel(face->handle);
        if (model->clump != NULL && B3D_ModelGetFrame(face->handle, 12) != NULL) {
            if (model->unk54 == 0) {
                model->unk54 = (s32)func_0;
            }
        } else {
            chara->charaNo = -2;
            slot->state = 0;
            slot->flags = 0;
            continue;
        }
        flags = slot->flags;
        if (flags & 0x4000) {
            if (flags & 0x2000) {
                func_0056D218(chara, slot);
            }
            continue;
        }
        if (flags & 0x8000) {
            if (slot->state == 0 || slot->state == 4) {
                slot->flags = (flags & 0x7FFF) | 0x4000;
                slot->state = 0;
                continue;
            }
        }
        if (slot->state == 0 || slot->state == 4) {
            if ((s16)slot->anime == -1) {
                continue;
            }
        }
        switch (slot->state) {
        case 0:
            slot->unk6 = (RND_Godo0() >> 1) % 150 + 1;
            slot->state = 4;
            /* fallthrough */
        case 4:
            if (--slot->unk6 != 0xFFFF) {
                break;
            }
            for (j = 0; j < 8; j++) {
                face->joint[j + 6].time = 0;
            }
            slot->state = 1;
            /* fallthrough */
        case 1:
            closeFrom = 0;
            closeTo = 1;
            node = &face->joint[6];
            if (!(node->time < node->duration)) {
                slot->state = 2;
            }
            break;
        case 2:
            for (j = 0; j < 8; j++) {
                face->joint[j + 6].time = 0;
            }
            slot->state = 3;
            /* fallthrough */
        case 3:
            closeFrom = 1;
            closeTo = 0;
            node = &face->joint[6];
            if (!(node->time < node->duration)) {
                slot->state = 0;
            }
            break;
        case 5:
            for (j = 0; j < 8; j++) {
                joint = &face->joint[j + 6];
                chara->pos[j] = joint->posTo;
                joint->time = 0;
            }
            slot->state = 0;
            break;
        }
        for (j = 0; j < 8; j++) {
            node = &face->joint[j + 6];
            if (closeFrom == 0) {
                node->posFrom = chara->pos[j];
            } else {
                node->posFrom = D_005CD078[1][j];
            }
            if (closeTo == 0) {
                node->posTo = chara->pos[j];
            } else {
                node->posTo = D_005CD078[1][j];
            }
            if (func_0056D518(face, node, j + 12, closeFrom, closeTo) == 0) {
                chara->charaNo = -2;
                slot->state = 0;
                slot->flags = 0;
                break;
            }
            node->duration = 0.1f;
            node->time += 1.0f / 30.0f;
            if (node->time > 0.1f) {
                node->time = 0.1f;
            }
        }
    }
    for (i = 0; i < 12 && work->chara[i].charaNo != -1; i++) {
        if (work->chara[i].charaNo == -2) {
            for (j = i; j < 12; j++) {
                *(work->chara + j) = *(work->chara + j + 1);
                *(work->face + j) = *(work->face + j + 1);
            }
            i--;
        }
    }
}
