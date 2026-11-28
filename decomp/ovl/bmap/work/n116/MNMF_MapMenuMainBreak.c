#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; u8 padE[0x10]; s16 unk1E; s32 unk20; s32 unk24; u8 pad28[0x18]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; u8 pad50[6]; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern Task *D_00598918;
extern void func_6BDC48(void);
extern void func_6BE168(void);
extern void func_6AA030(void);
/* code */
/* Aborts the map menu task: resets its sub windows when the menu is active, then deletes the task. */
void MNMF_MapMenuMainBreak(void)
{
    if (D_00598918 != NULL) {
        if (((MnmfMapMenuWork *)D_00598918->state)->active != 0) {
            func_6AB3D8();
            func_6AD150();
            func_6AEBC0();
            func_6BDC48();
            func_6BE168();
            TMENU_StatusWinReset();
            func_6AA030();
        }
        SYS_DelTask(D_00598918);
        D_00598918 = NULL;
    }
}
