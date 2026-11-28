#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpc { u16 type; u8 pad2[0x16]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x19]; s16 linkNo; f32 target[3]; } FmapNpc;
extern f32 func_00528010(f32 cur, f32 target, f32 rate);
/* code */
/* Turns the NPC's y rotation a step (rate) towards an angle; returns 0 once it is reached. */
s32 FMAP_calcNpcRotetoYR(FmapNpc *npc, f32 angle, f32 rate)
{
    s32 type;
    f32 rotY;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            rotY = func_00528010(npc->rot[1], angle, rate);
            if (npc->rot[1] != rotY) {
                npc->rot[1] = rotY;
                return 1;
            }
            return 0;
        }
    }
    return 1;
}
