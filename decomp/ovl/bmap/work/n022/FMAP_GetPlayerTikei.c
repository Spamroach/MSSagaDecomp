#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
extern u16 FMAP_GetTikeiZokusei(f32 *pos);
extern u16 func_00523580(u8 zokusei);
/* code */
/* Returns the terrain kind under the player (attribute 1 when none was found). */
u16 FMAP_GetPlayerTikei(void)
{
    s16 zokusei = FMAP_GetTikeiZokusei(FMAP_glb_player.pos);

    if (zokusei < 0) {
        zokusei = 1;
    }
    return func_00523580(zokusei);
}
