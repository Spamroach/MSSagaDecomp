#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct EvpfPachiFace { s32 faceNo; s16 state; s16 unk6; u16 flags; s16 wait; s32 face; s16 unk10; u16 anime; f32 duration; f32 time; } EvpfPachiFace;
typedef struct EvpfFaceAnimeTrack { u8 pad0[4]; u16 offset; u8 isPos; u8 index; } EvpfFaceAnimeTrack;
typedef struct EvpfFaceAnimeData { u8 pad0[0x10]; EvpfFaceAnimeTrack track[20]; } EvpfFaceAnimeData;
extern s32 func_0();
extern void func_0056D218(EvpfPachiChara *chara, EvpfPachiFace *slot);
/* code */
/* Plays a character's face animation: sets every face joint's target pose from the animation data and advances the blend time. */
void func_0056D218(EvpfPachiChara *chara, EvpfPachiFace *slot)
{
    LFaceAnimBuf *face;
    LFaceAnimJoint *joint;
    B3dModel *model;
    EvpfFaceAnimeTrack *track;
    s16 *key;
    f32 duration;
    f32 delay;
    s32 i;
    s32 count;

    face = (LFaceAnimBuf *)func_0(slot->faceNo);
    model = B3D_GetModel(face->handle);
    if (model->unk54 == 0) {
        model->unk54 = (s32)func_0;
    }
    if (slot->unk10 == 0) {
        slot->time = 0.0f;
        slot->duration = 4.0f / 15.0f;
    }
    track = ((EvpfFaceAnimeData *)slot->face)->track;
    for (i = 0, count = 0; i < 20; i++, count++, track++) {
        if ((slot->flags & 0x1000) && i >= 16 && i < 20) {
            continue;
        }
        key = (s16 *)(slot->face + track->offset + track->index * 2);
        joint = &face->joint[i];
        delay = 0.0f;
        duration = slot->duration;
        if (track->isPos == 0) {
            if (slot->unk10 == 0) {
                joint->rotFrom = joint->rotTo;
            }
            do { /* single-pass block (a quaternion-set macro in the original source) */
                joint->rotTo.real = key[4] * (1.0f / 16384.0f);
                joint->rotTo.imag.x = key[1] * (1.0f / 16384.0f);
                joint->rotTo.imag.y = key[2] * (1.0f / 16384.0f);
                joint->rotTo.imag.z = key[3] * (1.0f / 16384.0f);
            } while (0);
        } else {
            if (slot->unk10 == 0) {
                joint->posFrom.x = joint->posTo.x;
                joint->posFrom.y = joint->posTo.y;
                joint->posFrom.z = joint->posTo.z;
            }
            joint->posTo.x = key[1] * (1.0f / 16384.0f);
            joint->posTo.y = key[2] * (1.0f / 16384.0f);
            joint->posTo.z = key[3] * (1.0f / 16384.0f);
            if ((u32)(i - 6) < 8) {
                func_0056D518(face, joint, i + 6, 0, 1);
            }
        }
        joint->duration = duration - delay;
        joint->time = slot->time - delay;
        if (count == 0 && joint->time == joint->duration) {
            slot->flags &= ~0x2000;
            EVPF_PachiCharaSleep(chara->charaNo, slot->wait, 0);
        }
    }
    slot->time += (s32)B3D_GetVSyncInterval() / 60.0f;
    if (slot->time > slot->duration) {
        slot->time = slot->duration;
    }
    if (slot->unk10 == 0) {
        slot->unk10++;
    }
}
