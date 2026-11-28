#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapCokpitFace { s16 face0; s16 face1; } FmapCokpitFace;
typedef struct FmapFaceSelect { s16 id; s16 no; } FmapFaceSelect;
extern s32 FMAP_ChkID(s16 id);
extern s32 FMAP_getCokpitID(s16 id);
extern void func_00534920(s16 id, s16 mode);
extern s16 D_0059BB00[];
extern s16 D_0059BAB8[];
extern s16 D_0059BFE0[];
extern FmapCokpitFace D_0059BFF0[];
extern s16 D_0059C058[];
extern FmapFaceSelect D_00586A18[];
/* code */
/* Starts preloading the model file(s) of map object `id` (file chosen by the id's group). */
void FMAP_PreloadObj(s16 id, s8 mode)
{
    s16 no;
    s16 i;

    switch (FMAP_ChkID(id)) {
    case 0:
    case 4:
        func_00534920(D_0059BB00[id - 1], mode);
        break;
    case 12:
        func_00534920(0x637C, mode);
        break;
    case 10:
        func_00534920(D_0059BAB8[id - 0x2E4], mode);
        break;
    case 5:
        func_00534920(0x4ED3, mode);
        break;
    case 3:
        no = -1;
        for (i = 0; D_00586A18[i].id != -1; i++) {
            if (D_00586A18[i].id == id) {
                no = D_00586A18[i].no;
                break;
            }
        }
        if (no == -1) {
            no = 1;
            if (id <= 0x86A) {
                no = 0;
            }
        }
        func_00534920(D_0059BFE0[no], mode);
        break;
    case 8:
        func_00534920(D_0059BFF0[FMAP_getCokpitID(id)].face0, mode);
        if (D_0059BFF0[FMAP_getCokpitID(id)].face1 != -1) {
            func_00534920(D_0059BFF0[FMAP_getCokpitID(id)].face1, mode);
        }
        break;
    case 7:
        func_00534920(D_0059C058[id - 0x1388], mode);
        break;
    }
}
