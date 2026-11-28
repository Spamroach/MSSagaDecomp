#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns 1 when the character of MS number msNo has a part of kind 1 (class 5-16) equipped. */
s32 FMAP_chkShagewki(s16 msNo)
{
    GlbRec1DA8 *unit;
    s16 charaNo;
    s16 i;

    if ((u16)(msNo - 0x44C) < 6) {
        charaNo = msNo - 0x44C;
    } else if ((u16)(msNo - 0x446) < 6) {
        charaNo = msNo - 0x446;
    } else if (msNo >= 0x401 && msNo < 0x40C) {
        charaNo = msNo - 0x3FB;
    } else if (msNo >= 0x40C && msNo < 0x417) {
        charaNo = msNo - 0x406;
    } else if (msNo >= 0x41A && msNo < 0x447) {
        charaNo = msNo - 0x400;
    } else if (msNo >= 0x2EE && msNo < 0x3FD) {
        charaNo = msNo - 0x2A7;
    }
    if (charaNo < 0x47) {
        if (charaNo < 0x1A) {
            if (charaNo < 6) {
                unit = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[charaNo]].unk0];
            } else if (charaNo < 0x1A) {
                unit = &GLB_DATA->unk1DA8[charaNo - 6];
            }
            for (i = 0; i < 6; i++) {
                if (unit->unk22[i].type != 0xFFFF) {
                    GlbEquipInfo *equip = &GLB_FIXED->equip[GLB_ITEM(unit->unk22[i].part)->infoNo];

                    if (equip->unkE == 1) {
                        switch (equip->unkF) {
                        case 5 ... 16:
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
