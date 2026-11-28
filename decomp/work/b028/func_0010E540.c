#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dSystemConfig {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} B3dSystemConfig;
extern void SYS_InitTask(void);
extern void FIFO_Init(s32 addr, s32 size);
extern void MOVIE_InitSystem(void);
extern s32 B3D_InitSystem(void *work, B3dSystemConfig *config, s32 arg2, s32 arg3);
extern void FSF_Init(void);
extern void DISC_SetChannel(s32 channel);
extern void GAME_Main(Task *task);
/* code */
/* Boot-time init: task system, FIFO, movie, 3D, fonts, disc, then registers the main game task. */
void func_0010E540(void)
{
    B3dSystemConfig config;

    SYS_InitTask();
    FIFO_Init(0x780000, 0x9DD000);
    MOVIE_InitSystem();
    config.unk0 = 0xD;
    config.unk4 = 0x119;
    config.unk8 = 0x67;
    config.unkC = 0;
    config.unk10 = 0xB5;
    config.unk14 = 0x15A;
    config.unk18 = 0x12;
    config.unk1C = 0x19;
    config.unk20 = 0x729;
    config.unk24 = 0x32;
    config.unk2C = 0x100;
    config.unk28 = 6;
    B3D_InitSystem((void *)0x728000, &config, 0x4C, 0x100000);
    FSF_Init();
    DISC_SetChannel(0);
    *SYS_RgstTask(GAME_Main, 0x40, 0xFF)->state = 0;
}
