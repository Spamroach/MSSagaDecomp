#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_0052AD10(s16 id, s16 value);
extern s32 func_0052AE28(s16 id, s16 npcId);
/* code */
/* Attaches model `id` to the move script `script` (-1 detaches it from every script). */
void FMAP_setIdoScriptModel(s16 id, s16 script)
{
    if (script == -1) {
        func_0052AD10(-1, id);
    } else {
        func_0052AE28(script, id);
    }
}
