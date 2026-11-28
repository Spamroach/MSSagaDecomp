#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct GlbPartEntry { u16 type; u16 part; } GlbPartEntry;
typedef struct GlbRec1DA8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u8 unk20; u8 unk21; GlbPartEntry unk22[6]; GlbPartEntry unk3A[6]; u16 unk52[10]; u8 unk66[11]; u8 pad71[3]; s32 unk74; s32 unk78; } GlbRec1DA8;
extern void func_0051BCD8(GlbRec1DA8 **ms, s32 idx);
extern s32 ComonNaibu_NaizoKakutoChk(u16 itemNo);
extern s32 ComonNaibu_NackleSobiChk(GlbRec1DA8 *unit);
typedef struct GlbRecBFA8 { u8 unk0; u8 pad1; u16 unk2; u8 unk4; u8 unk5; u8 unk6; u8 unk7; u16 unk8; u16 unkA; u16 unkC; u8 unkE; u8 unkF; s32 unk10; u8 unk14; u8 pad15; u16 unk16; u16 unk18; u8 unk1A; u8 unk1B; u8 unk1C; u8 pad1D[3]; } GlbRecBFA8;
typedef struct GlbRec12024 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; u8 unk22; } GlbRec12024;
typedef struct GlbRecBC94 { u8 unk0; u8 unk1; u8 unk2; u8 unk3[2]; u8 unk5; } GlbRecBC94;
typedef struct GlbRec1BAE8 { u8 unk0; u8 pad1[0x12]; u8 unk13; s32 unk14; u16 unk18[4]; u16 unk20; GlbPartEntry unk22[6]; u16 unk3A[10]; u8 unk4E[11]; u8 pad59[3]; s32 unk5C; s32 unk60; } GlbRec1BAE8;
typedef struct GlbRec144C8 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 padF; u16 unk10[6]; u16 unk1C[28]; u16 unk54[14]; } GlbRec144C8;
typedef struct GlbRec22B34 { s32 unk0; s32 unk4; s32 unk8; } GlbRec22B34;
typedef struct GlbRec116D8 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; } GlbRec116D8;
typedef struct GlbRecF6A8 { u8 unk0; u8 unk1; u16 unk2; u8 unk4; u8 pad5; u16 unk6; u16 unk8; u16 unkA; u16 unkC; u16 unkE; s32 unk10; } GlbRecF6A8;
typedef struct GlbRec22FC { u8 unk0; u8 pad1[0x1D]; u8 unk1E; u8 unk1F; u16 unk20; u8 pad22[2]; s32 unk24; } GlbRec22FC;
typedef struct GlbRec12F60 { u16 unk0; u16 unk2; s32 unk4; u8 unk8; u8 pad9; u16 unkA; s32 unkC; } GlbRec12F60;
typedef struct GlbRec12FB0 { u16 unk0; u16 unk2; u16 unk4; u16 unk6; u16 unk8; u8 unkA; u8 unkB; u16 unkC; u16 unkE; u8 unk10; u8 unk11; u8 unk12; u8 unk13; } GlbRec12FB0;
typedef struct GlbRecB90 { u8 unk0; u8 unk1; u16 unk2; u16 unk4; u16 unk6; s32 unk8; } GlbRecB90;
typedef struct GlbRec1880 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 unkF; s32 unk10; u16 unk14[6]; u16 unk20[28]; u16 unk58[14]; u8 unk74; u8 unk75; u16 unk76; } GlbRec1880;
typedef struct GlbRecBD8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u16 unk20[10]; u8 unk34[11]; u8 pad3F; s32 unk40; s32 unk44; } GlbRecBD8;
typedef struct GlbData { s32 unk0; u16 unk4[983]; u8 unk7B2[983]; u8 unkB89[6]; u8 unkB8F; GlbRecB90 unkB90[6]; GlbRecBD8 unkBD8[45]; GlbRec1880 unk1880[11]; GlbRec1DA8 unk1DA8[11]; GlbRec22FC unk22FC[983]; GlbRecBC94 unkBC94[131]; u8 padBFA6[2]; GlbRecBFA8 unkBFA8[440]; GlbRecF6A8 unkF6A8[412]; GlbRec116D8 unk116D8[70]; GlbRec12024 unk12024[111]; u8 pad12F51; u8 unk12F52; u8 unk12F53; u16 unk12F54[4]; u16 unk12F5C; u8 unk12F5E; u8 pad12F5F; GlbRec12F60 unk12F60[5]; GlbRec12FB0 unk12FB0[270]; GlbRec144C8 unk144C8[270]; GlbRec1BAE8 unk1BAE8[270]; u8 playHour; u8 playMinute; u8 playSecond; u8 unk22463[270]; u8 unk22571; u8 unk22572; u8 unk22573; u8 unk22574; u8 unk22575; u8 unk22576; u8 unk22577; u8 unk22578; u8 pad22579; u16 unk2257A; s32 unk2257C[3]; s32 unk22588[3]; s32 unk22594[3]; s32 unk225A0[3]; u8 unk225AC; u8 unk225AD; u8 unk225AE; u8 unk225AF; u8 unk225B0; u8 pad225B1[3]; s32 unk225B4[175]; u16 unk22870; u16 unk22872; u16 unk22874; u8 pad22876[2]; s32 unk22878; s32 unk2287C; u8 unk22880[683]; u8 pad22B2B; s32 unk22B2C; s32 unk22B30; GlbRec22B34 unk22B34[27]; u8 unk22C78; u8 unk22C79[6]; u8 unk22C7F[6][2]; u8 pad22C8B; u16 unk22C8C[6][2]; u16 unk22CA4[6][2]; u16 unk22CBC[6][2]; u16 unk22CD4[6][2]; u16 unk22CEC[2]; u16 unk22CF0[6][2]; u16 unk22D08[2]; u16 unk22D0C[2]; u16 unk22D10[2]; u16 unk22D14[2]; u8 unk22D18; u8 pad22D19; u16 unk22D1A; u16 unk22D1C; u16 unk22D1E; u8 unk22D20; u8 unk22D21; u8 unk22D22; u8 unk22D23; u16 unk22D24; u8 pad22D26[2]; s32 unk22D28; s8 unk22D2C; u8 unk22D2D[6]; u8 pad22D33; s32 unk22D34[3]; } GlbData;
#define GLB_DATA ((GlbData *)0x01FDD000)
extern s32 func_0051BC98(u16 itemNo);
extern s32 func_0051BC30(s16 kind);
extern s32 func_0051BBF8(GlbRec1DA8 *ms);
/* code */
/* Rebuilds the built-in weapon list (6 type/part slots) of MS no after an equipment change: re-evaluates or removes the entry in slot pos (if pos >= 0), then makes sure the fist weapon (type 0) and the weapons built into parts 3, 4 and 0 (types 3, 4, 5) each have a slot. */
void ComonNaibu_PutOnNaizoParts(s16 no, s32 pos)
{
    GlbRecBFA8 *info[3];
    u16 part[3];
    s8 slot[3];
    s32 have[2];
    GlbRec1DA8 *ms;
    s32 state;
    s32 i;
    s32 kind;
    s32 ret; /* result of the last check: fist weapon number, or weapon class */
    s32 empty;
    u16 type;

    ms = &GLB_DATA->unk1DA8[no];
    part[0] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[0]].unk20].unkE;
    if (part[0] != 0xFFFF) {
        info[0] = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[0]].unk20];
    }
    if (ms->unk52[3] != 0xFFFF) {
        part[1] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[3]].unk20].unkE;
    } else {
        part[1] = 0xFFFF;
    }
    if (part[1] != 0xFFFF) {
        info[1] = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[1]].unk20];
    }
    if (ms->unk52[4] != 0xFFFF) {
        part[2] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[4]].unk20].unkE;
    } else {
        part[2] = 0xFFFF;
    }
    if (part[2] != 0xFFFF) {
        info[2] = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[2]].unk20];
    }
    have[0] = 0;
    state = 0;
    have[1] = 0;
    for (i = 0; i < 3; i++) {
        slot[i] = -1;
    }
    for (i = 0; i < 6; i++) {
        if (ms->unk22[i].part == 0xFFFF) {
            break;
        }
        if (ms->unk22[i].type == 0) {
            state = ComonNaibu_NaizoKakutoChk(ms->unk22[i].part) ? 1 : 2;
        } else if (ms->unk22[i].type == 3 || ms->unk22[i].type == 4) {
            kind = (ms->unk22[i].type == 3) ? 1 : 2;
            if (func_0051BC98(ms->unk22[i].part)) {
                if (ms->unk22[i].part == part[kind]) {
                    slot[kind] = i;
                    have[kind - 1] = 1;
                }
            } else {
                have[kind - 1] = 1;
            }
        } else if (ms->unk22[i].type == 5) {
            func_0051BCD8(&ms, i);
            i--;
        }
    }
    if (pos >= 0) {
        type = ms->unk22[pos].type;
        if (type == 0) {
            ret = ComonNaibu_NackleSobiChk(ms);
            if (part[1] != 0xFFFF && slot[1] < 0) {
                if (func_0051BC30(info[1]->unkF) == 0) {
                    state = 2;
                    ms->unk22[pos].part = part[1];
                    slot[1] = pos;
                } else {
                    ret = ComonNaibu_NackleSobiChk(ms);
                    if (ret >= 0) {
                        ms->unk22[pos].type = 0;
                        ms->unk22[pos].part = ret;
                    } else {
                        ms->unk22[pos].type = 0;
                        ms->unk22[pos].part = 0x261;
                    }
                    state = 2;
                }
            } else if (ret >= 0) {
                state = 2;
                ms->unk22[pos].type = 0;
                ms->unk22[pos].part = ret;
            } else {
                state = 2;
                ms->unk22[pos].type = 0;
                ms->unk22[pos].part = 0x261;
            }
        } else if (type == 3) {
            if (part[1] != 0xFFFF && slot[1] < 0) {
                if (func_0051BC30(info[1]->unkF) == 1) {
                    ms->unk22[pos].part = part[1];
                    slot[1] = pos;
                } else {
                    func_0051BCD8(&ms, pos);
                    have[0] = 0;
                }
            } else {
                func_0051BCD8(&ms, pos);
                have[0] = 0;
            }
        } else if (type == 4) {
            if (part[2] != 0xFFFF && slot[2] < 0) {
                if (func_0051BC30(info[2]->unkF) == 1) {
                    ms->unk22[pos].part = part[2];
                    slot[2] = pos;
                } else {
                    func_0051BCD8(&ms, pos);
                    have[1] = 0;
                }
            } else {
                func_0051BCD8(&ms, pos);
                have[1] = 0;
            }
        } else {
            func_0051BCD8(&ms, pos);
        }
    }
    if (state == 0) {
        ret = ComonNaibu_NackleSobiChk(ms);
        empty = func_0051BBF8(ms);
        if (ret >= 0) {
            ms->unk22[empty].type = 0;
            ms->unk22[empty].part = ret;
        } else {
            ms->unk22[empty].type = 0;
            ms->unk22[empty].part = 0x261;
        }
        state = 1;
    } else if (state == 1) {
        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].type == 0) {
                ret = ComonNaibu_NackleSobiChk(ms);
                if (ret >= 0) {
                    if (ComonNaibu_NaizoKakutoChk(ms->unk22[i].part)) {
                        ms->unk22[i].type = 0;
                        ms->unk22[i].part = ret;
                    } else {
                        ms->unk22[i].type = 0;
                        ms->unk22[i].part = 0x261;
                    }
                } else {
                    ms->unk22[i].type = 0;
                    ms->unk22[i].part = 0x261;
                }
                break;
            }
        }
    }
    if (part[1] != 0xFFFF && slot[1] < 0) {
        ret = func_0051BC30(info[1]->unkF);
        if (ret == 0) {
            if (state == 0) {
                empty = func_0051BBF8(ms);
                if (empty >= 0) {
                    state = 1;
                    ms->unk22[empty].type = 0;
                    ms->unk22[empty].part = part[1];
                }
            } else if (state == 1) {
                for (i = 0; i < 6; i++) {
                    if (ms->unk22[i].type != 0xFFFF) {
                        if (func_0051BC30(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkF) == 0) {
                            ms->unk22[i].part = part[1];
                        }
                    }
                }
            }
        } else if (ret == 1) {
            if (have[0] == 0) {
                empty = func_0051BBF8(ms);
                if (empty >= 0) {
                    ms->unk22[empty].type = 3;
                    ms->unk22[empty].part = part[1];
                }
            }
        }
    }
    if (part[2] != 0xFFFF && slot[2] < 0) {
        ret = func_0051BC30(info[2]->unkF);
        if (ret == 0) {
            if (state == 0) {
                empty = func_0051BBF8(ms);
                if (empty >= 0) {
                    ms->unk22[empty].type = 0;
                    ms->unk22[empty].part = part[2];
                }
            }
        } else if (ret == 1) {
            if (have[1] == 0) {
                empty = func_0051BBF8(ms);
                if (empty >= 0) {
                    ms->unk22[empty].type = 4;
                    ms->unk22[empty].part = part[2];
                }
            }
        }
    }
    if (part[0] != 0xFFFF) {
        empty = func_0051BBF8(ms);
        if (empty >= 0) {
            ms->unk22[empty].type = 5;
            ms->unk22[empty].part = part[0];
        }
    }
}
