#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefSprite { u8 pad0[0x2C]; u8 *unk2C; u8 pad30[4]; } EsefSprite;
typedef struct EsefWork { u8 pad0[4]; s32 type; s32 camera; u8 padC[4]; EsefSprite sprite[2]; u8 pad78[4]; s16 id; u8 pad7E[2]; u16 flags; u8 pad82[2]; } EsefWork;
extern Task **func_0057FF88(s32 id);
/* code */
/* Pauses or resumes screen effect `id` (only effects below 20 can be paused). */
s32 ESEF_ScreenEffectPause(s32 id, s32 pause)
{
    Task **slot;
    EsefWork *work;

    slot = func_0057FF88(id);
    if (slot != NULL) {
        if ((u32)id < 20) {
            work = (EsefWork *)(*slot)->state;
            if (pause) {
                work->flags |= 0x8000;
            } else {
                work->flags &= 0x7FFF;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}
