#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005EC0B0[8];
/* code */
/* Event insert-value lookup: returns in *out the save-data record that insert value idx selects for the given kind (0 = pointer to data, 1 = pointer to the raw value, -1 = unknown kind). */
s32 func_00554C18(s32 arg0, s32 arg1, u32 kind, s32 idx, void **out)
{
    switch (kind) {
    case 0:
        *out = &GLB_DATA->unk1880[0];
        return 0;
    case 1:
    case 8:
    case 32:
        *out = &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[D_005EC0B0[idx]]].unk0];
        return 0;
    case 2:
    case 5:
    case 6:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
        *out = &GLB_DATA->unk1880[D_005EC0B0[idx]];
        return 0;
    case 12:
    case 13:
    case 14:
    case 15:
    case 25:
    case 38:
        *out = &GLB_DATA->unk22FC[D_005EC0B0[idx]];
        return 0;
    case 26:
    case 33:
        *out = &GLB_DATA->unk116D8[D_005EC0B0[idx]];
        return 0;
    case 34:
        *out = &GLB_DATA->unk12024[D_005EC0B0[idx]];
        return 0;
    case 16:
        *out = &GLB_DATA->unk1BAE8[D_005EC0B0[idx]];
        return 0;
    case 17:
    case 18:
        *out = &D_005EC0B0[idx];
        return 1;
    default:
        return -1;
    }
}
