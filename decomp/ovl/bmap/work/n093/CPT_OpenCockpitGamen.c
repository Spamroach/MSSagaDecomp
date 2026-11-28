#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void CPT_OpenCockpitGamen1(s32 id0, s32 id1, s32 layout);
extern void CPT_OpenCockpitGamen2(s32 id0, s32 id1, s32 id2, s32 layout);
/* code */
/* Opens the cockpit screen: layouts 0..2 show one or two units, the others three. */
void CPT_OpenCockpitGamen(s32 id0, s32 id1, s32 id2, s32 layout)
{
    if (layout < 3) {
        CPT_OpenCockpitGamen1(id0, id1, layout);
    } else {
        CPT_OpenCockpitGamen2(id0, id1, id2, layout);
    }
}
