#include "common.h"
#include "game_decls.h"
/* decls */
/* The five ADX preload slots (id, read id, state) seen as plain words: this code indexes them flat. */
typedef struct SndDrvSlotWords { u16 word[15]; } SndDrvSlotWords;
extern s32 SNDDRVN_GetPlayFml(u16 id);
/* code */
/* Reserves a free ADX preload slot (id, handle, state triples) for streamed SE id; 1 on success. */
s32 SNDDRV_ReadAdxData(u16 id)
{
    s32 family;
    s32 i;

    family = SNDDRVN_GetPlayFml(id);
    if (family != 0) {
        if (family == 2) {
            return -1;
        }
        if (family == 1) {
            for (i = 0; i < 5; i++) {
                if (((SndDrvSlotWords *)D_00442D48)->word[i * 3 + 2] == 0) {
                    ((SndDrvSlotWords *)D_00442D48)->word[i * 3] = id;
                    ((SndDrvSlotWords *)D_00442D48)->word[i * 3 + 1] = 0xFFFF;
                    ((SndDrvSlotWords *)D_00442D48)->word[i * 3 + 2] = 1;
                    return 1;
                }
            }
        }
    }
    return -1;
}
