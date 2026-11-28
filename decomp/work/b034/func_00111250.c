#include "common.h"
#include "game_decls.h"
/* decls */
extern u16 sndFileTbl[];
/* code */
/* Starts the disc read of every ADX sound effect slot waiting to load (state 1 -> 2). */
void func_00111250(void)
{
    s32 i;
    s32 readId;

    for (i = 0; i < 5; i++) {
        if (D_00442D48[i].unk4 == 1) {
            readId = _DISC_RegistReadFile(sndFileTbl[D_00442D48[i].unk0], 4, 0xFFFFFFFF);
            if (readId >= 0) {
                D_00442D48[i].unk2 = readId;
                D_00442D48[i].unk4 = 2;
            }
        }
    }
}
