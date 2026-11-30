#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00573BC8(void);
/* code */
/* Installs the weapon locus (trail) display callback on a unit's model. */
void SEF_SetWeaponLocasDispCB(u8 unit)
{
    SES_SetModelCallback(unit, func_00573BC8);
}
