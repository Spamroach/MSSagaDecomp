#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
extern s32 ConfigWindowGetStat(void);
extern s32 ConfigWindowGetCursorPos(void);
extern void INFOW_ChangeMessage(s32 msgNo, s32 *args);
extern void func_00682C18(SubMainWork *work);
/* code */
/* Sub-screen state 8 (config): shows the help text of the option under the cursor and returns to the command state when the config window has closed. */
s32 func_00680C50(SubMainWork *work)
{
    if (work->unk2 == 0) {
        if (ConfigWindowGetStat() == 0) {
            func_00682C18(work);
            work->unk2 = 0;
            work->unk0 = 2;
            return 0;
        }
        INFOW_ChangeMessage(ConfigWindowGetCursorPos() + 0x10, 0);
    }
    return 1;
}
