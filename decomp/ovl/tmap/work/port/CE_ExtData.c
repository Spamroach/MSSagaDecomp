#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern CeWork D_00652830;
extern s32 func_00578CE8(s32 *def, u8 *data, u8 *bits);
/* code */
/* Unpacks the bit stream into the structure described by def. */
void CE_ExtData(s32 *def, u8 *bits, u8 *data)
{
    D_00652830.dataOfs = 0;
    D_00652830.defIdx = 0;
    D_00652830.bitPos = 0;
    func_00578CE8(def, data, bits);
}
