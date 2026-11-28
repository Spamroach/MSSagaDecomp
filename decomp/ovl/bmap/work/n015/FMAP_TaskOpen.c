#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapCustomMs { u8 unk0; u8 pad1[0x83]; } FmapCustomMs;
typedef struct FmapEncount { u8 pad0[2]; u16 unk2[5]; s8 unkC; u8 padD; s16 unkE; s16 unk10[5]; u8 unk1A; s8 unk1B; } FmapEncount;
extern Task *FMAP_glb_task_info;
extern s32 FMAP_TaskStatusChk(void);
extern u8 FMAP_glb_customMsReload[6];
extern FmapCustomMs FMAP_glb_customMsModel[6];
extern s8 FMAP_glb_customMsEye[6];
extern FmapEncount FMAP_glb_encount;
extern u8 FMAP_get_faceHandl[24];
extern void func_00531600(Task *task);
extern void func_00533B48(s32 arg0, s32 arg1);
extern void func_00538CA0(void);
/* code */
/* Starts the field map task (once) and initialises its work and globals; returns the task status. */
s32 FMAP_TaskOpen(void)
{
    Task *task;
    FmapTaskWork *work;
    s16 i;

    if (FMAP_glb_task_info == NULL) {
        for (i = 0; i < 6; i++) {
            FMAP_glb_customMsReload[i] = 0;
            FMAP_glb_customMsModel[i].unk0 = 0;
            FMAP_glb_customMsEye[i] = -1;
        }
        task = SYS_RgstTask(func_00531600, sizeof(FmapTaskWork), 0x18);
        if (task == NULL) {
            return 0;
        }
        work = (FmapTaskWork *)task->state;
        work->state = 1;
        work->flags = 0;
        work->unk6 = 1;
        work->unk8 = 0;
        work->unkC = 0;
        work->unk10 = 0;
        work->unk68 = 0;
        work->unk18 = 0;
        work->unk1C = -1;
        work->unk6C = 0;
        work->unk70 = 10.0f;
        work->unk74 = 0;
        work->unk78 = 0;
        work->unk7C = 0;
        work->unk80 = 0;
        work->unk84 = 0;
        work->unk88 = 0;
        work->unkF5 = 0;
        work->unkF6 = -1;
        work->unk104 = -1;
        for (i = 0; i < 4; i++) {
            work->unk40[i] = -1;
        }
        for (i = 0; i < 3; i++) {
            work->unk5C[i] = -1;
        }
        for (i = 0; i < 1; i++) {
            work->camera[i] = -1;
        }
        for (i = 0; i < 1; i++) {
            work->unk58[i] = -1;
        }
        FMAP_glb_encount.unkC = -1;
        FMAP_glb_encount.unk1B = -1;
        FMAP_glb_encount.unkE = -1;
        FMAP_glb_encount.unk1A = 1;
        for (i = 0; i < 5; i++) {
            FMAP_glb_encount.unk2[i] = 0xFFFF;
            FMAP_glb_encount.unk10[i] = -1;
        }
        FMAP_glb_task_info = task;
        func_00533B48(0x80000, 0x80);
        for (i = 0; i < 10; i++) {
            work->unkA2[i] = 0;
            work->unkB6[i] = 0;
        }
        for (i = 0; i < 10; i++) {
            work->unkCA[i] = -2;
            work->unkDE[i] = -1;
        }
        for (i = 0; i < 24; i++) {
            FMAP_get_faceHandl[i] = 0;
        }
        func_00538CA0();
    }
    return FMAP_TaskStatusChk();
}
