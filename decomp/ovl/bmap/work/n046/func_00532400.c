#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapModelObj { u8 pad0[0x10]; u16 cond[3]; s16 animNo; s16 animHandle; s16 texNo; s16 texHandle; s16 type; s16 id; s16 handle; s16 kage; s16 node; f32 yOfs; s16 animeInit; s16 mdlTexNo; f32 pos[3]; f32 rot[4]; s32 animWork; s16 anime; u8 pad52[2]; s16 animeNext; u8 pad56[6]; f32 animeTime; u8 pad60[4]; f32 animeEnd; u8 pad68[4]; f32 animeDiv; f32 animeLen; u8 pad74[4]; s32 animSize; s32 texSize; s32 visible; } FmapModelObj;
extern void *func_00533FF8(s32 handle);
extern s32 func_00534038(s32 handle);
extern s32 func_00534040(s32 handle);
/* code */
/* Returns the handle of the first model in the list whose number (cond[1] without bit 15) is no, or 0. */
s32 func_00532400(s32 handle, s32 no)
{
    FmapModelObj *obj;

    for (; func_00534038(handle) == 0; handle = func_00534040(handle)) {
        obj = func_00533FF8(handle);
        if ((obj->cond[1] & ~0x8000) == no) {
            return handle;
        }
    }
    return 0;
}
