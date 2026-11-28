#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; u8 padE[0x10]; s16 unk1E; s32 unk20; s32 unk24; u8 pad28[0x18]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; u8 pad50[6]; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern Task *D_00598918;
extern void FMAP_DisebleKorijyon(void);
/* code */
/* Map menu exit mode: restores what the menu changed (per the flags), then deletes the menu task. */
s32 func_00568810(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case 0:
        if (!(work->unk40 & 0x20)) {
            func_6AA008();
        }
        if (!(work->unk40 & 0x80)) {
            EvtSetHensu(0x12, -1);
        }
        if (work->map == 2) {
            FMAP_DisebleKorijyon();
        }
        work->step++;
        break;
    case 1:
        SYS_DelTask(D_00598918);
        D_00598918 = NULL;
        break;
    }
    return 1;
}
