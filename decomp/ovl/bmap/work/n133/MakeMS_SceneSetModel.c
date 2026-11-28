#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MakeMsWork { u16 stat; u16 unitNo; u8 readId; s8 cloned; u8 unk6; u8 unk7; u16 unk8[3][16]; u8 unk68[16]; s8 unk78[16]; u16 unk88[3][16]; u8 unkE8[16]; s16 unkF8[16]; s8 unk118[16]; } MakeMsWork;
extern Task *D_0059AB9C;
extern u8 D_005995D8[][3];
/* code */
/* Puts the MS model (handle 3) and its light models into the given scene and shows the lights. */
void MakeMS_SceneSetModel(s8 scene)
{
    MakeMsWork *work = (MakeMsWork *)D_0059AB9C->state;
    s32 i;
    s32 handle = 10;
    B3dModel *model;

    B3D_GetModel(3)->unk8 = scene;
    for (i = 0; i < 3; i++) {
        if (D_005995D8[work->unk8[0][0]][i] != 0) {
            model = B3D_GetModel(handle);
            handle++;
            model->unk8 = scene;
            model->unkE |= 1;
        }
    }
}
