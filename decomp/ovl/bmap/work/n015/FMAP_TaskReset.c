#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
extern Task *FMAP_glb_task_info;
extern void func_0052FCA0(s32 arg0);
extern void func_00534BE0(void);
extern void func_00532F68(void);
extern void func_00533CF0(s16 arg0);
extern void func_00533BE8(void);
/* code */
/* Releases the field map resources and deletes its task at once. */
void FMAP_TaskReset(void)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        func_0052FCA0(0);
        func_00534BE0();
        func_00532F68();
        func_00533CF0(work->unk6);
        func_00533BE8();
        work->state = 0xFF;
        SYS_DelTask(FMAP_glb_task_info);
        FMAP_glb_task_info = NULL;
    }
}
