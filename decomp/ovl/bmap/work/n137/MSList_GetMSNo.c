#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MSListWork { s8 kind[52]; char name[52][18]; u8 total[52]; u8 enable[52]; s32 msNo[52]; } MSListWork;
extern Task *D_0059ACF8;
extern s32 D_0059AD0C;
extern s32 D_00657E28;
/* code */
/* Returns the MS number under the cursor (party MS: MS index, stored MS: -(slot + 1)). */
s32 MSList_GetMSNo(void)
{
    return ((MSListWork *)D_0059ACF8->state)->msNo[D_0059AD0C + D_00657E28];
}
