#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_6984E0(s32 no, s32 flag1, s32 flag2, s32 flag4, s32 flag8);
/* code */
s32 func_0056F3C0(s16 character)
{
    u8 list[16], flags[16];
    register s32 shifted __asm__("$4");
    register s32 flag1 __asm__("$5");
    register s32 flag2 __asm__("$6");
    register s32 flag4 __asm__("$7");
    register s32 flag8 __asm__("$8");

    /* Sign-extend the character number after setting the four guest flags. */
    shifted = (u32)character << 16;
    __asm__ volatile ("" : : : "memory");
    flag2 = 0;
    flag4 = 0;
    flag8 = 0;
    flag1 = 1;
    __asm__ volatile ("" : "+r"(shifted) : "r"(flag1));
    func_6984E0(shifted >> 16, flag1, flag2, flag4, flag8);
    return TownNaibu_MakeGuestAddList(list, flags);
}
