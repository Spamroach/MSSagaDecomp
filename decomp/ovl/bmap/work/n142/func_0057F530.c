#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefSprite { u8 pad0[0x2C]; u8 *unk2C; u8 pad30[4]; } EsefSprite;
typedef struct EsefWork { u8 pad0[4]; s32 type; s32 camera; u8 padC[4]; EsefSprite sprite[2]; u8 pad78[4]; s16 id; u8 pad7E[2]; u16 flags; u8 pad82[2]; } EsefWork;
extern Task *D_0059ADB8[5];
extern void func_00580018(s32 type);
/* code */
/* Ends the effect type of a stopping screen effect unless another running effect still uses it. */
void func_0057F530(EsefWork *work)
{
    EsefWork *other;
    s32 inUse;
    s32 i;

    inUse = 0;
    for (i = 0; i < 5; i++) {
        if (D_0059ADB8[i] != NULL) {
            other = (EsefWork *)D_0059ADB8[i]->state;
            if (other->id != work->id && other->type == work->type) {
                inUse = 1;
                break;
            }
        }
    }
    if (!inUse) {
        if (work->type != 0x17 || SWEF_SwEffectState() == 5) {
            func_00580018(work->type);
        }
    }
}
