#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtScene { s32 id; u8 pad4[4]; s16 unk8; s16 objectCount; s16 lightCount; s16 lightFadeCount; s16 unk10; s16 messageCount; u8 pad14[2]; s16 sortCount; s16 soundCount; u16 commandCount; u8 pad1C[4]; s32 cameraOffset; s32 fogOffset; s32 objectOffset; s32 lightOffset; s32 unk30; s32 unk34; s32 unk38; u8 pad3C[4]; s32 sortOffset; s32 unk44; s32 commandOffset; s32 unk4C; } EvtScene;
typedef struct EvtSceneSortEntry { s32 frame; s32 id; } EvtSceneSortEntry;
extern void func_0051EA90(s32 effect);
extern EvtSceneSortEntry D_005A6A20[];
/* code */
/* Applies the scene's first scheduled screen effect of kind 0..4 (searches the sorted effect list until one is found). */
void func_0051DFE8(EvtScene *scene)
{
    s32 i;
    s32 id;

    for (i = 0; ; i++) {
        id = D_005A6A20[i].id;
        if (id < 100) {
            id--;
            if ((u32)id < 5) {
                func_0051EA90(id);
                break;
            }
        }
    }
}
