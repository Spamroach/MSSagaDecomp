#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapEntryInfo { u16 unk0; u16 unk2; u16 unk4; u8 unk6; u8 pad7; s16 unk8; s16 unkA; } BmapEntryInfo;
extern BmapEntryInfo D_6C2B18;
extern s16 D_00596270[2][4];
extern void FMAP_EncountHendou(s16 arg0, s16 arg1, s16 count, s16 flags);
extern void func_69B420(void);
/* code */
/* Picks the blur effect for the map entry kind (and sets up the encounter rate for kinds 3/4); -1 for kind 5. */
s32 func_005544E0(void)
{
    s32 blur;
    u8 kind;

    kind = D_6C2B18.unk6;
    if (kind == 1) {
        blur = 9;
    } else if (kind == 2) {
        blur = 10;
    } else if (kind == 3) {
        blur = 12;
        FMAP_EncountHendou(D_00596270[0][0], D_00596270[0][1], D_00596270[0][2], D_00596270[0][3]);
        func_69B420();
    } else if (kind == 4) {
        blur = 13;
        FMAP_EncountHendou(D_00596270[1][0], D_00596270[1][1], D_00596270[1][2], D_00596270[1][3]);
        func_69B420();
    } else if (kind == 5) {
        blur = -1;
    }
    return blur;
}
