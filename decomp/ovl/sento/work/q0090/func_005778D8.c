#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefUvScroll { f32 elapsed; s32 flags; f32 time; f32 speedU; f32 speedV; s16 frameU; s16 frameV; s16 countU; s16 countV; u8 pad1C[4]; } SefUvScroll;
extern SefUvScroll D_005FCDF8[50];
/* code */
/* Advances a UV-scroll slot: scrolls the node's texture UVs by the slot's speed; returns 1 when the scroll is over. */
s32 func_005778D8(s8 slot, SefModel *model, u8 node)
{
    SefUvScroll *scroll = &D_005FCDF8[slot];

    if (scroll->flags & 2) {
        B3D_Get2DDrawPrim(model->handle);
    } else {
        B3D_TransformGeometryTextureUV(model->handle, node, scroll->speedU * sesPlaySpeed, scroll->speedV * sesPlaySpeed);
    }
    if (scroll->time == 0.0f) {
        scroll->flags = 0;
        return 1;
    }
    scroll->time -= sesPlaySpeed;
    return 0;
}
