#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SobiPieceDispWork { u8 state; u8 pad1; u16 item; s32 readId; s32 tex; s32 texNo; s32 prim; s32 x; s32 y; } SobiPieceDispWork;
extern Task *D_006C53E4;
/* code */
/* Ends the equipment piece display: frees its picture, cancels a pending read and deletes the task. */
void SOBIPIECE_DispEnd(void)
{
    SobiPieceDispWork *work;

    if (D_006C53E4 != NULL) {
        work = (SobiPieceDispWork *)D_006C53E4->state;
        if (work->tex != -1) {
            B3D_DelTexture(work->tex);
            work->tex = -1;
        }
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
            work->readId = -1;
        }
        B3D_UnLink2DDrawPrim(work->prim);
        SYS_DelTask(D_006C53E4);
        D_006C53E4 = NULL;
    }
}
