#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapAnimSe { f32 time; u16 sound; u8 pad6[2]; } FmapAnimSe;
typedef struct FmapAnimBlend { u16 flags; s16 cur; s16 curSub; s16 next; s16 nextSub; s16 curExt; s16 nextExt; u8 padE[2]; f32 curTime; f32 curSpeed; f32 nextTime; f32 nextSpeed; f32 blendTime; f32 blend; FmapAnimSe *unk28; } FmapAnimBlend;
extern f32 D_00586780[];
/* code */
/* Requests animation `id` on an animation blend slot: mode 1 forces a restart, a blend time of 999 means "use the table default", short blends switch at once; returns the current animation. */
s32 func_0052E820(FmapAnimBlend *anim, s32 id, s32 mode, f32 speed, f32 blendTime)
{
    id = (s16)id;

    if (mode != 1) {
        if (anim->next != -1) {
            if (anim->next == id) {
                if (speed >= 0.0) {
                    anim->nextSpeed = speed;
                }
                anim->flags &= ~1;
                return anim->next;
            }
        } else if (anim->cur != anim->next && anim->cur == id) {
            if (speed >= 0.0) {
                anim->curSpeed = speed;
            }
            anim->flags &= ~1;
            return anim->cur;
        }
    }
    if (blendTime == 999.0) {
        if ((u16)(id - 5020) < 5590) {
            blendTime = D_00586780[(id - 5020) % 86];
        } else {
            blendTime = 0.1f;
        }
    }
    if (blendTime < 1.0f / 60.0f) {
        anim->cur = anim->next;
        anim->curSub = anim->nextSub;
        anim->curSpeed = anim->nextSpeed;
        anim->curTime = anim->nextTime;
        anim->curExt = anim->nextExt;
        anim->next = id;
        anim->nextSpeed = speed;
        anim->nextExt = anim->nextSub = -1;
        anim->nextTime = 0.0f;
        anim->blend = 0.0f;
        anim->blendTime = 0.0f;
        anim->unk28 = NULL;
    } else {
        if (anim->next != -1) {
            anim->cur = anim->next;
            anim->curSub = anim->nextSub;
            anim->curSpeed = anim->nextSpeed;
            anim->curTime = anim->nextTime;
            anim->curExt = anim->nextExt;
        }
        anim->next = id;
        anim->nextSpeed = speed;
        anim->nextExt = anim->nextSub = -1;
        anim->blendTime = blendTime;
        anim->nextTime = 0.0f;
        anim->blend = 0.0f;
        anim->unk28 = NULL;
    }
    if (anim->cur == -1) {
        anim->cur = anim->next;
        anim->curSub = anim->nextSub;
        anim->curSpeed = anim->nextSpeed;
        anim->curTime = anim->nextTime;
        anim->curExt = anim->nextExt;
        anim->nextSpeed = 1.0f;
        anim->next = -1;
        anim->nextExt = anim->nextSub = -1;
        anim->nextTime = 0.0f;
    }
    anim->flags &= ~1;
    return anim->cur;
}
