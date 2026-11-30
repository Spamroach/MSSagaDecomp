#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefModel { u8 state; u8 pad1[1]; u8 nodeNum; u8 flags; u8 callback; u8 pad5[0x1B]; u8 nodeMode[8]; B3dV3d scale; u8 pad34[4]; B3dV3d nodeScale[8]; u8 pad98[0xC8]; s32 handle; s32 txd; s32 anim; } SefModel;
typedef struct SefNodeMove { u8 pad0[4]; f32 pos[3]; s16 target[3]; u8 pad16[2]; f32 time; f32 elapsed; s32 flags; f32 step[3]; } SefNodeMove;
extern SefNodeMove D_005FC498[50];
/* code */
/* Advances a node-move slot by one step and writes the node's scale (position / 100); returns 1 when the move is over. */
s32 func_00577420(s8 slot, SefModel *model, u8 node)
{
    SefNodeMove *move = &D_005FC498[slot];

    move->elapsed += sesPlaySpeed;
    if (move->time == 0.0f) {
        if (!(move->flags & 2)) {
            model->nodeScale[node - 2].x = move->target[0] / 100;
            model->nodeScale[node - 2].y = (s16)(move->target[1] / 100);
            model->nodeScale[node - 2].z = (s16)(move->target[2] / 100);
        }
        move->flags &= ~1;
        return 1;
    }
    if (!(move->flags & 2)) {
        move->pos[0] += move->step[0] * sesPlaySpeed;
        move->pos[1] += move->step[1] * sesPlaySpeed;
        move->pos[2] += move->step[2] * sesPlaySpeed;
        model->nodeScale[node - 2].x = move->pos[0] / 100.0f;
        model->nodeScale[node - 2].y = move->pos[1] / 100.0f;
        model->nodeScale[node - 2].z = move->pos[2] / 100.0f;
    }
    move->time -= sesPlaySpeed;
    return 0;
}
