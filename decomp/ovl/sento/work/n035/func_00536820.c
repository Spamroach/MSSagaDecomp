#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesSlot { u8 unk0; u8 pad1; u16 unk2; f32 unk4; } SesSlot;
extern SesSlot D_005DD900[10];
/* code */
/* Takes the first free slot of the 10-entry table and stores an id and a value (as float) in it. */
void func_00536820(u16 id, u16 value)
{
    SesSlot *slot = D_005DD900;
    s32 i;

    for (i = 0; i < 10; i++, slot++) {
        if (!(slot->unk0 & 1)) {
            slot->unk0 |= 1;
            slot->unk2 = id;
            slot->unk4 = value;
            break;
        }
    }
}
