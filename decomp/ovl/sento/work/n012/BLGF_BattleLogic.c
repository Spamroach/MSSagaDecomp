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
extern void func_00528A40(void);
extern void func_00527EA8(SentoComd *cmd, s8 *tekiKodo);
/* code */
/* Runs the battle logic for a command (normal mode) in a temporary FIFO work area; returns its result byte. */
u8 BLGF_BattleLogic(SentoComd *cmd, s8 *tekiKodo)
{
    s32 handle;
    u8 result;

    handle = FIFO_GetMemory(0xD804, 0x8678);
    FIFO_LockMemory(handle);
    BLGV_man = FIFO_GetAddress(handle);
    memset(BLGV_man, 0, 0x8678);
    BLGV_man->unk8C = 0;
    func_00525598();
    func_00525BD0();
    func_00527268();
    func_00528A40();
    func_00527EA8(cmd, tekiKodo);
    result = BLGV_man->unk3;
    FIFO_UnLockMemory(handle);
    FIFO_FreeMemory(handle);
    return result;
}
