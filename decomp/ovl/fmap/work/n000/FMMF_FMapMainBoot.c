#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern Task *CMMV_taskcmain;
extern void CMMF_CMapMainBoot(s32 arg);
/* code */
/* Starts the field map: boots the common map main task unless it is already running. */
void FMMF_FMapMainBoot(void)
{
    if (CMMV_taskcmain == NULL) {
        CMMF_CMapMainBoot(0);
    }
}
