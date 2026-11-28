#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecRgstCamera { s32 dataNo; s16 cameraNo; s8 kind; s8 unk7; s8 loaded; s8 unk9; u8 padA[2]; } SecRgstCamera;
extern SecRgstCamera D_005ED040[20];
extern void func_005703E8(u16 cameraNo, s32 dataNo, u16 mode);
extern s32 func_005710F0(void);
/* code */
/* Starts the battle-end camera of the given kind (8/9: the registered random camera, 10: a fixed one chosen by enemy deaths). */
void SEC_SetSentoEndCamera(u8 kind, u8 mode)
{
    switch (kind) {
    case 8:
    case 9:
        func_005703E8(D_005ED040[0].cameraNo, D_005ED040[0].dataNo, mode + 0xE);
        break;
    case 10:
        if (func_005710F0() == 0) {
            func_005703E8(0x9E, -1, 0xD);
        } else {
            func_005703E8(2, -1, 0xD);
        }
        break;
    }
}
