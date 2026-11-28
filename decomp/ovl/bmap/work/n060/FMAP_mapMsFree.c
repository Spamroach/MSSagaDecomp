#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapChengInfo { s16 unk0; s16 unk2; s16 unk4; u8 pad6[2]; f32 pos[3]; f32 rot[3]; } FmapChengInfo;
extern void FMAP_LDMS_RemoveModel(u8 no);
/* code */
/* Before a map change: removes the loaded MS models of slots 1-3 unless the target map keeps them. */
void FMAP_mapMsFree(FmapChengInfo *info)
{
    s16 i;

    if (info->unk2 == -1) {
        return;
    }
    if ((u16)info->unk2 < 2) {
        return;
    }
    if ((u16)info->unk2 >= 0xEB && (u16)info->unk2 < 0x298) {
        return;
    }
    for (i = 1; i < 4; i++) {
        switch (LDMS_GetMSStat(i)) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            FMAP_LDMS_RemoveModel(i);
            break;
        }
    }
}
