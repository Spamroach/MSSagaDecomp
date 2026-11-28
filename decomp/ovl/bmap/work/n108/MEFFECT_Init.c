#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSozai { u8 stat; u8 refCount; u8 pad2[2]; s32 handle; } MeffectSozai;
typedef struct MeffectSlot { s32 id; u8 work[0x100]; } MeffectSlot;
extern u8 D_00656228[10];
extern u8 D_00656238[15];
extern u8 D_00656248[20];
extern u8 D_00656260[60];
extern u8 D_006562A0[12];
extern u8 D_006562B0[10];
extern MeffectSozai D_006562C0[0x1B2];
extern MeffectSlot D_00654DD8[20];
extern Task *D_006562BC;
extern void func_00563BD8(Task *task);
/* code */
/* Clears the map effect tables (material slots, running effects) and starts the effect task. */
s32 MEFFECT_Init(void)
{
    s32 i;

    for (i = 9; i >= 0; i--) {
        D_00656228[i] = 0;
    }
    for (i = 14; i >= 0; i--) {
        D_00656238[i] = 0;
    }
    for (i = 19; i >= 0; i--) {
        D_00656248[i] = 0;
    }
    for (i = 59; i >= 0; i--) {
        D_00656260[i] = 0;
    }
    for (i = 11; i >= 0; i--) {
        D_006562A0[i] = 0;
    }
    for (i = 9; i >= 0; i--) {
        D_006562B0[i] = 0;
    }
    for (i = 433; i >= 0; i--) {
        D_006562C0[i].stat = 0;
        D_006562C0[i].refCount = 0;
        D_006562C0[i].handle = -1;
    }
    for (i = 19; i >= 0; i--) {
        D_00654DD8[i].id = -1;
    }
    D_006562BC = SYS_RgstTask(func_00563BD8, 0x1E, 0xA);
    return 1;
}
