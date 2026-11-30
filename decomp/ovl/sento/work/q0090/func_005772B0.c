#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefMoveKey { s16 start; s16 end; s16 from[3]; u8 padA[2]; s16 to[3]; u8 pad12[2]; } SefMoveKey;
typedef struct SefNodeMove { u8 pad0[4]; f32 pos[3]; s16 target[3]; u8 pad16[2]; f32 time; f32 elapsed; s32 flags; f32 step[3]; } SefNodeMove;
extern SefNodeMove D_005FC498[50];
/* code */
/* Takes a free node-move slot and sets it up from a move key (start/end frame, from/to position); returns the slot or -1. */
s8 func_005772B0(u8 kind, SefMoveKey *key)
{
    SefNodeMove *move = D_005FC498;
    s32 i;
    f32 time;

    for (i = 0; i < 50; i++, move++) {
        if (!(move->flags & 1)) {
            move->elapsed = 0;
            move->flags |= 1;
            move->pos[0] = key->from[0];
            move->pos[1] = key->from[1];
            move->pos[2] = key->from[2];
            move->target[0] = key->to[0];
            move->target[1] = key->to[1];
            move->target[2] = key->to[2];
            move->time = time = key->end - key->start;
            move->step[0] = ((f32)key->to[0] - (f32)key->from[0]) / time;
            move->step[1] = ((f32)key->to[1] - (f32)key->from[1]) / time;
            move->step[2] = ((f32)key->to[2] - (f32)key->from[2]) / time;
            if (kind == 2) {
                move->flags |= 2;
            } else {
                move->flags &= ~2;
            }
            break;
        }
    }
    if (i < 50) {
        return i;
    }
    return -1;
}
