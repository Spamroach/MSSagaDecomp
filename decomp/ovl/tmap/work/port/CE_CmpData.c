#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 func_00578830(s32 *def, u8 *data, u8 *bits);
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern CeWork D_00652830;
/* code */
/* Packs the structure described by def from data into the bit stream; returns the number of bits written. */
s32 CE_CmpData(s32 *def, u8 *data, u8 *bits)
{
    D_00652830.dataOfs = 0;
    D_00652830.defIdx = 0;
    D_00652830.bitPos = 0;
    func_00578830(def, data, bits);
    return D_00652830.bitPos;
}
