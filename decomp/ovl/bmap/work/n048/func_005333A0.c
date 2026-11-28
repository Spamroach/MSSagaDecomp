#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
extern Task *FMAP_glb_task_info;
extern s32 D_0058DB40;
extern u8 D_00630C80[];
/* code */
/* Sets up a particle under a free (or the given) handle from the 0xC.. pool, resets its frame and returns the handle. */
s32 func_005333A0(B3dChunkHeader *data, s32 texDicHandle, s32 handle)
{
    s16 i;
    s16 bit;
    B3dParticle *particle;
    B3dMatrix *matrix;

    if (handle == -1) {
        for (i = 0; i < 1; i++) {
            if (D_00630C80[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_00630C80[i] >> bit) & 1)) {
                        break;
                    }
                }
                if (bit < 8) {
                    handle = i * 8 + bit;
                    break;
                }
            }
        }
    } else {
        handle -= 0xC;
    }
    D_00630C80[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    handle += 0xC;
    B3D_SetParticle(data, texDicHandle, handle);
    particle = B3D_GetParticle(handle);
    particle->unkC = ((FmapTaskWork *)FMAP_glb_task_info->state)->unk58[D_0058DB40];
    particle->unkA |= 0x11;
    matrix = &particle->clump->frame->modelling;
    matrix->right.x = 1.0f;
    matrix->right.y = 0.0f;
    matrix->right.z = 0.0f;
    matrix->up.x = 0.0f;
    matrix->up.y = 1.0f;
    matrix->up.z = 0.0f;
    matrix->at.x = 0.0f;
    matrix->at.y = 0.0f;
    matrix->at.z = 1.0f;
    matrix->pos.x = 0.0f;
    matrix->pos.y = 0.0f;
    matrix->pos.z = 0.0f;
    RwFrameUpdateObjects((B3dRwFrame *)particle->clump->frame);
    return handle;
}
