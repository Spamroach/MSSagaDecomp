#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 func_00518550(s32 *def, u8 *data, u8 *bits);
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern CeWork D_005A6200;
/* code */
/* Unpacks the bit stream into the structure described by def. */
void CE_ExtData(s32 *def, u8 *bits, u8 *data)
{
    D_005A6200.dataOfs = 0;
    D_005A6200.defIdx = 0;
    D_005A6200.bitPos = 0;
    func_00518550(def, data, bits);
}
