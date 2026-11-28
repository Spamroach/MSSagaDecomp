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
extern s32 func_00516BF0(s32 *def, u8 *data, u8 *bits);
/* code */
/* Packs the structure described by def from data into the bit stream; returns the number of bits written. */
s32 CE_CmpData(s32 *def, u8 *data, u8 *bits)
{
    D_00543500.dataOfs = 0;
    D_00543500.defIdx = 0;
    D_00543500.bitPos = 0;
    func_00516BF0(def, data, bits);
    return D_00543500.bitPos;
}
