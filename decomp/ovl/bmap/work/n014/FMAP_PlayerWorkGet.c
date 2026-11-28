#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
/* code */
/* Returns the field map player work. */
FmapPlayerWork *FMAP_PlayerWorkGet(void)
{
    return &FMAP_glb_player;
}
