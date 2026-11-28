#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00649248[8];
/* code */
s32 func_00561090(s32 arg0, s32 arg1, u32 kind, s32 idx, void **out)
{
    switch (kind) {
    case 0:
        *out = &GLB_DATA->unk1880[0];
        return 0;
    case 1:
    case 8:
    case 32:
        *out = &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[D_00649248[idx]]].unk0];
        return 0;
    case 2:
    case 5:
    case 6:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
        *out = &GLB_DATA->unk1880[D_00649248[idx]];
        return 0;
    case 12:
    case 13:
    case 14:
    case 15:
    case 25:
    case 38:
        *out = &GLB_DATA->unk22FC[D_00649248[idx]];
        return 0;
    case 26:
    case 33:
        *out = &GLB_DATA->unk116D8[D_00649248[idx]];
        return 0;
    case 34:
        *out = &GLB_DATA->unk12024[D_00649248[idx]];
        return 0;
    case 16:
        *out = &GLB_DATA->unk1BAE8[D_00649248[idx]];
        return 0;
    case 17:
    case 18:
        *out = &D_00649248[idx];
        return 1;
    default:
        return -1;
    }
}
