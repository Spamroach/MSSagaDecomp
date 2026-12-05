#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Advances a node-move slot by one step and writes the node's scale (position / 100); returns 1 when the move is over. */
s32 func_00577420(s8 slot, SefModel *model, u8 node)
{
    SefNodeMove *move = &((SefNodeMove *)D_005FC498)[slot];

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
