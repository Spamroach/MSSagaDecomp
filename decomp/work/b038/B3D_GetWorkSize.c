#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dSystemConfig {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} B3dSystemConfig;
/* code */
/* Computes the work memory size the 3D system needs for the given object counts. */
s32 B3D_GetWorkSize(B3dSystemConfig *config)
{
    return config->unk0 * 4 + config->unk4 * 0x7C + config->unk8 * 4 + config->unkC * 4
         + config->unk10 * 0x14 + config->unk14 * 4 + config->unk18 * 0x40 + config->unk1C * 0x80
         + config->unk20 * 0x9C + config->unk24 * 0x30 + config->unk28 * 0x3C + config->unk2C * 4;
}
