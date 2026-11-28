#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 D_0058DBB0[];
/* code */
/* Splits a map number into its field map number, area number and map kind using the area start table. */
void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind)
{
    s16 i;
    s16 no;
    s16 area;
    s16 type;

    for (i = 1; mapNo >= D_0058DBB0[i]; i++) {
    }
    no = i;
    area = mapNo - D_0058DBB0[no - 1] + 1;
    if (no < 3) {
        area = 1;
        type = 0;
    } else if (no < 17) {
        no -= 2;
        type = 1;
    } else {
        no -= 16;
        type = 2;
    }
    if (fmapNo != NULL) {
        *fmapNo = no;
    }
    if (areaNo != NULL) {
        *areaNo = area;
    }
    if (kind != NULL) {
        *kind = type;
    }
}
