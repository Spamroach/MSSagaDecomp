#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapCamera { u8 mode; u8 moved; s16 angle; u8 pad4[4]; s16 dist; u8 padA[2]; f32 speed; f32 fov; u8 pad14[0xC]; f32 unk20[4]; f32 unk30[4]; u8 pad40[0xA0]; f32 moveMatrix[4][4]; } FmapCamera;
extern FmapCamera FMAP_glb_camera;
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 stickX; s16 stickY; s16 unk10; u8 pad12[0xE]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
extern s32 func_00526300(f32 m[4][4], f32 dir[4]);
extern s16 D_003C9890;
extern s16 D_003C9898;
/* code */
/* Builds the camera's movement matrix from its horizontal view direction and latches the analog stick. */
void FMAP_MoveVectorCamera_calc(void)
{
    f32 dir[4];

    dir[0] = FMAP_glb_camera.unk20[0] - FMAP_glb_camera.unk30[0];
    dir[1] = 0.0f;
    dir[2] = FMAP_glb_camera.unk20[2] - FMAP_glb_camera.unk30[2];
    dir[3] = 1.0f;
    func_00526300(FMAP_glb_camera.moveMatrix, dir);
    FMAP_glb_player.stickX = D_003C9890;
    FMAP_glb_player.stickY = D_003C9898;
}
