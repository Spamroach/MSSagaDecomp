#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct PilotListWork { s16 charNo[6]; u8 enable[6]; u8 kind[6]; char name[6][14]; char msName[6][18]; } PilotListWork;
extern Task *D_0059AD94;
extern s32 D_00658A0C;
/* code */
/* Returns the character number under the pilot list cursor (0xFF when the list is closed). */
s32 PilotList_GetCharNo(void)
{
    if (D_0059AD94 != NULL) {
        return ((PilotListWork *)D_0059AD94->state)->charNo[D_00658A0C];
    }
    return 0xFF;
}
