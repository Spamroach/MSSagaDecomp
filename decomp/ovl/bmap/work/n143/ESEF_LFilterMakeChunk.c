#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefLFilterData { B3dRGBA colors[4]; s32 unk10; s32 unk14; B3dRGBA top; B3dRGBA bottom; u8 mode; u8 blend; s16 next; } EsefLFilterData;
typedef struct EsefLFilterWork { EsefLFilterData data; B3d2DQuadPrim **prims; s16 index; u16 flags; s16 mode; s16 unk2E; } EsefLFilterWork;
extern Task *D_0059ADD0[7];
extern s32 ESEF_LFilterQuery(void);
extern s32 ESEF_LFilterMake(EsefLFilterData *data);
/* code */
/* Creates a light filter for every entry of a filter chunk (unless one is active); battle filters are also kept for the battle. */
s32 ESEF_LFilterMakeChunk(u8 *chunk)
{
    EsefLFilterData *entry;

    if (chunk == NULL) {
        return 0;
    }
    if (ESEF_LFilterQuery() != 0) {
        return 0;
    }
    entry = (EsefLFilterData *)(chunk + 4);
    if (*(f32 *)&entry->colors[3] == 0.0f) {
        return 0;
    }
    do {
        ESEF_LFilterMake(entry);
        if (entry->mode == 2) {
            SWEF_SetLFilterForBattle((SwefLFilter *)entry);
        }
    } while ((entry++)->next != 0);
    return 1;
}
