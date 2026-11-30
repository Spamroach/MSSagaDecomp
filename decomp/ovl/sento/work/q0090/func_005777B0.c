#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefUvKey { s16 start; s16 end; s16 frameU; s16 frameV; s16 moveU; s16 moveV; } SefUvKey;
typedef struct SefUvScroll { f32 elapsed; s32 flags; f32 time; f32 speedU; f32 speedV; s16 frameU; s16 frameV; s16 countU; s16 countV; u8 pad1C[4]; } SefUvScroll;
extern SefUvScroll D_005FCDF8[50];
/* code */
/* Takes a free UV-scroll slot and sets it up from a UV key (start/end frame, per-axis frames and distance); returns the slot or -1. */
s8 func_005777B0(u8 kind, SefUvKey *key)
{
    SefUvScroll *scroll = D_005FCDF8;
    s32 i;

    for (i = 0; i < 50; i++, scroll++) {
        if (!(scroll->flags & 1)) {
            scroll->elapsed = 0;
            scroll->flags |= 1;
            scroll->time = key->end - key->start;
            scroll->frameU = key->frameU;
            scroll->frameV = key->frameV;
            if (key->frameU > 0) {
                scroll->speedU = (f32)key->moveU / (f32)key->frameU;
                scroll->countU = key->frameU;
            } else {
                scroll->speedU = 0;
                scroll->countU = 0;
            }
            if (key->frameV > 0) {
                scroll->speedV = (f32)key->moveV / (f32)key->frameV;
                scroll->countV = key->frameV;
            } else {
                scroll->speedV = 0;
                scroll->countV = 0;
            }
            if (kind == 2) {
                scroll->flags |= 2;
            } else {
                scroll->flags &= ~2;
            }
            break;
        }
    }
    if (i < 50) {
        return i;
    }
    return -1;
}
