#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_00104CF0(s32 mode);
/* code */
/* Aborts the end-of-scene effect. */
void EDEF_EndEffectBreak(void)
{
    func_00104CF0(1);
}
