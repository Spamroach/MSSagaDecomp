#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndDrvSlot { u16 unk0; u16 unk2; u16 unk4; } SndDrvSlot;
extern SndDrvSlot D_00442D48[5];
extern s32 DISC_ReadEndChk(s32 readId);
/* code */
/* Marks sound slots whose disc read (state 2) has finished as loaded (state 3). */
void func_001112F8(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_00442D48[i].unk4 == 2 && DISC_ReadEndChk((s8)D_00442D48[i].unk2)) {
            D_00442D48[i].unk2 = 0xFFFF;
            D_00442D48[i].unk4 = 3;
        }
    }
}
