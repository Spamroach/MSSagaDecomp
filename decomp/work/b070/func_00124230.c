#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[4]; u16 numAS; u16 numSJ; u8 pad8[0x18]; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { u16 fileId; s16 readId; u8 id; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfSystem { FsfFontSlot slots[2]; FsfFontSlot *curSlot; u8 pad1C[0x30]; u8 curFont; u8 pad4D[0x8F]; s32 camera; u8 padE0[4]; s32 primId; s32 primNum; s32 primBusy; } FsfSystem;
extern FsfSystem D_004431C8;
extern s32 func_00125F48(void);
/* code */
/* Allocates the next font primitive id, or returns -1 if none are free. */
s32 func_00124230(void)
{
    FsfSystem *sys = &D_004431C8;
    s32 id;

    if (sys->primNum - sys->primId < sys->primBusy) {
        return -1;
    }
    if (func_00125F48() < 0) {
        return -1;
    }
    id = sys->primId + sys->primBusy;
    sys->primBusy++;
    return id;
}
