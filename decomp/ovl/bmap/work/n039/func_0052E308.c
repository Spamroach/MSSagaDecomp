#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* A sound cue of an animation: played when the animation time passes `time` (the list ends with time -1). */
typedef struct FmapAnimSe { f32 time; u16 sound; u8 pad6[2]; } FmapAnimSe;
typedef struct FmapAnimBlend { u16 flags; s16 cur; s16 curSub; s16 next; s16 nextSub; s16 curExt; s16 nextExt; u8 padE[2]; f32 curTime; f32 curSpeed; f32 nextTime; f32 nextSpeed; f32 blendTime; f32 blend; FmapAnimSe *unk28; } FmapAnimBlend;
extern s16 FMAP_AnHandleSerch(s16 anim);
extern s16 func_0052F120(s16 num);
extern void func_0052F780(s16 slot, s16 data);
extern s16 D_0059C058[];
/* code */
/* Advances an animation blend slot by one frame: finishes the blend into the next animation, resolves animation handles, plays sound cues and wraps or clamps the animation times. */
void func_0052E308(FmapAnimBlend *anim)
{
    s16 handle;
    s16 slot;
    s16 i;
    f32 end;
    f32 dur;

    if (anim->next != -1) {
        anim->blend += 1.0f / 30.0f;
        if (anim->blend >= anim->blendTime || (anim->cur == -1 && anim->curSub == -1)) {
            anim->cur = anim->next;
            anim->curSub = anim->nextSub;
            anim->curTime = anim->nextTime;
            anim->curSpeed = anim->nextSpeed;
            anim->curExt = anim->nextExt;
            anim->next = -1;
            anim->nextSub = -1;
            anim->nextExt = -1;
            anim->nextTime = 0.0f;
            anim->nextSpeed = 0.0f;
        } else {
            if (anim->nextSub == -1) {
                handle = FMAP_AnHandleSerch(anim->next);
                if (handle != -1) {
                    anim->nextSub = handle;
                    if (anim->nextSpeed < 0.0f) {
                        anim->nextTime = B3D_GetAnimationDuration(handle & 0x7FFF);
                    }
                } else if (anim->nextExt == -1) {
                    slot = func_0052F120(1);
                    if (slot != -1) {
                        func_0052F780(slot, D_0059C058[anim->next - 5000]);
                        anim->nextExt = slot;
                    }
                }
            }
            end = anim->nextTime + anim->nextSpeed / 30.0f;
            if (anim->unk28 != NULL) {
                for (i = 0; anim->unk28[i].time != -1.0f; i++) {
                    if (anim->nextTime <= anim->unk28[i].time && anim->unk28[i].time <= end) {
                        SNDDRV_StartSound(anim->unk28[i].sound);
                    }
                }
            }
            anim->nextTime = end;
            if (anim->nextSub != -1) {
                dur = B3D_GetAnimationDuration(anim->nextSub & 0x7FFF);
                if (anim->nextSpeed >= 0.0f) {
                    if (anim->nextTime >= dur) {
                        if (anim->nextSub & 0x8000) {
                            do {
                                anim->nextTime -= dur;
                            } while (anim->nextTime >= dur);
                        } else {
                            anim->nextTime = dur;
                        }
                    }
                } else {
                    dur = B3D_GetAnimationDuration(anim->nextSub & 0x7FFF);
                    if (anim->nextTime < 0.0f) {
                        if (anim->nextSub & 0x8000) {
                            do {
                                anim->nextTime += dur;
                            } while (anim->nextTime < 0.0f);
                        } else {
                            anim->nextTime = 0.0f;
                        }
                    }
                }
            }
        }
    }

    if (anim->cur != -1) {
        if (anim->curSub == -1) {
            handle = FMAP_AnHandleSerch(anim->cur);
            if (handle != -1) {
                anim->curSub = handle;
                if (anim->curSpeed < 0.0f) {
                    anim->curTime = B3D_GetAnimationDuration(handle & 0x7FFF);
                }
            } else if (anim->curExt == -1) {
                slot = func_0052F120(1);
                if (slot != -1) {
                    func_0052F780(slot, D_0059C058[anim->cur - 5000]);
                    anim->curExt = slot;
                }
            }
        }
        end = anim->curTime + anim->curSpeed / 30.0f;
        if (anim->next == -1 && anim->unk28 != NULL) {
            for (i = 0; anim->unk28[i].time != -1.0f; i++) {
                if (anim->curTime <= anim->unk28[i].time && anim->unk28[i].time <= end) {
                    SNDDRV_StartSound(anim->unk28[i].sound);
                }
            }
        }
        anim->curTime = end;
        if (anim->curSub != -1) {
            dur = B3D_GetAnimationDuration(anim->curSub & 0x7FFF);
            if (anim->curSpeed >= 0.0) {
                if (anim->curTime >= dur) {
                    if (anim->curSub & 0x8000) {
                        do {
                            anim->curTime -= dur;
                        } while (anim->curTime >= dur);
                    } else {
                        anim->curTime = dur;
                    }
                    if (anim->nextSub == -1) {
                        anim->flags |= 1;
                    }
                }
            } else if (anim->curTime < 0.0f) {
                if (anim->curSub & 0x8000) {
                    do {
                        anim->curTime += dur;
                    } while (anim->curTime < 0.0f);
                } else {
                    anim->curTime = 0.0f;
                }
                if (anim->nextSub == -1) {
                    anim->flags |= 1;
                }
            }
        }
    }
}
