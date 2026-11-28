#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapCokpitEntry { s16 msNo; s8 cokpit; u8 pad3; } FmapCokpitEntry;
extern u8 D_0058DD20[];
extern FmapCokpitEntry D_0058DD30[];
/* code */
/* Returns the cockpit number for a character/MS id: party characters look up the cockpit of their MS. */
s32 FMAP_getCokpitID(s16 id)
{
    s16 key;
    s16 i;

    switch (id) {
    case 0x47F:
        return 4;
    case 0x480:
        return 5;
    }
    if ((u16)(id - 0x453) < 11) {
        key = GLB_DATA->unk1DA8[id - 0x453].unk52[0];
        for (i = 0; D_0058DD30[i].msNo != -1 && D_0058DD30[i].msNo != key; i++) {
        }
        {
            register s32 rank __asm__("$5");
            register s32 base __asm__("$3");
            register s32 cockpit __asm__("$2");

            rank = D_0058DD20[id - 0x453];
            base = D_0058DD30[i].cokpit;
            __asm__ ("" : "+r"(rank), "+r"(base));
            cockpit = base + rank * 2;
            return cockpit;
        }
    }
    if ((u16)(id - 0x45E) < 29) {
        key = GLB_DATA->unk1DA8[id - 0x45E].unk52[0];
        for (i = 0; D_0058DD30[i].msNo != -1 && D_0058DD30[i].msNo != key; i++) {
        }
        {
            register s32 rank __asm__("$5");
            register s32 base __asm__("$3");
            register s32 cockpit __asm__("$2");

            rank = D_0058DD20[id - 0x453];
            base = D_0058DD30[i].cokpit;
            __asm__ ("" : "+r"(rank), "+r"(base));
            cockpit = base + rank * 2;
            __asm__ ("" : "+r"(cockpit));
            return cockpit + 10;
        }
    }
    return (s16)(id - 0x47B);
}
