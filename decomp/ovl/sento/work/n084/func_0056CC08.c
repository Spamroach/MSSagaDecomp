#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct EvpfPachiChara { s32 charaNo; s32 model; B3dV3d pos[8]; } EvpfPachiChara;
typedef struct EvpfPachiSlot { s32 handle; s16 state; u16 timer; u16 flags; u16 sleepTime; void *anim; u8 pad10[2]; s16 unk12; u8 pad14[8]; } EvpfPachiSlot;
typedef struct EvpfPachiWork { EvpfPachiChara chara[12]; u8 pad4E0[0x68]; EvpfPachiSlot slot[12]; } EvpfPachiWork;
typedef struct EvpfPachiNode { u8 pad0[0x10]; B3dQuat rot; B3dV3d from; B3dV3d to; f32 duration; f32 time; s32 flags; } EvpfPachiNode;
typedef struct EvpfPachiFaceModel { s32 model; u8 pad4[0x19C]; EvpfPachiNode node[14]; } EvpfPachiFaceModel;
extern B3dV3d D_005CD078[2][8];
extern void func_0056D218(EvpfPachiChara *chara, EvpfPachiSlot *slot);
extern s32 func_0056D518(EvpfPachiFaceModel *face, EvpfPachiNode *node, s32 nodeNo, s32 closeFrom, s32 closeTo);
extern void func_0056CC08(Task *task);
/* code */
/* Face animation task: drives each character's blinking (eye node blend) and drops characters whose model is gone. */
void func_0056CC08(Task *task)
{
    EvpfPachiWork *work;
    EvpfPachiChara *chara;
    EvpfPachiSlot *slot;
    EvpfPachiFaceModel *face;
    EvpfPachiNode *node;
    B3dV3d *pos;
    B3dModel *model;
    s32 closeFrom;
    s32 closeTo;
    u16 flags;
    s32 i;
    s32 j;

    work = (EvpfPachiWork *)task->state;
    slot = work->slot;
    chara = work->chara;
    for (i = 0; i < 12; i++, slot++, chara++) {
        closeFrom = 0;
        closeTo = 0;
        face = (EvpfPachiFaceModel *)func_0(slot->handle);
        if (chara->charaNo < 0) {
            break;
        }
        model = B3D_GetModel(face->model);
        if (model->clump != NULL && B3D_ModelGetFrame(face->model, 12) != NULL) {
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
            if (slot->unk12 == -1) {
                continue;
            }
        }
        switch (slot->state) {
        case 0:
            slot->timer = (RND_Godo0() >> 1) % 150 + 1;
            slot->state = 4;
            /* fallthrough */
        case 4:
            if (--slot->timer != 0xFFFF) {
                break;
            }
            for (j = 7; j >= 0; j--) {
                face->node[j].time = 0;
            }
            slot->state = 1;
            /* fallthrough */
        case 1:
            closeFrom = 0;
            closeTo = 1;
            node = face->node;
            if (!(node->time < node->duration)) {
                slot->state = 2;
            }
            break;
        case 2:
            for (j = 7; j >= 0; j--) {
                face->node[j].time = 0;
            }
            slot->state = 3;
            /* fallthrough */
        case 3:
            closeFrom = 1;
            closeTo = 0;
            node = face->node;
            if (!(node->time < node->duration)) {
                slot->state = 0;
            }
            break;
        case 5:
            pos = chara->pos;
            node = face->node;
            for (j = 0; j < 8; j++) {
                *pos = node->to;
                node->time = 0;
                pos++;
                node++;
            }
            slot->state = 0;
            break;
        }
        for (j = 0; j < 8; j++) {
            node = &face->node[j];
            if (closeFrom == 0) {
                node->from = chara->pos[j];
            } else {
                node->from = D_005CD078[1][j];
            }
            if (closeTo == 0) {
                node->to = chara->pos[j];
            } else {
                node->to = D_005CD078[1][j];
            }
            if (func_0056D518(face, node, j + 12, closeFrom, closeTo) == 0) {
                chara->charaNo = -2;
                slot->flags = 0;
                slot->state = 0;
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
                work->chara[j] = work->chara[j + 1];
                work->slot[j] = work->slot[j + 1];
            }
            i--;
        }
    }
}
