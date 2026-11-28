#include "common.h"
#include "game_decls.h"
/* decls */
extern s8 D_002874B8[];
extern u8 D_00287530[][31];
/* code */
/* Copies the geometry parts enabled for a unit's part slot from temp model 25 into model unit+1, then frees model 25. */
void func_0012DC68(u8 unit, u8 slot)
{
    u8 *partSet;
    u8 i;

    partSet = &D_002874D8[(u16)(D_004EF790[unit].unk2[1][slot] - 0x10C)];
    for (i = 0; i < 31; i++) {
        if (D_00287530[*partSet][i] == 1) {
            B3D_AddGeometry(unit + 1, D_002874B8[i], 25, D_002874B8[i]);
        }
    }
    B3D_DelModel(25);
}
