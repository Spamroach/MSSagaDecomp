#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 sceMcInit(void);
extern s32 D_003CABAC;
/* code */
/* Initialises the memory card library and clears the save/load size. */
void MC_Init(void)
{
    sceMcInit();
    D_003CABAC = 0;
}
