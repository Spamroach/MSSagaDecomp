#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct KoeiwChara { u8 state; u8 unk1; u8 chara; s8 unk3; char name[0xE]; s16 prim; s16 unk14; s16 nowCharge; s16 maxCharge; u8 pad1A[2]; f32 x; f32 y; } KoeiwChara;
typedef struct KoeiwWork { u8 state; u8 pad1; s16 count; s16 slide; u8 pad6[2]; KoeiwChara chara[3]; s32 suspend; s32 camera; } KoeiwWork;
extern void func_0057C920(void);
extern void func_0057CE28(KoeiwWork *work);
extern void func_0057D360(void);
/* code */
/* Escort (koei) party panel task: builds the prims on the first frame, runs the suspend slide, draws, and ends once every member slot has closed. */
void func_0057CD10(Task *task)
{
    KoeiwWork *work = (KoeiwWork *)D_00601B60->state;
    s32 i;

    if (work->state == 0) {
        func_0057C920();
        work->state = 1;
    }
    if (work->suspend == 1) {
        if (work->slide > 0) {
            work->slide--;
        }
    } else if (work->slide < 4) {
        work->slide++;
    }
    if (work->count != 0) {
        for (i = work->count - 1; i >= 0 && work->chara[i].state == 3; i--) {
        }
        if (i == -1) {
            func_0057D360();
            SYS_DelTask(task);
            return;
        }
    } else if (work->state == 2) {
        func_0057D360();
        SYS_DelTask(task);
        return;
    }
    func_0057CE28(work);
}
