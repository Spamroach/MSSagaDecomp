#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_GetSobiBuki(u8 id, u16 *items, u16 *kinds);
/* code */
/* Checks whether unit id's equipped weapons/parts allow technique techNo: 0 = usable, -1 = not usable. */
s32 func_005203F8(u8 id, u16 techNo)
{
    u16 items[8];
    u16 kinds[8];
    GlbRec1DA8 *ms;
    GlbRec1BAE8 *teki;
    GlbPartEntry *part;
    GlbRecBFA8 *info;
    u16 msKind;
    u16 infoA;
    u16 infoB;
    s32 side;
    s32 count;
    s32 found;
    s32 i;
    u8 type;
    GlbData *glb;

    if (techNo >= 0x6F) {
        for (;;) {
        }
    }
    side = TekiMikataHantei(id);
    if (side == 1) {
        ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0];
        count = SentoNaibu_GetSobiBuki(id, items, kinds);
        part = ms->unk22;
    } else if (side == 2) {
        msKind = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2;
        count = SentoNaibu_GetSobiBuki(id, items, kinds);
        teki = &GLB_DATA->unk1BAE8[msKind];
        part = teki->unk22;
    } else {
        return -1;
    }

    glb = GLB_DATA;
    switch (glb->unk12024[techNo].unk19) {
    case 0:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unkE == 0 && (info->unkF == 1 || info->unkF == 2)) {
                return 0;
            }
        }
        break;
    case 1:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unkE == 0) {
                if (info->unkF == 1) {
                    return 0;
                }
                if (info->unkF == 3) {
                    return 0;
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unk0 < 4) {
                type = info->unkF;
                if ((type >= 5 && type <= 0x1A) || (type >= 0x1F && type <= 0x22) || type == 0x24) {
                    return 0;
                }
            }
        }
        break;
    case 3:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unk0 < 5) {
                type = info->unkF;
                if ((type >= 5 && type <= 0x1A) || (type >= 0x1F && type <= 0x22) || type == 0x24) {
                    return 0;
                }
            }
        }
        break;
    case 4:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unk0 < 6) {
                type = info->unkF;
                if ((type >= 5 && type <= 0x1A) || (type >= 0x1F && type <= 0x22) || type == 0x24) {
                    return 0;
                }
            }
        }
        break;
    case 5:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            type = info->unkF;
            if ((type >= 5 && type <= 0x1A) || (type >= 0x1F && type <= 0x22) || type == 0x24) {
                return 0;
            }
        }
        break;
    case 6:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unk0 < 4 && (u32)(info->unkF - 5) < 0xC) {
                return 0;
            }
        }
        break;
    case 7:
        found = 0;
        for (i = 0; i < 6; i++) {
            if (part[i].type == 0xFFFF) {
                continue;
            }
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[i].part].unk20];
            if (part[i].type == 3 && (info->unkF == 0x1E || part[i].part == 0x1BD)) {
                if (found) {
                    return 0;
                }
                found = 1;
            }
            if (part[i].type == 4 && (u32)(part[i].part - 0x19C) < 0x22) {
                if (found) {
                    return 0;
                }
                found = 1;
            }
        }
        break;
    case 8:
        if (side == 1) {
            infoB = glb->unk22FC[ms->unk52[4]].unk20;
            infoA = glb->unk22FC[ms->unk52[3]].unk20;
        } else if (LDMS_CheckEnemyMS(msKind) == 0) {
            infoB = glb->unk22FC[teki->unk3A[4]].unk20;
            infoA = glb->unk22FC[teki->unk3A[3]].unk20;
        } else {
            return 0;
        }
        for (i = 0; i < count; i++) {
            if (kinds[i] >= 3 && kinds[i] <= 4
                && (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20].unk10 & 1)) {
                return -1;
            }
        }
        if (GLB_DATA->unkF6A8[infoB].unk10 & 0x40000000) {
            return -1;
        }
        return (GLB_DATA->unkF6A8[infoA].unk10 & 0x40000000) ? -1 : 0;
    case 9:
        found = 0;
        for (i = 0; i < count; i++) {
            if (kinds[i] >= 3 && kinds[i] <= 4) {
                info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
                type = info->unkF;
                if ((type >= 0x11 && type <= 0x18) || (type >= 0x1F && type <= 0x22)) {
                    if (found) {
                        return 0;
                    }
                    found = 1;
                }
            }
        }
        break;
    case 10:
        found = 0;
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if ((u32)(info->unkF - 5) < 0xC) {
                if (found) {
                    return 0;
                }
                found = 1;
            }
        }
        break;
    case 11:
        found = 0;
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            type = info->unkF;
            if ((type >= 0x11 && type <= 0x18) || (type >= 0x1F && type <= 0x22)) {
                if (found == 2) {
                    return 0;
                } else if (found == 1) {
                    found = 2;
                } else {
                    found = 1;
                }
            }
        }
        break;
    case 12:
        found = 0;
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            type = info->unkF;
            if ((type >= 5 && type <= 0x1A) || (type >= 0x1F && type <= 0x22) || type == 0x24) {
                if (found == 3) {
                    return 0;
                } else if (found == 2) {
                    found = 3;
                } else if (found == 1) {
                    found = 2;
                } else {
                    found = 1;
                }
            }
        }
        break;
    case 13:
        found = 0;
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unk4 != 0) {
                if (found == 3) {
                    return 0;
                } else if (found == 2) {
                    found = 3;
                } else if (found == 1) {
                    found = 2;
                } else {
                    found = 1;
                }
            }
        }
        break;
    case 18:
        for (i = 0; i < count; i++) {
            if (kinds[i] == 0) {
                return 0;
            }
        }
        break;
    case 19:
        for (i = 0; i < count; i++) {
            if (ComonNaibu_NaizoKakutoChk(items[i]) != 0) {
                info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
                if (info->unkF == 0) {
                    return 0;
                }
                if (info->unkF == 4) {
                    return 0;
                }
            }
        }
        break;
    case 0xFF:
        return 0;
    default:
        return -1;
    }
    return -1;
}
