#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 func_0011FF10(void *atomic, s32 blend);
/* code */
/* Atomic iterator callback: applies the byte value in *value via func_0011FF10. */
void *func_00120AC8(void *atomic, u8 *value)
{
    func_0011FF10(atomic, *value);
    return atomic;
}
