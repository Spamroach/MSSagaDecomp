#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoComd { u8 unk0; u8 unk1[0xC]; u8 unkD; u16 unkE; u16 unk10; } SentoComd;
typedef struct BlgManager { u8 pad0[3]; u8 unk3; u8 pad4[0x88]; u8 unk8C; u8 pad8D[0x85EB]; } BlgManager;
extern BlgManager *BLGV_man;
extern void func_00525598(void);
extern void func_00525BD0(void);
extern void func_00527268(void);
extern void func_005282A0(SentoComd *cmd);
extern void func_00528E98(void);
extern void func_00527EA8(SentoComd *cmd, s8 *tekiKodo);
/* code */
/* Runs the battle logic in the second mode (for the player's commands) in a temporary FIFO work area. */
void BLGF_BattleLogic2(SentoComd *cmd)
{
    s32 handle;

    handle = FIFO_GetMemory(0xD804, 0x8678);
    FIFO_LockMemory(handle);
    BLGV_man = FIFO_GetAddress(handle);
    memset(BLGV_man, 0, 0x8678);
    BLGV_man->unk8C = 1;
    func_00525598();
    func_00525BD0();
    func_00527268();
    func_005282A0(cmd);
    func_00528E98();
    func_00527EA8(&cmd[6], NULL);
    FIFO_UnLockMemory(handle);
    FIFO_FreeMemory(handle);
}
