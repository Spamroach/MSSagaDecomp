#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern WinNormalParam D_00654348[];
extern void func_69EC60(WinNormalParam *param);
extern Task *D_006539D0;
/* code */
/* Closes the save-file list: ends its five windows, unlinks its draw prims and deletes the task. */
void func_0057B298(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        func_69EC60(&D_00654348[i]);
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
    SYS_DelTask(D_006539D0);
    D_006539D0 = NULL;
}
