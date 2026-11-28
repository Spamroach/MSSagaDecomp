#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 D_0058DBB0[];
/* code */
/* Inverse of FMAP_getMapAreaNo: builds the map number of an area of a field map of the given kind. */
s16 FMAP_getFmapNo(s16 fmapNo, s16 areaNo, s16 kind)
{
    s16 index = fmapNo - 1;
    s16 start;

    switch (kind) {
    case 0:
        start = D_0058DBB0[index];
        areaNo = 1;
        break;
    case 1:
        start = D_0058DBB0[index + 2];
        break;
    case 2:
        start = D_0058DBB0[index + 16];
        break;
    }
    return start + areaNo - 1;
}
