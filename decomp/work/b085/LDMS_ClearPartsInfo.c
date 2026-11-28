#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdmsSlot {
    u8 unk0;
    u8 unk1;
    u16 unk2[3][16];
    u8 unk62[16];
    s8 unk72[16];
    u16 unk82[3][16];
    u8 unkE2[16];
    s16 unkF2[16];
    s8 unk112[16];
} LdmsSlot;
extern u8 D_004EF788[3];
extern LdmsSlot D_004EF790[3];
/* code */
/* Resets the parts table of loader slot `no` (1-based) to empty. */
void LDMS_ClearPartsInfo(u8 no)
{
    u8 slot = no - 1;
    LdmsSlot *info;
    s32 i;

    D_004EF788[slot] = 0;
    info = &D_004EF790[slot];
    for (i = 0; i < 16; i++) {
        if (info->unk2[0][i] != 0xFFFF) {
            info->unk2[0][i] = 0xFFFF;
            info->unk62[i] = 0;
            info->unk72[i] = -1;
            info->unk82[0][i] = 0xFFFF;
            info->unkE2[i] = 0;
            info->unk112[i] = -1;
            info->unkF2[i] = -1;
            info->unk1 = 0xFF;
        }
    }
}
