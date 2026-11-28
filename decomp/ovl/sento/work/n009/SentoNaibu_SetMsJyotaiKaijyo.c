#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void SentoNaibu_DelMsTurn(u8 id, s8 kind);
/* code */
/* Battle version: cures one MS status ailment or stat change of a unit (20 = ailments 0, 2 and 4, 21 = all stat changes) and clears its turn counter; 1 if cured, 0 if not present, -1 for an invalid unit; hangs on an unknown ailment. */
s32 SentoNaibu_SetMsJyotaiKaijyo(u8 id, s8 jyotai)
{
    s32 side;
    u32 *flags;

    side = TekiMikataHantei(id);
    if (side == 1) {
        flags = (u32 *)&GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk8;
    } else if (side == 2) {
        flags = (u32 *)&GLB_DATA->unk12F60[id - 6].unkC;
    } else {
        return -1;
    }
    switch (jyotai) {
    case 0:
        if (*flags & 0x1) {
            *flags &= 0xFFFFFFFE;
            return 1;
        }
        return 0;
    case 1:
        if (*flags & 0x2) {
            *flags &= 0xFFFFFFFD;
            return 1;
        }
        return 0;
    case 2:
        if (*flags & 0x4) {
            *flags &= 0xFFFFFFFB;
            SentoNaibu_DelMsTurn(id, jyotai);
            return 1;
        }
        return 0;
    case 3:
        if (*flags & 0x8) {
            *flags &= 0xFFFFFFF7;
            return 1;
        }
        return 0;
    case 4:
        if (*flags & 0x10) {
            *flags &= 0xFFFFFFEF;
            SentoNaibu_DelMsTurn(id, jyotai);
            return 1;
        }
        return 0;
    case 5:
        if (*flags & 0x20) {
            *flags &= 0xFFFFFFDF;
            return 1;
        }
        return 0;
    case 20:
        if (*flags & 0x15) {
            *flags &= 0xFFFFFFFE;
            *flags &= 0xFFFFFFFB;
            *flags &= 0xFFFFFFEF;
            SentoNaibu_DelMsTurn(id, 2);
            SentoNaibu_DelMsTurn(id, 4);
            return 1;
        }
        return 0;
    case 21:
        if (*flags & 0x7FF80) {
            *flags &= 0xFFF8007F;
            return 1;
        }
        return 0;
    case 8:
        if (*flags & 0x80) {
            *flags &= 0xFFFFFF7F;
            return 1;
        }
        return 0;
    case 9:
        if (*flags & 0x100) {
            *flags &= 0xFFFFFEFF;
            return 1;
        }
        return 0;
    case 10:
        if (*flags & 0x200) {
            *flags &= 0xFFFFFDFF;
            return 1;
        }
        return 0;
    case 11:
        if (*flags & 0x400) {
            *flags &= 0xFFFFFBFF;
            return 1;
        }
        return 0;
    case 12:
        if (*flags & 0x800) {
            *flags &= 0xFFFFF7FF;
            return 1;
        }
        return 0;
    case 13:
        if (*flags & 0x1000) {
            *flags &= 0xFFFFEFFF;
            return 1;
        }
        return 0;
    case 14:
        if (*flags & 0x2000) {
            *flags &= 0xFFFFDFFF;
            return 1;
        }
        return 0;
    case 15:
        if (*flags & 0x4000) {
            *flags &= 0xFFFFBFFF;
            return 1;
        }
        return 0;
    case 16:
        if (*flags & 0x8000) {
            *flags &= 0xFFFF7FFF;
            return 1;
        }
        return 0;
    case 17:
        if (*flags & 0x10000) {
            *flags &= 0xFFFEFFFF;
            return 1;
        }
        return 0;
    case 18:
        if (*flags & 0x20000) {
            *flags &= 0xFFFDFFFF;
            return 1;
        }
        return 0;
    case 19:
        if (*flags & 0x40000) {
            *flags &= 0xFFFBFFFF;
            return 1;
        }
        return 0;
    case 6:
        if (*flags & 0x40) {
            *flags &= 0xFFFFFFBF;
            return 1;
        }
        return 0;
    default:
        for (;;) {
        }
    }
}
