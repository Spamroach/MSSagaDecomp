#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesEnshutsuEntry { u8 unk0; u8 unit; u8 target; u8 unk3; u16 kind; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s16 unk10; u8 unk12; u8 pad13; s32 unk14; s16 unk18; u8 charge; u8 pad1B; s32 unk1C; s32 unk20; u32 unk24; } SesEnshutsuEntry;
extern u16 D_005DFD10[];
extern SesEnshutsuEntry D_005DFD28[];
/* code */
/* Builds the victory-scene play list: a win-pose entry for every party unit still alive. */
void SES_WinningEnshutsuDataMake(void)
{
    u16 *header;
    SesEnshutsuEntry *entry;
    u8 count;
    u8 i;

    header = D_005DFD10;
    entry = D_005DFD28;
    count = 0;
    *header++ = 0;
    for (i = 0; i < 3; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF && Naibu_GetNowHp(i) > 0) {
            entry->unit = i;
            entry->target = i;
            count++;
            entry->unk0 = 0;
            entry->unk3 = 0;
            entry->unk6 = 0;
            entry->unk8 = 0;
            entry->unkC = 0;
            entry->unk10 = 0;
            entry->unk12 = 0;
            entry->unk14 = 0;
            entry->unk18 = 0;
            entry->charge = 0;
            entry->unk1C = 0;
            entry->unk20 = 0;
            entry->unk24 = 0;
            entry->kind = 0x1C;
            entry++;
        }
    }
    *header++ = count;
    *header = 0xFFFF;
}
