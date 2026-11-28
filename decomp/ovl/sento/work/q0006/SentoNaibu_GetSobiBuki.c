#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 KogekiKanoBukiChk(u16 itemNo);
/* code */
/* Lists the weapons a unit can attack with (weapon numbers in bukiList, mount positions in posList, 0xFFFF-terminated); returns their number (-1 for a bad id). */
s32 SentoNaibu_GetSobiBuki(u8 id, u16 *bukiList, u16 *posList)
{
    s32 side = TekiMikataHantei(id);
    GlbPartEntry *parts;
    u16 msNo;
    s32 sobi0;
    s32 sobi3;
    s32 sobi4;
    u16 buki;
    s32 count;
    s32 i;

    if (side == 1) {
        msNo = GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0;
        parts = GLB_DATA->unk1DA8[msNo].unk22;
        sobi0 = GLB_DATA->unk1DA8[msNo].unk52[0];
        sobi3 = GLB_DATA->unk1DA8[msNo].unk52[3];
        sobi4 = GLB_DATA->unk1DA8[msNo].unk52[4];
    } else if (side == 2) {
        id -= 6;
        msNo = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id].unk0].unk2;
        parts = GLB_DATA->unk1BAE8[msNo].unk22;
        for (i = 0; i < 6 && parts[i].type != 0xFFFF; i++) {
            bukiList[i] = parts[i].part;
            posList[i] = parts[i].type;
        }
        return i;
    } else {
        return -1;
    }

    if (bukiList == NULL) {
        count = 0;
        for (i = 0; i < 6; i++) {
            if (parts[i].type != 0xFFFF) {
                count++;
            }
        }
        return count;
    }
    count = 0;
    for (i = 0; i < 6 && (buki = parts[i].part) != 0xFFFF; i++) {
        if (buki >= 0x19C && buki < 0x1BE) {
            if (KogekiKanoBukiChk(parts[i].part) != 0) {
                bukiList[count] = buki;
                posList[count] = parts[i].type;
                count++;
            } else if (parts[i].type == 3) {
                if (sobi3 != 0xFFFF) {
                    buki = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[sobi3].unk20].unkE;
                    if (buki != 0xFFFF && ComonNaibu_NaizoKakutoChk(buki) == 0) {
                        bukiList[count] = buki;
                        posList[count] = parts[i].type;
                        count++;
                    }
                }
            } else if (parts[i].type == 4) {
                if (sobi4 != 0xFFFF) {
                    buki = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[sobi4].unk20].unkE;
                    if (buki != 0xFFFF && ComonNaibu_NaizoKakutoChk(buki) == 0) {
                        bukiList[count] = buki;
                        posList[count] = parts[i].type;
                        count++;
                    }
                }
            }
        } else if (ComonNaibu_NaizoKakutoChk(parts[i].part) == 0) {
            bukiList[count] = buki;
            posList[count] = parts[i].type;
            count++;
        } else if (side != 1 || ComonNaibu_NackleSobiChk(&GLB_DATA->unk1DA8[msNo]) >= 0) {
            bukiList[count] = buki;
            posList[count] = parts[i].type;
            count++;
        }
    }

    if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[sobi0].unk20].unkE != 0xFFFF) {
        buki = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[sobi0].unk20].unkE;
        side = 0; /* reused as the 'already listed' flag */
        for (i = 0; i < 6; i++) {
            if (buki == parts[i].part) {
                side = 1;
                break;
            }
        }
        if (!side) {
            bukiList[count] = buki;
            posList[count] = 5;
            count++;
        }
    }
    if (count < 7) {
        ((s16 *)bukiList)[count] = -1;
    }
    return count;
}
