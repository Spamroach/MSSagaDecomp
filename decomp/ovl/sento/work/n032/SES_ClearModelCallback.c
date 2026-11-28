#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef void (*SesModelCallback)(void);
extern SesModelCallback D_005DE418[][20];
/* code */
/* Removes callback `index` from battle model `slot`. */
void SES_ClearModelCallback(u8 slot, u8 index)
{
    D_005DE418[slot][index] = 0;
}
