#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefLFilterDef { B3dRGBA colors[4]; u8 blend; u8 pad11[3]; } EsefLFilterDef;
extern EsefLFilterDef D_0059B470[];
extern void func_0057FF00(EsefLFilterDef *def);
/* code */
/* Sets event-battle light filter number id (0..3) from the table; returns 0 for an invalid number. */
s32 ESEF_LFilterMakeForEventBtl(u32 id)
{
    if (id >= 4) {
        return 0;
    }
    func_0057FF00(&D_0059B470[id]);
    return 1;
}
