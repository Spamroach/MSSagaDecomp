#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvpfPachiSlot { s32 handle; s16 state; u16 timer; u16 flags; s16 sleepTime; u8 *anim; s16 frame; s16 unk12; f32 duration; f32 time; } EvpfPachiSlot;
typedef struct EvpfPachiKey { u8 pad0[4]; u16 offset; u8 isPos; u8 index; } EvpfPachiKey;
extern s32 func_0057CDF0(LFaceAnimBuf *face, LFaceAnimJoint *joint, s32 node, s32 scaleFrom, s32 scaleTo);
/* code */
void func_0057CAF0(EvpfPachiChara *chara, EvpfPachiSlot *slot)
{
    LFaceAnimBuf *face = LFaceAnimGetBuf(slot->handle);
    B3dModel *model = B3D_GetModel(face->handle);
    EvpfPachiKey *key;
    s32 i;
    s32 j;

    if (model->unk54 == 0) model->unk54 = (s32)LFaceAnimCallbackFunc;
    if (slot->frame == 0) {
        slot->time = 0.0f;
        slot->duration = 16.0f / 60.0f;
    }
    key = (EvpfPachiKey *)(slot->anim + 16);
    for (i = 0, j = 0; i < 20; j++, i++, key++) {
        if (!(slot->flags & 0x1000) || i < 16 || i >= 20) {
            s16 *value = (s16 *)(slot->anim + key->offset + 2 * key->index);
            LFaceAnimJoint *joint = &face->joint[i];
            f32 start = 0.0f;
            f32 end = slot->duration;
            if (!key->isPos) {
                s32 real;
                if (!slot->frame) {
                    joint->rotFrom = joint->rotTo;
                    real = value[4];
                    /* Preserve the retail load delay before the integer-to-float transfer. */
                    __asm__ volatile ("nop" : "+r"(real));
                } else {
                    real = value[4];
                }
                joint->rotTo.real = real * (1.0f / 16384.0f);
                joint->rotTo.imag.x = value[1] * (1.0f / 16384.0f);
                joint->rotTo.imag.y = value[2] * (1.0f / 16384.0f);
                joint->rotTo.imag.z = value[3] * (1.0f / 16384.0f);
            } else {
                if (!slot->frame) {
                    joint->posFrom.x = joint->posTo.x;
                    joint->posFrom.y = joint->posTo.y;
                    joint->posFrom.z = joint->posTo.z;
                }
                joint->posTo.x = value[1] * (1.0f / 16384.0f);
                joint->posTo.y = value[2] * (1.0f / 16384.0f);
                joint->posTo.z = value[3] * (1.0f / 16384.0f);
                if (i >= 6 && i < 14) func_0057CDF0(face, joint, i + 6, 0, 1);
            }
            joint->duration = end - start;
            joint->time = slot->time - start;
            if (j == 0 && joint->time == joint->duration) {
                slot->flags &= ~0x2000;
                EVPF_PachiCharaSleep(chara->charaNo, slot->sleepTime, 0);
            }
        }
    }
    slot->time += (s32)B3D_GetVSyncInterval() / 60.0f;
    if (slot->time > slot->duration) slot->time = slot->duration;
    if (!slot->frame) slot->frame++;
}
