#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefSprite { u8 pad0[0x2C]; u8 *unk2C; u8 pad30[4]; } EsefSprite;
typedef struct EsefWork { u8 pad0[4]; s32 type; s32 camera; u8 padC[4]; EsefSprite sprite[2]; u8 pad78[4]; s16 id; u8 pad7E[2]; u16 flags; u8 pad82[2]; } EsefWork;
extern Task **func_0057FF88(s32 id);
/* code */
/* Returns whether screen effect `id` is still running (effects 11-19 end when their sprite fades out). */
s32 ESEF_ScreenEffectQuery(s32 id)
{
    Task **slot;
    EsefWork *work;

    slot = func_0057FF88(id);
    if (slot != NULL) {
        if ((u32)(id - 11) < 9) {
            work = (EsefWork *)(*slot)->state;
            if (work->sprite[0].unk2C != NULL && work->sprite[0].unk2C[3] == 0xFF) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
