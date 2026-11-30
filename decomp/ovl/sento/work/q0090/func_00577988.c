#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefAlphaKey { s16 start; s16 end; s16 from; s16 to; } SefAlphaKey;
typedef struct SefAlphaFade { u8 pad0[4]; f32 elapsed; u8 pad8[4]; u8 from; u8 to; u16 time; f32 step; u8 pad14[4]; s32 flags; } SefAlphaFade;
extern SefAlphaFade D_005FFFF8[50];
/* code */
/* Takes a free alpha-fade slot and sets it up from an alpha key (start/end frame, from/to alpha); returns the slot or -1. */
s8 func_00577988(u8 kind, SefAlphaKey *key)
{
    SefAlphaFade *fade = D_005FFFF8;
    s32 i;

    for (i = 0; i < 50; i++, fade++) {
        if (!(fade->flags & 1)) {
            fade->elapsed = 0;
            fade->flags |= 1;
            fade->from = key->from;
            fade->to = key->to;
            fade->time = key->end - key->start;
            fade->step = ((f32)key->to - (f32)key->from) / fade->time;
            if (kind == 2) {
                fade->flags |= 2;
            } else {
                fade->flags &= ~2;
            }
            break;
        }
    }
    if (i < 50) {
        return i;
    }
    return -1;
}
