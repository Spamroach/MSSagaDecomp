#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntZeneiWinChara { u8 state; char name[14]; u8 unkF; u8 charaNo; u8 pad11; s16 prim; s16 unk14; s16 nowCharge; s16 maxCharge; s16 nowHp; s16 maxHp; s16 nowTp; s16 maxTp; s16 unk22; s16 unk24; s16 unk26; s16 unk28; s16 unk2A; s16 unk2C; s16 unk2E; s16 unk30; s16 unk32; s16 unk34; s16 unk36; u8 pad38[6]; s8 charaStatus[4]; s8 msStatus[6]; u8 unk48; u8 pad49[3]; f32 x; f32 y; } SntZeneiWinChara;
typedef struct SntZeneiWinKoei { char name[14]; s8 charaNo; u8 padF; s16 prim; s16 nowHp; s16 maxHp; s16 nowTp; s16 maxTp; s16 nowCharge; s16 maxCharge; s8 charaStatus[4]; s8 msStatus[6]; f32 x; f32 y; } SntZeneiWinKoei;
typedef struct SntZeneiWinWork { u8 state; s8 unk1; u8 pad2[2]; s32 suspend; s16 kotaiId; s16 num; s16 unkC; s16 unkE; s16 unk10; u8 pad12[2]; SntZeneiWinChara chara[3]; SntZeneiWinKoei koei; s32 unk140; } SntZeneiWinWork;
extern u8 D_005C8CC8[];
extern u8 D_005C8DE0[];
extern u8 D_005C8E70[];
extern u8 D_005C9038[];
extern u8 D_005C9228[];
/* code */
/* Sets up the four vanguard panel windows and their face textures. */
void func_00587D90(void)
{
    SntZeneiWinWork *work = (SntZeneiWinWork *)D_00602874->state;
    WinDrawInitParam init;
    B3d2DDrawPrim *prim;
    s32 i;

    for (i = 0; i < 4; i++) {
        init.unk0 = work->unk140;
        init.unk4 = 0x417 + i * 0x35;
        init.unk8 = 0xA6;
        init.unkC = 0x52;
        init.unk10 = 0x35;
        init.unk14 = D_005C9228;
        init.unk18 = (s32)D_005C8CC8;
        init.unk1C = D_005C8DE0;
        init.unk20 = (s32)D_005C8E70;
        init.unk24 = (s32)D_005C9038;
        init.unk28 = 0;
        WIN_DrawInit(&init);
        prim = B3D_Get2DDrawPrim(init.unk4 + 0xC);
        if (GLB_DATA->unkB89[i] == 0xFF) {
            prim->unk28 = -1;
        } else {
            prim->unk28 = win_texHList[GLB_DATA->unkB89[i]];
        }
    }
}
