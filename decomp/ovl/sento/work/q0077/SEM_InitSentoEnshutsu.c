#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void SEC_InitCamera(void);
extern Task *D_005ED160;
extern Task *D_005ED164;
/* code */
/* Sets up the battle presentation: background of the current battle field, cameras, no presentation tasks yet. */
void SEM_InitSentoEnshutsu(void)
{
    SEB_InitBg(GLB_DATA->unk12F52);
    SEC_InitCamera();
    D_005ED160 = NULL;
    D_005ED164 = NULL;
}
