#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvListWork { s16 floorIdx[10]; u8 enable[10]; } EvListWork;
extern Task *D_00596C90;
extern s32 D_00596CA0;
extern s16 D_00596CB0[];
extern s32 D_0063EE00;
/* code */
/* Returns the floor number of the event list entry under the cursor (0 when no list is open). */
s32 EvList_GetFloorNo(void)
{
    if (D_00596C90 != NULL) {
        return D_00596CB0[((EvListWork *)D_00596C90->state)->floorIdx[D_00596CA0 + D_0063EE00]];
    }
    return 0;
}
