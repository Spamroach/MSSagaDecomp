#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_0058EBE8[];
extern u8 D_0058EBF0[];
extern u8 D_0058EBF8[];
extern s32 D_0058EBD8[];
extern void FMAP_LDMS_RemoveModel(u8 no);
/* code */
/* Loads model modelId into field model slot no (removing a finished one first) and caches its parameters. */
s32 FMAP_LDMS_SetModel(u8 no, u16 modelId, u8 mode, u8 flags)
{
    s32 stat;
    s32 result;

    stat = LDMS_GetMSStat(no);
    switch (stat) {
    case 3:
        FMAP_LDMS_RemoveModel(no);
    case 0:
    case 1:
    case 2:
        break;
    }
    result = LDMS_SetModel(no, modelId, mode, flags);
    D_0058EBD8[no] = result;
    D_0058EBE8[no] = modelId;
    D_0058EBF0[no] = flags;
    D_0058EBF8[no] = 0xFF;
    return result;
}
