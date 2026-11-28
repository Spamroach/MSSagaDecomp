#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; u8 padE[0x10]; s16 unk1E; s32 unk20; s32 unk24; u8 pad28[0x18]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; u8 pad50[6]; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern s32 (*D_00598FD8[])(MnmfMapMenuWork *work);
/* code */
/* Map menu task: runs the handler of the current mode until one ends the frame, then plays a delayed sound. */
void func_00568698(Task *task)
{
    MnmfMapMenuWork *work;

    do {
        work = (MnmfMapMenuWork *)task->state;
    } while (D_00598FD8[work->mode](work) != 1);

    if (work->unk56 != 0) {
        if (--work->unk56 == 0) {
            SNDDRV_StartSound(work->unk58);
        }
    }
}
