#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[8]; s16 unk1C; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; s16 unk50; u8 pad52[2]; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
typedef struct BmapShopMsgTbl { s16 *msg; s32 unk4; } BmapShopMsgTbl;
extern BmapShopMsgTbl D_00598FA8[];
extern s32 ShopMenu_GetCurosrPos(void);
/* code */
/* Shop menu: shows the help message of the item under the cursor (row 5 maps to the menu's own entry), returns the cursor row. */
s32 func_0056CA78(MnmfMapMenuWork *work)
{
    s32 pos;

    pos = ShopMenu_GetCurosrPos();
    if (pos == 5) {
        pos = D_00598FA8[work->menu].unk4;
    }
    func_6A9B10(D_00598FA8[work->menu].msg[pos], NULL);
    return pos;
}
