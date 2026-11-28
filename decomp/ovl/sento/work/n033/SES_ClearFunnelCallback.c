#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef void (*SesModelCallback)(void);
extern SesModelCallback D_005DE788[20];
/* code */
/* Frees a funnel callback slot. */
void SES_ClearFunnelCallback(u8 slot)
{
    D_005DE788[slot] = NULL;
}
