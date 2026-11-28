#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfGSysMenuWork { s16 mode; s16 step; s16 menu; u8 pad6[4]; u16 flags; u8 padC[0x24]; s32 param; u8 pad34[4]; } MnmfGSysMenuWork;
extern Task *D_0059891C;
extern void GMENU_WinClose(void);
/* code */
/* Resumes the system menu (clears the wait flag), or closes its window and deletes the task. */
void MNMF_GSysMenuMainSend(s32 resume)
{
    MnmfGSysMenuWork *work;

    if (D_0059891C != NULL) {
        work = (MnmfGSysMenuWork *)D_0059891C->state;
        if (resume) {
            work->flags &= 0x7FFF;
        } else {
            GMENU_WinClose();
            SYS_DelTask(D_0059891C);
            D_0059891C = NULL;
        }
    }
}
