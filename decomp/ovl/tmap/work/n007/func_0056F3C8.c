#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct KyokaUnitRec { u8 msNo; u8 pad1[0xB]; } KyokaUnitRec;
typedef struct KyokaMsPart { u16 type; u16 item; } KyokaMsPart;
typedef struct KyokaMsRec { u8 pad0[0x22]; KyokaMsPart parts[6]; u8 pad3A[0x42]; } KyokaMsRec;
typedef struct KyokaStockItem { u8 unk0; u8 pad1[0x1E]; u8 kind; u16 no; u8 pad22[6]; } KyokaStockItem;
typedef struct KyokaEquipInfo { u8 pad0[2]; u16 unk2; u8 pad4[6]; s16 unkA; u8 padC[2]; u8 unkE; u8 padF[0x11]; } KyokaEquipInfo;
typedef struct KyokaGlbData { u8 pad0[0xB89]; u8 unitIndex[6]; u8 padB8F; KyokaUnitRec unit[6]; u8 padBD8[0x11D0]; KyokaMsRec ms[11]; KyokaStockItem item[983]; u8 padBC94[0x314]; KyokaEquipInfo equip[440]; } KyokaGlbData;
#define KYOKA_GLB ((KyokaGlbData *)0x01FDD000)
static inline KyokaGlbData *Kyoka_GetGlb(void) { return KYOKA_GLB; }
#define KYOKA_ITEM(i) (((KyokaGlbData *)((u8 *)Kyoka_GetGlb() + (i) * sizeof(KyokaStockItem)))->item[0])
#define KYOKA_UNIT(i) (((KyokaGlbData *)((u8 *)Kyoka_GetGlb() + (i) * sizeof(KyokaUnitRec)))->unit[0])
/* code */
/* Finds the stock slot holding item (kind, no); -1 when there is none. */
s32 func_0056F3C8(u8 kind, u16 no)
{
    u32 i;

    for (i = 0; i < 983; i++) {
        if (KYOKA_ITEM(i).kind == kind && KYOKA_ITEM(i).no == no) {
            return i;
        }
    }
    return -1;
}
