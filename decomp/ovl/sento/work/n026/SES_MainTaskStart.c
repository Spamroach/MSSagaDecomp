#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005950B4;
typedef struct SesMainWork { u8 unk0; u8 unk1; u8 step; u8 unk3; u8 unk4; } SesMainWork;
typedef struct SesSlot { u8 unk0; u8 pad1; u16 unk2; s32 unk4; } SesSlot;
typedef struct SesLink { u16 unk0; u16 unk2; } SesLink;
typedef struct SesFlags { u8 unk0; u8 unk1; } SesFlags;
extern u8 D_005DD8F8;
extern SesSlot D_005DD900[10];
extern SesLink D_005E1000[70];
extern SesFlags D_005E0CF0;
extern s32 D_005E0CF8[11];
extern u8 D_005E1C84;
extern u8 D_005E0CCA;
extern f32 sesPlaySpeed;
extern void func_00534C18(Task *task);
/* code */
/* Starts the battle-scene main task and resets the scene's slots, links and counters. */
void SES_MainTaskStart(void)
{
    Task *task;
    SesMainWork *work;
    SesLink *link;
    s32 i;
    s32 j;

    D_005DD8F8 = 0;
    task = SYS_RgstTask(func_00534C18, 0xE, 0);
    work = (SesMainWork *)task->state;
    D_005950B4 = task;
    work->unk3 = 1;
    work->unk0 = 0;
    work->unk1 = 0;
    work->step = 0;
    work->unk4 = 0;
    for (i = 0; i < 10; i++) {
        D_005DD900[i].unk0 = 0;
        D_005DD900[i].unk2 = 0;
        D_005DD900[i].unk4 = 0;
    }
    link = D_005E1000;
    for (j = 0; j < 70; j++, link++) {
        link->unk2 = 0xFFFF;
    }
    D_005E0CF0.unk1 = 0;
    sesPlaySpeed = 1.0f;
    D_005E1C84 = 0;
    D_005E0CF0.unk0 = 0;
    D_005E0CCA = 0;
    for (i = 10; i >= 0; i--) {
        D_005E0CF8[i] = 0;
    }
    ((s32 (*)(s32, s32))SWEF_BlurMake)(3, 0);
}
