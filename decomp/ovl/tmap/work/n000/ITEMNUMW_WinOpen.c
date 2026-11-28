#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct GlbItemNumData { u8 pad0[0x7B2]; u8 num[983]; } GlbItemNumData;
typedef struct ItemNumWinWork { u8 state; s8 fade; u8 closing; u8 pad3; u16 num; u8 pad6[2]; s32 camera; } ItemNumWinWork;
extern Task *D_0064FA00;
extern WinNormalParam D_0064F9C0;
extern u8 D_0064F958[];
extern u8 D_0064F9A0[];
extern void func_00567C70(Task *task);
extern void func_00567E68(void);
extern void func_69E290(WinNormalParam *param);
/* code */
/* Opens the "Owned" window showing how many of an item the player has (0xFFFF: no number shown). */
void ITEMNUMW_WinOpen(u16 itemNo)
{
    ItemNumWinWork *work;

    if (D_0064FA00 != NULL) {
        func_00567E68();
    }
    D_0064FA00 = SYS_RgstTask(func_00567C70, 0xC, 0xFE);
    work = (ItemNumWinWork *)D_0064FA00->state;
    work->state = 0;
    if (itemNo != 0xFFFF) {
        work->num = (s8)((GlbItemNumData *)0x01FDD000)->num[itemNo];
    } else {
        work->num = itemNo;
    }
    work->fade = 4;
    work->camera = 3;
    work->closing = 0;
    D_0064F9C0.unk0 = 3;
    D_0064F9C0.unk4 = 0x2FB;
    D_0064F9C0.unk8 = 0x153;
    D_0064F9C0.unkC = 0x54;
    D_0064F9C0.unk10 = 0xA5;
    D_0064F9C0.unk14 = 0x1E;
    D_0064F9C0.unk1C = 0xFF;
    D_0064F9C0.unk18 = 0xFF;
    D_0064F9C0.unk20 = 0x80;
    D_0064F9C0.unk38 = D_0064F958;
    D_0064F9C0.unk3C = D_0064F9A0;
    D_0064F9C0.unk24 = 0;
    D_0064F9C0.unk28 = 0;
    D_0064F9C0.unk2C = 0;
    D_0064F9C0.unk30 = 0;
    D_0064F9C0.unk34 = 0;
    func_69E290(&D_0064F9C0);
}
