#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MakeMsWork { u16 stat; u16 unitNo; u8 readId; s8 cloned; u8 unk6; u8 unk7; u16 unk8[3][16]; u8 unk68[16]; s8 unk78[16]; u16 unk88[3][16]; u8 unkE8[16]; s16 unkF8[16]; s8 unk118[16]; } MakeMsWork;
extern Task *D_0059AB9C;
extern s32 MakeMS_SetCharaUnitNo(s32 unitNo);
extern s32 MakeMS_SetStockUnitNo(s32 stockNo);
/* code */
/* Rebuilds the MS model from the unit (chara or stock, bit 15) that is currently set. */
s32 MakeMS_Reflesh(void)
{
    MakeMsWork *work = (MakeMsWork *)D_0059AB9C->state;

    if (work->unitNo == 0xFFFF) {
        PS2_SysError3("MKMS: NOT SET MSNO", 0, 0, 0, 0);
    }
    if (work->unitNo & 0x8000) {
        MakeMS_SetStockUnitNo(work->unitNo & ~0x8000);
    } else {
        MakeMS_SetCharaUnitNo(work->unitNo);
    }
    return 1;
}
