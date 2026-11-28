#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct NaibuTekiRec { u16 id; s16 tp; s32 hp; s8 charge; u8 pad9; u16 flags; s32 unkC; } NaibuTekiRec;
/* code */
/* Checks whether an item can be used on a target: 0 = valid target, -1 = not. */
s32 SentoNaibu_SelectItemTaishoChk(u8 id, u16 itemNo)
{
    s32 side;

    side = TekiMikataHantei(id);
    if (side < 0) {
        return -1;
    }
    switch (itemNo) {
    case 0x354 ... 0x372:
        return 0;
    case 0x374:
        return GLB_DATA->unk12F5E ? -1 : 0;
    case 0x373:
        if (side != 2) {
            return -1;
        }
        id -= 6;
        return (NAIBU_DATA->teki[id].unkC & 0x40) ? -1 : 0;
    }
    return -1;
}
