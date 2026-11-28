#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BigDGMapWork { u8 state; s8 jotai; u8 pad2[2]; s32 unk4; s32 unk8; s32 texture; u8 pad10[0x14]; s16 mapNo; s16 floor; s16 unk28; u8 pad2A; u8 unk2B; } BigDGMapWork;
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork *FMAP_PlayerWorkGet(void);
extern void func_00543588(Task *task);
extern s16 func_005473E0(s16 mapId);
extern s8 D_0058EEF8;
extern Task *D_00630F50;
/* code */
/* Starts the task that shows the big dungeon map; on multi-level maps the player's height picks the level shown. */
void GM_OpenBigDGMap(s32 mapNo)
{
    BigDGMapWork *work;
    FmapPlayerWork *player;

    if (D_0058EEF8 == 0) {
        return;
    }
    D_00630F50 = SYS_RgstTask(func_00543588, 0x2C, 0xFF);
    work = (BigDGMapWork *)D_00630F50->state;
    work->mapNo = mapNo;
    work->state = 2;
    work->floor = func_005473E0(mapNo);
    work->unk28 = func_005473E0(mapNo);
    work->jotai = 0;
    work->unk2B = 0;
    player = FMAP_PlayerWorkGet();
    if (work->mapNo == 0x1E0) {
        if (player->pos[1] > 49.0423) {
            work->floor = 0x18;
            work->unk4 = 0x648F;
            work->unk8 = 0x648D;
            work->state = 0;
        } else if (player->pos[1] > 16.0179) {
            work->floor = 0x17;
            work->unk4 = 0x648E;
            work->unk8 = 0x648D;
            work->state = 0;
        }
    } else if (work->mapNo == 0x1E1) {
        if (player->pos[1] > 16.0179) {
            work->floor = 0x14;
            work->unk4 = 0x648C;
            work->unk8 = 0x648B;
            work->state = 0;
        }
    } else if (work->mapNo == 0x1E2) {
        if (player->pos[1] > 16.0179) {
            work->floor = 0x14;
            work->unk4 = 0x648C;
            work->unk8 = 0x648B;
            work->state = 0;
        }
    } else if (work->mapNo == 0x1E3) {
        if (player->pos[1] <= 16.0179) {
            work->floor = 0x1B;
            work->unk4 = 0x6490;
            work->unk8 = 0x648B;
            work->state = 0;
        }
    } else if (work->mapNo == 0x1E4) {
        if (player->pos[1] <= 16.0179) {
            work->floor = 0x1B;
            work->unk4 = 0x6490;
            work->unk8 = 0x648B;
            work->state = 0;
        }
    } else if (work->mapNo == 0x1E5) {
        if (player->pos[1] <= 16.0179) {
            work->floor = 0x1B;
            work->unk4 = 0x6490;
            work->unk8 = 0x648B;
            work->state = 0;
        }
    } else if (work->mapNo == 0x1E6) {
        if (player->pos[1] > -15.3945) {
            work->floor = 0x17;
            work->unk4 = 0x648E;
            work->unk8 = 0x648D;
            work->state = 0;
        }
    } else if (work->mapNo == 0x25F) {
        if (player->pos[1] > 49.0423) {
            work->floor = 0x2B;
            work->unk4 = 0x6495;
            work->unk8 = 0x6493;
            work->state = 0;
        } else if (player->pos[1] > 16.0179) {
            work->floor = 0x2A;
            work->unk4 = 0x6494;
            work->unk8 = 0x6493;
            work->state = 0;
        }
    } else if (work->mapNo == 0x260) {
        if (player->pos[1] > 16.0179) {
            work->floor = 0x27;
            work->unk4 = 0x6492;
            work->unk8 = 0x6491;
            work->state = 0;
        }
    } else if (work->mapNo == 0x261) {
        if (player->pos[1] > 16.0179) {
            work->floor = 0x27;
            work->unk4 = 0x6492;
            work->unk8 = 0x6491;
            work->state = 0;
        }
    } else if (work->mapNo == 0x262) {
        if (player->pos[1] <= 16.0179) {
            work->floor = 0x2E;
            work->unk4 = 0x6496;
            work->unk8 = 0x6491;
            work->state = 0;
        }
    } else if (work->mapNo == 0x263) {
        if (player->pos[1] <= 16.0179) {
            work->floor = 0x2E;
            work->unk4 = 0x6496;
            work->unk8 = 0x6491;
            work->state = 0;
        }
    } else if (work->mapNo == 0x264) {
        if (player->pos[1] <= 16.0179) {
            work->floor = 0x2E;
            work->unk4 = 0x6496;
            work->unk8 = 0x6491;
            work->state = 0;
        }
    } else if (work->mapNo == 0x265) {
        if (player->pos[1] > -15.3945) {
            work->floor = 0x2A;
            work->unk4 = 0x6494;
            work->unk8 = 0x6493;
            work->state = 0;
        }
    }
}
