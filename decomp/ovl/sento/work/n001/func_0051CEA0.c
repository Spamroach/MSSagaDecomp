#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoMainWork { u8 state; u8 unk1; u8 unk2; u8 result; u8 unk4; u8 pad5; u8 unk6; u8 unk7; s8 unk8; s8 unk9; u8 padA[2]; u16 unkC[3]; u16 unk12[3]; s32 unk18; s32 unk1C; s32 unk20; s16 unk24[5]; s16 unk2E[5]; s16 turn; s8 unk3A[4]; s8 unk3E; s8 unk3F; u8 unk40; u8 pad41[0x1F]; } SentoMainWork;
typedef struct SentoComd { u8 unk0; u8 unk1[0xC]; u8 unkD; u16 unkE; u16 unk10; } SentoComd;
extern SentoComd comd[];
extern u8 sentoItemCnt[][0x3D7];
/* code */
/* Takes the items the acting characters chose (1 or 2 of them) out of the battle item counts. */
void func_0051CEA0(SentoMainWork *work, s8 num)
{
    s32 itemNo[2];
    s8 chara;
    s8 chara2;

    if (num == 1) {
        chara = work->unk3A[work->unk8 - 1];
        if (comd[chara].unkD == 4) {
            itemNo[0] = comd[chara].unkE;
            sentoItemCnt[num][itemNo[0]] = sentoItemCnt[chara][itemNo[0]] - 1;
        }
    } else if (num == 2) {
        chara = work->unk3A[work->unk8 - 2];
        chara2 = work->unk3A[work->unk8 - 1];
        if (comd[chara].unkD == 4) {
            itemNo[0] = comd[chara].unkE;
            sentoItemCnt[num][itemNo[0]] = sentoItemCnt[chara][itemNo[0]] - 1;
        }
        if (comd[chara2].unkD == 4) {
            itemNo[1] = comd[chara2].unkE;
            sentoItemCnt[num][itemNo[1]] = sentoItemCnt[chara2][itemNo[1]] - 1;
        }
    }
}
