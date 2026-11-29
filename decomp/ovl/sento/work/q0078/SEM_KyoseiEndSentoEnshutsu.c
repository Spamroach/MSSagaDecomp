#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005ED160;
extern Task *D_005ED164;
extern void SEB_KyoseiEndBg(void);
extern void SEC_KyoseiEndCamera(void);
/* code */
/* Forcibly ends the battle cut-in: background, camera, control task and its child task. */
void SEM_KyoseiEndSentoEnshutsu(void)
{
    SEB_KyoseiEndBg();
    SEC_KyoseiEndCamera();
    SYS_DelTask(D_005ED160);
    D_005ED160 = NULL;
    if (D_005ED164 != NULL) {
        SYS_DelTask(D_005ED164);
        D_005ED164 = NULL;
    }
}
