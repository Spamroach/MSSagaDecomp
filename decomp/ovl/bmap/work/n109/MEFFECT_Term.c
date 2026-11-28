#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_006562BC;
extern s32 MEFFECT_GetStat(void);
extern void func_005674B8(const char *fmt, ...);
/* code */
/* Shuts the map effect system down (complains when effects or materials are still alive). */
s32 MEFFECT_Term(void)
{
    if (MEFFECT_GetStat() != 0) {
        func_005674B8("MEFFECT_Term::NG\n");
    }
    SYS_DelTask(D_006562BC);
    return 1;
}
