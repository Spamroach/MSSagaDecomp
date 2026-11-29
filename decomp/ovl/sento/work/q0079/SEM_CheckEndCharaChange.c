#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SemCharaChangeWork { u8 state; u8 id; u8 koeiNo; } SemCharaChangeWork;
extern SemCharaChangeWork D_005ED168;
/* code */
/* Returns 1 (and resets the request) once the unit swap cut-in has finished. */
s32 SEM_CheckEndCharaChange(void)
{
    if (D_005ED168.state == 3) {
        D_005ED168.state = 0;
        return 1;
    }
    return 0;
}
