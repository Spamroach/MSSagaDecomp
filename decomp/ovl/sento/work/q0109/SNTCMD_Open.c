#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntCmdWork { u8 state; u8 id; u8 unk2; u8 unk3; u8 unk4; u8 unk5; u8 unk6; u8 unk7; u8 unk8; u8 unk9; u8 padA[2]; s32 suspend; s32 disp; s32 cmdOk[8]; s16 unk34; u8 pad36[2]; s32 result; s32 unk3C; s32 unk40; } SntCmdWork;
extern Task *D_00602858[3];
extern void func_00582918(Task *task);
/* code */
/* Opens (or reopens) the battle command menu task of a party unit and fills its command availability. */
void SNTCMD_Open(s32 id)
{
    Task **slot = &D_00602858[id];
    Task *task;
    SntCmdWork *work;

    if (*slot != NULL) {
        work = (SntCmdWork *)(*slot)->state;
        work->state = 1;
        work->result = -1;
        return;
    }
    task = SYS_RgstTask(func_00582918, 0x44, 0xFE);
    *slot = task;
    work = (SntCmdWork *)task->state;
    work->state = 0;
    if (GLB_DATA->unk22577 == 0) {
        work->unk2 = 0;
        work->unk3 = 0;
    } else {
        work->unk2 = GLB_DATA->unk22C7F[GLB_DATA->unkB89[id]][0];
        work->unk3 = GLB_DATA->unk22C7F[GLB_DATA->unkB89[id]][1];
    }
    work->id = id;
    work->unk5 = work->unk2 * 7;
    work->unk6 = 0;
    work->unk8 = 0;
    work->unk7 = 4;
    work->disp = 1;
    work->result = -1;
    work->suspend = 0;
    work->unk9 = 0;
    work->unk34 = id * 25 + 0x362;
    work->cmdOk[0] = SentoNaibu_KogekiCmdChk(id);
    work->cmdOk[1] = SentoNaibu_ChargeCmdChk(id);
    work->cmdOk[2] = SentoNaibu_TechCmdChk(id);
    work->cmdOk[3] = SentoNaibu_ItemCmdChk(id);
    work->cmdOk[4] = SentoNaibu_BogyoCmdChk(id);
    work->cmdOk[5] = SentoNaibu_TameruCmdChk(id);
    work->cmdOk[6] = SentoNaibu_KotaiCmdChk(id);
    work->cmdOk[7] = ((s32 (*)(u8))SentoNaibu_NigeruCmdChk)(id);
    work->unk3C = 3;
}
