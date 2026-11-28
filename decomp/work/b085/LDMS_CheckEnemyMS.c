#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdmsCharaRec { u8 msNo; u8 pad1[3]; s32 unk4; s32 unk8; } LdmsCharaRec;
typedef struct LdmsMsRec { u16 modelId; u8 pad2[2]; s32 unk4; u8 pad8[0x40]; } LdmsMsRec;
typedef struct LdmsUnitRec { u16 unk0; u16 modelId; s32 unk4; u8 pad8[0x74]; } LdmsUnitRec;
typedef struct LdmsEnemyRec { s32 unk0; u8 pad4[0x36]; u16 modelId; u8 pad3C[4]; u16 unk40; u16 unk42; u16 unk44; u8 pad46[0x1E]; } LdmsEnemyRec;
typedef struct GameFixedData { s32 unk0; u8 pad4[0xB85]; u8 unkB89[6]; u8 padB8F; LdmsCharaRec chara[8]; u8 padBF0[8]; LdmsMsRec ms[45]; u8 pad18A0[0x558]; LdmsUnitRec unit[20]; u8 pad27A8[0x19340]; LdmsEnemyRec enemy[1]; } GameFixedData;
#define GAME_FIXED_DATA ((GameFixedData *)0x01FDD000)
extern u8 D_002874D8[];
/* code */
/* Returns 0 if enemy `no` has all three slots set, otherwise 1 or 2 depending on its model's flag byte. */
s32 LDMS_CheckEnemyMS(u16 no)
{
    LdmsEnemyRec *enemy = &GAME_FIXED_DATA->enemy[no];

    if (enemy->unk44 != 0xFFFF && enemy->unk42 != 0xFFFF && enemy->unk40 != 0xFFFF) {
        return 0;
    }
    return D_002874D8[enemy->modelId - 0x10C] == 0xFF ? 2 : 1;
}
