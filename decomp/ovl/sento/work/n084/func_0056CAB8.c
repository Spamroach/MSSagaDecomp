#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_0059E1CC;
typedef struct EvpfPachiChara { s32 charaNo; s32 model; B3dV3d pos[8]; } EvpfPachiChara;
typedef struct EvpfPachiSlot { s32 handle; s16 state; u16 timer; u16 flags; u16 sleepTime; void *anim; u8 pad10[2]; s16 unk12; u8 pad14[8]; } EvpfPachiSlot;
typedef struct EvpfPachiWork { EvpfPachiChara chara[12]; u8 pad4E0[0x68]; EvpfPachiSlot slot[12]; } EvpfPachiWork;
typedef struct EvpfPachiKey { u8 pad0[4]; u16 offset; u8 isPos; u8 index; } EvpfPachiKey;
extern B3dQuat D_005ED000;
extern B3dV3d D_005ED010;
extern void *func_0056CAB8(s32 charaNo, s32 key);
/* code */
/* Decodes key `key` of a character's face animation: a rotation (B3dQuat) or a position (B3dV3d), or NULL. */
void *func_0056CAB8(s32 charaNo, s32 key)
{
    EvpfPachiWork *work;
    EvpfPachiKey *entry;
    u8 *anim;
    s16 *value;
    s32 i;

    work = (EvpfPachiWork *)D_0059E1CC->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            anim = work->slot[i].anim;
            if (anim == NULL) {
                return NULL;
            }
            entry = (EvpfPachiKey *)(anim + (key * 8 + 0x10));
            value = (s16 *)(anim + entry->offset + entry->index * 2);
            if (entry->isPos == 0) {
                D_005ED000.real = value[4] * (1.0f / 16384.0f);
                D_005ED000.imag.x = value[1] * (1.0f / 16384.0f);
                D_005ED000.imag.y = value[2] * (1.0f / 16384.0f);
                D_005ED000.imag.z = value[3] * (1.0f / 16384.0f);
                return &D_005ED000;
            }
            D_005ED010.x = value[1] * (1.0f / 16384.0f);
            D_005ED010.y = value[2] * (1.0f / 16384.0f);
            D_005ED010.z = value[3] * (1.0f / 16384.0f);
            return &D_005ED010;
        }
    }
    return NULL;
}
