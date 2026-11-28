#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpc { u16 type; u8 pad2[0x16]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x19]; s16 linkNo; f32 target[3]; } FmapNpc;
extern f32 D_00587770[4];
extern f32 func_00527DE8(f32 *from, f32 *to);
extern f32 func_00528010(f32 cur, f32 target, f32 rate);
/* code */
/* Turns the NPC's y rotation a step (rate) towards a point; returns 0 once it faces it. */
s32 FMAP_calcNpcRotetoYV(FmapNpc *npc, f32 rate, f32 *point)
{
    s32 type;
    f32 dir[4];
    f32 rotY;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            dir[0] = point[0] - npc->pos[0];
            dir[1] = point[1] - npc->pos[1];
            dir[2] = point[2] - npc->pos[2];
            dir[3] = 1.0f;
            rotY = func_00528010(npc->rot[1], func_00527DE8(D_00587770, dir), rate);
            if (npc->rot[1] != rotY) {
                npc->rot[1] = rotY;
                return 1;
            }
            return 0;
        }
    }
    return 1;
}
