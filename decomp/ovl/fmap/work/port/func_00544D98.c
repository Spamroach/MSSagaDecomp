#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern Task *D_006202D0;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern void func_6858E0(WinNormalParam *param);
extern WinNormalParam D_00620C48[];
/* code */
/* Closes the save-file list: ends its five windows, unlinks its draw prims and deletes the task. */
void func_00544D98(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        func_6858E0(&D_00620C48[i]);
    }
    for (i = 0; i < 5; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6F3);
    }
    for (i = 0; i < 20; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6F8);
    }
    B3D_UnLink2DDrawPrim(0x70C);
    for (i = 0; i < 5; i++) {
        B3D_UnLink2DDrawPrim(i + 0x70D);
    }
    for (i = 0; i < 10; i++) {
        B3D_UnLink2DDrawPrim(i + 0x712);
    }
    SYS_DelTask(D_006202D0);
    D_006202D0 = NULL;
}
