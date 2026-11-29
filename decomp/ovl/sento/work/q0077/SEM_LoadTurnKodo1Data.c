#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SemTurnKodoWork { u8 loading; u8 dataNum; } SemTurnKodoWork;
extern SemTurnKodoWork D_005ED170;
/* code */
/* Converts the presentation data of the first action of the turn and starts loading its files when it needs any. */
void SEM_LoadTurnKodo1Data(void)
{
    s32 result;

    D_005ED170.loading = 0;
    SEC_ClearRgstCamera();
    D_005ED170.dataNum = SES_EnshutsuSaiseDataCnv();
    result = SES_EnshutsuDataAnalysis(0);
    if (result == 1) {
        SES_EnshutsuSaiseDataLoadTaskStart(0);
        D_005ED170.loading = result;
    }
}
