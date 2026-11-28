#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_SentoTokushuChk(u8 id, s8 kind);
extern s32 Naibu_CharJyotaiChk(u8 no, s8 jyotai);
extern u32 D_0059DF60[];
/* code */
/* Rolls the status effect of technique techNo on unit id and ORs the resulting status bits into *status
 * (resistance flags of the unit's MS / enemy block or halve the chance per equipped part). */
void func_00562710(u8 id, u16 techNo, u32 *status)
{
    GlbRecBFA8 *effect;
    s32 resist;
    s32 resist2;
    u8 count;
    s32 i;

    if (SentoNaibu_SentoTokushuChk(id, 14) > 0) {
        return;
    }
    if (techNo == 0xFFFF || techNo == 0x7FFF) {
        return;
    }
    effect = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[techNo & 0x7FFF].unk20];
    if (effect->unk6 == 0) {
        return;
    }
    if ((RND_Godo0() >> 8) * 100 >> 24 >= effect->unk7) {
        return;
    }
    if (SentoNaibu_SentoTokushuChk(id, 12) > 0) {
        return;
    }
    if (id < 6) {
        resist = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk74;
        resist2 = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk78;
    } else {
        resist = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2].unk5C;
        resist2 = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2].unk60;
    }

#define MS_REC(id) GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0]
#define COUNT_PARTS(mask)                                                                                \
    count = 0;                                                                                           \
    if (id < 6) {                                                                                        \
        for (i = 0; i < 4; i++) {                                                                        \
            u16 part = MS_REC(id).unk52[6 + i];                                                          \
            if (part != 0xFFFF && (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[part].unk20].unk10 & (mask))) {   \
                count++;                                                                                 \
            }                                                                                            \
        }                                                                                                \
        if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[MS_REC(id).unk52[0]].unk20].unk10 & (mask)) {            \
            count++;                                                                                     \
        }                                                                                                \
        if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[MS_REC(id).unk52[5]].unk20].unk10 & (mask)) {            \
            count++;                                                                                     \
        }                                                                                                \
        if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[MS_REC(id).unk52[4]].unk20].unk10 & (mask)) {            \
            count++;                                                                                     \
        }                                                                                                \
        if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[MS_REC(id).unk52[3]].unk20].unk10 & (mask)) {            \
            count++;                                                                                     \
        }                                                                                                \
        if (MS_REC(id).unk52[2] != 0xFFFF                                                                \
            && (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[MS_REC(id).unk52[2]].unk20].unk10 & (mask))) {       \
            count++;                                                                                     \
        }                                                                                                \
        if (MS_REC(id).unk52[1] != 0xFFFF                                                                \
            && (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[MS_REC(id).unk52[1]].unk20].unk10 & (mask))) {       \
            count++;                                                                                     \
        }                                                                                                \
    } else {                                                                                             \
        count = 1;                                                                                       \
    }                                                                                                    \
    if (count != 0) {                                                                                    \
        count = 64 / count;                                                                              \
    }                                                                                                    \
    if (RND_Godo0() >> 25 >= count) {                                                                    \
        return;                                                                                          \
    }

    switch (effect->unk6) {
    case 1:
        if (resist & 2) {
            return;
        }
        if (resist & 1) {
            COUNT_PARTS(1);
        }
        break;
    case 2:
        if (resist & 8) {
            return;
        }
        if (resist & 4) {
            COUNT_PARTS(4);
        }
        break;
    case 3:
        if (resist & 0x20) {
            return;
        }
        if (resist & 0x10) {
            COUNT_PARTS(0x10);
        }
        break;
    case 4:
    case 5:
    case 6:
        if (resist & 0x80) {
            return;
        }
        if (resist & 0x40) {
            COUNT_PARTS(0x40);
        }
        break;
    case 7:
        if (resist & 0x80) {
            return;
        }
        if (resist & 0x100) {
            COUNT_PARTS(0x100);
        }
        break;
    case 8:
        if (id >= 6 && (resist2 & 9)) {
            return;
        }
        break;
    case 9:
        if (id >= 6 && (resist2 & 0xA)) {
            return;
        }
        break;
    case 10:
        if (id >= 6 && (resist2 & 0xC)) {
            return;
        }
        break;
    }
#undef COUNT_PARTS
#undef MS_REC

    *status |= D_0059DF60[effect->unk6 - 1];
    if (*status & 0x02000000) {
        if (Naibu_CharJyotaiChk(id, 4) == 1) {
            *status |= 0x01000000;
        } else {
            *status |= 0x02000000;
        }
    }
}
