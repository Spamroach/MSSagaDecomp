#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; u8 padE[0x10]; s16 unk1E; s32 unk20; s32 unk24; u8 pad28[0x18]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; u8 pad50[6]; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern Task *D_00598918;
extern void func_00568698(Task *task);
extern void MNMF_MapMenuMainBoot(s32 map, s32 menu, s32 arg8, s32 arg6);
/* code */
/* Starts the map menu task (once) with the map number, the menu to open and its two parameters. */
void MNMF_MapMenuMainBoot(s32 map, s32 menu, s32 arg8, s32 arg6)
{
    Task *task;
    MnmfMapMenuWork *work;

    if (D_00598918 == NULL) {
        task = SYS_RgstTask(func_00568698, sizeof(MnmfMapMenuWork), 100);
        memset(task->state, 0, sizeof(MnmfMapMenuWork));
        work = (MnmfMapMenuWork *)task->state;
        D_00598918 = task;
        work->map = map;
        work->menu = menu;
        work->unk8 = arg8;
        work->unk48 = arg6;
    }
}
