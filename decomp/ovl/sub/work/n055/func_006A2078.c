#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unk1; s16 unk2; s16 fade; u8 pad6[2]; s32 unk8; s32 unkC; s32 unk10; u32 lastVsync; } Sub6A2358Work;
extern Task *D_006C6C34;
extern void func_006A22B8(s32 enemyNo, s32 arg1);
/* code */
/* Opens the enemy data window for one enemy (TEKIDATA_Start). */
void func_006A2078(u32 enemyNo)
{
    if (enemyNo >= 0x10E) {
        PS2_SysError2("tekidata:enemyNo error [%d] (TEKIDATA_Start)\n", enemyNo);
    }
    func_006A22B8(enemyNo, 0x60);
    ((Sub6A2358Work *)D_006C6C34->state)->unk1 = 0;
}
