#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct NaibuCharaRec { u8 msNo; s8 charge; s16 tp; s16 hp; u16 flags; s32 unk8; } NaibuCharaRec;
extern s32 SentoNaibu_SelectItemTaishoChk(u8 id, u16 itemNo);
/* code */
/* Checks whether a party member can use an item now: 0 = usable on some target, -1 = not. */
s32 SentoNaibu_ItemShiyoChk(u8 id, u16 itemNo)
{
    s32 i;
    s32 status;
    u16 flags;

    if (TekiMikataHantei(id) == 1) {
        if (NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].charge > 0) {
            status = NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].unk8;
            flags = NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].flags;
            if (!(status & 0x10)) {
                if (flags & 4) {
                    return -1;
                }
                for (i = 0; i < 11; i++) {
                    if (SentoNaibu_SelectItemTaishoChk(i, itemNo) == 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return -1;
}
