#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntZeneiWinChara { u8 state; char name[14]; u8 unkF; u8 charaNo; u8 pad11; s16 prim; s16 unk14; s16 nowCharge; s16 maxCharge; s16 nowHp; s16 maxHp; s16 nowTp; s16 maxTp; s16 unk22; s16 unk24; s16 unk26; s16 unk28; s16 unk2A; s16 unk2C; s16 unk2E; s16 unk30; s16 unk32; s16 unk34; s16 unk36; u8 pad38[6]; s8 charaStatus[4]; s8 msStatus[6]; u8 unk48; u8 pad49[3]; f32 x; f32 y; } SntZeneiWinChara;
typedef struct SntZeneiWinKoei { char name[14]; s8 charaNo; u8 padF; s16 prim; s16 nowHp; s16 maxHp; s16 nowTp; s16 maxTp; s16 nowCharge; s16 maxCharge; s8 charaStatus[4]; s8 msStatus[6]; f32 x; f32 y; } SntZeneiWinKoei;
typedef struct SntZeneiWinWork { u8 state; s8 unk1; u8 pad2[2]; s32 suspend; s16 kotaiId; s16 num; s16 unkC; s16 unkE; s16 unk10; u8 pad12[2]; SntZeneiWinChara chara[3]; SntZeneiWinKoei koei; s32 unk140; } SntZeneiWinWork;
extern void func_00587D90(void);
extern void func_00587FD8(SntZeneiWinWork *work);
extern void func_00589610(void);
/* code */
/* Vanguard window task: sets up the panels once, fades in/out, ends when every member panel has closed. */
void func_00587ED0(Task *task)
{
    SntZeneiWinWork *work = (SntZeneiWinWork *)task->state;
    s32 i;

    if (work->state == 0) {
        func_00587D90();
        work->state = 1;
    }
    if (work->suspend == 1) {
        if (work->unk10 > 0) {
            work->unk10--;
        }
    } else {
        if (work->unk10 < 4) {
            work->unk10++;
        }
        work->unkE = (work->unkE + 1) & 0x3F;
    }
    for (i = work->num - 1; i >= 0 && work->chara[i].state == 4; i--) {
    }
    if (i == -1) {
        func_00589610();
        SYS_DelTask(task);
        return;
    }
    func_00587FD8(work);
}
