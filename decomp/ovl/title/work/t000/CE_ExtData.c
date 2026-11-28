#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct CeWork {
    s32 dataOfs;
    s32 defIdx;
    s32 bitPos;
} CeWork;
extern CeWork D_00543500;
extern s32 func_005170A8(s32 *def, u8 *data, u8 *bits);
/* code */
/* Unpacks the bit stream into the structure described by def. */
s32 CE_ExtData(s32 *def, u8 *bits, u8 *data)
{
    D_00543500.dataOfs = 0;
    D_00543500.defIdx = 0;
    D_00543500.bitPos = 0;
    return func_005170A8(def, data, bits);
}
