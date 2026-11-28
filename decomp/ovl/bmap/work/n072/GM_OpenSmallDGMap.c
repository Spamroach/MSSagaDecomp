#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct SmallDGMapWork { u8 state; u8 unk1; s16 mapNo; s16 floor; u8 pad6[2]; s32 texture; } SmallDGMapWork;
extern void func_00545EC0(Task *task);
extern s16 func_005473E0(s16 mapId);
extern s8 D_0058EEF8;
extern Task *D_00630F54;
/* code */
/* Starts the task that shows the small dungeon map window. */
void GM_OpenSmallDGMap(s32 mapNo)
{
    SmallDGMapWork *work;

    if (D_0058EEF8 != 0) {
        D_00630F54 = SYS_RgstTask(func_00545EC0, 0xC, 0xFF);
        work = (SmallDGMapWork *)D_00630F54->state;
        work->state = 0;
        work->mapNo = mapNo;
        work->floor = func_005473E0(mapNo);
        work->unk1 = 0;
    }
}
