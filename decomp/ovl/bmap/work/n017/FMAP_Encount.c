#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct FmapEncountWork { FmapEncountTeam team; s16 unkE; u8 pad10[0xA]; s8 unk1A; s8 unk1B; s16 unk1C; u8 pad1E[2]; s16 unk20; } FmapEncountWork;
extern FmapEncountWork FMAP_glb_encount;
extern void func_00520C78(s32 arg0, s32 arg1);
/* code */
/* Runs the encounter check and copies the pending enemy team, if any; returns 1 when there is one. */
s32 FMAP_Encount(FmapEncountTeam *team)
{
    if (FMAP_glb_task_info != NULL) {
        func_00520C78(0, 1);
        if (FMAP_glb_encount.team.unkC != -1) {
            *team = FMAP_glb_encount.team;
            return 1;
        }
    }
    return 0;
}
