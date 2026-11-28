#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00520218(u8 id, s8 kind);
extern void SentoNaibu_DelMsTurn(u8 id, s8 kind);
/* code */
/* Battle version: gives the unit's MS a status ailment or stat change (stat ups/downs cancel or step each other); returns 1 if applied, 2 if already in effect, 3 if immune, -1 for an invalid unit; hangs on an unknown ailment. */
s32 SentoNaibu_SetMsJyotaiIjyo(u8 no, s8 jyotai)
{
    s32 side;
    u32 *flags;

    side = TekiMikataHantei(no);
    if (side == 1) {
        flags = (u32 *)&GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk8;
    } else if (side == 2) {
        flags = (u32 *)&GLB_DATA->unk12F60[no - 6].unkC;
    } else {
        return -1;
    }
    switch (jyotai) {
    case 2:
        if (*flags & 8) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 3) != 0) {
            return 3;
        }
        *flags |= 4;
        func_00520218(no, jyotai);
        return 1;
    case 3:
        if (Naibu_GetMsTokushu(no, 3) == 0) {
            if (!(*flags & 8)) {
                *flags = (*flags & ~4) | 8;
                SentoNaibu_DelMsTurn(no, 2);
                return 1;
            }
        }
        return 2;
    case 4:
        if (*flags & 0x20) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 5) != 0) {
            return 3;
        }
        *flags |= 0x10;
        func_00520218(no, jyotai);
        return 1;
    case 5:
        if (Naibu_GetMsTokushu(no, 5) == 0) {
            if (!(*flags & 0x20)) {
                *flags = (*flags & ~0x10) | 0x20;
                SentoNaibu_DelMsTurn(no, 4);
                return 1;
            }
        }
        return 2;
    case 7:
        switch (*flags & 0x780) {
        case 0x80:
            return 2;
        case 0x200:
            *flags = (*flags & ~0x200) | 0x80;
            return 1;
        case 0x400:
            *flags = (*flags & ~0x400) | 0x200;
            return 1;
        case 0x100:
            *flags &= ~0x100;
            return 1;
        default:
            *flags |= 0x80;
            return 1;
        }
    case 8:
        if (*flags & 0x100) {
            return 2;
        }
        if (Naibu_GetMsTokushu(no, 0x1E) != 0) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 0x21) != 0) {
            return 3;
        }
        switch (*flags & 0x780) {
        case 0x100:
            return 2;
        case 0x80:
            *flags &= ~0x80;
            return 1;
        case 0x200:
            *flags = (*flags & ~0x200) | 0x400;
            return 1;
        case 0x400:
            *flags = (*flags & ~0x400) | 0x100;
            return 1;
        default:
            *flags |= 0x100;
            return 1;
        }
    case 9:
        switch (*flags & 0x780) {
        case 0x80:
            return 3;
        case 0x200:
            return 2;
        case 0x400:
            *flags &= ~0x400;
            return 1;
        case 0x100:
            *flags = (*flags & ~0x100) | 0x400;
            return 1;
        default:
            *flags |= 0x200;
            return 1;
        }
    case 10:
        if (Naibu_GetMsTokushu(no, 0x1E) != 0) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 0x21) != 0) {
            return 3;
        }
        switch (*flags & 0x780) {
        case 0x80:
            *flags = (*flags & ~0x80) | 0x200;
            return 1;
        case 0x100:
            return 3;
        case 0x200:
            *flags &= ~0x200;
            return 1;
        case 0x400:
            return 2;
        default:
            *flags |= 0x400;
            return 1;
        }
    case 11:
        if (*flags & 0x800) {
            return 2;
        }
        switch (*flags & 0x7800) {
        case 0x800:
            return 2;
        case 0x2000:
            *flags = (*flags & ~0x2000) | 0x800;
            return 1;
        case 0x4000:
            *flags = (*flags & ~0x4000) | 0x2000;
            return 1;
        case 0x1000:
            *flags &= ~0x1000;
            return 1;
        default:
            *flags |= 0x800;
            return 1;
        }
    case 12:
        if (*flags & 0x1000) {
            return 2;
        }
        if (Naibu_GetMsTokushu(no, 0x1F) != 0) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 0x21) != 0) {
            return 3;
        }
        switch (*flags & 0x7800) {
        case 0x1000:
            return 2;
        case 0x800:
            *flags &= ~0x800;
            return 1;
        case 0x2000:
            *flags = (*flags & ~0x2000) | 0x4000;
            return 1;
        case 0x4000:
            *flags = (*flags & ~0x4000) | 0x1000;
            return 1;
        default:
            *flags |= 0x1000;
            return 1;
        }
    case 13:
        switch (*flags & 0x7800) {
        case 0x800:
            return 3;
        case 0x2000:
            return 2;
        case 0x4000:
            *flags &= ~0x4000;
            return 1;
        case 0x1000:
            *flags = (*flags & ~0x1000) | 0x4000;
            return 1;
        default:
            *flags |= 0x2000;
            return 1;
        }
    case 14:
        if (Naibu_GetMsTokushu(no, 0x1F) != 0) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 0x21) != 0) {
            return 3;
        }
        switch (*flags & 0x7800) {
        case 0x800:
            *flags = (*flags & ~0x800) | 0x2000;
            return 1;
        case 0x1000:
            return 3;
        case 0x2000:
            *flags &= ~0x2000;
            return 1;
        case 0x4000:
            return 2;
        default:
            *flags |= 0x4000;
            return 1;
        }
    case 15:
        if (!(*flags & 0x8000)) {
            switch (*flags & 0x78000) {
            case 0x8000:
                return 2;
            case 0x20000:
                *flags = (*flags & ~0x20000) | 0x8000;
                return 1;
            case 0x40000:
                *flags = (*flags & ~0x40000) | 0x20000;
                return 1;
            case 0x10000:
                *flags &= ~0x10000;
                return 1;
            default:
                *flags |= 0x8000;
                return 1;
            }
        }
        return 2;
    case 16:
        if (*flags & 0x10000) {
            return 2;
        }
        if (Naibu_GetMsTokushu(no, 0x20) != 0) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 0x21) != 0) {
            return 3;
        }
        switch (*flags & 0x78000) {
        case 0x10000:
            return 2;
        case 0x8000:
            *flags &= ~0x8000;
            return 1;
        case 0x20000:
            *flags = (*flags & ~0x20000) | 0x40000;
            return 1;
        case 0x40000:
            *flags = (*flags & ~0x40000) | 0x10000;
            return 1;
        default:
            *flags |= 0x10000;
            return 1;
        }
    case 17:
        switch (*flags & 0x78000) {
        case 0x8000:
            return 3;
        case 0x20000:
            return 2;
        case 0x40000:
            *flags &= ~0x40000;
            return 1;
        case 0x10000:
            *flags = (*flags & ~0x10000) | 0x40000;
            return 1;
        default:
            *flags |= 0x20000;
            return 1;
        }
    case 18:
        if (Naibu_GetMsTokushu(no, 0x20) != 0) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 0x21) != 0) {
            return 3;
        }
        switch (*flags & 0x78000) {
        case 0x8000:
            *flags = (*flags & ~0x8000) | 0x20000;
            return 1;
        case 0x10000:
            return 3;
        case 0x20000:
            *flags &= ~0x20000;
            return 1;
        case 0x40000:
            return 2;
        default:
            *flags |= 0x40000;
            return 1;
        }
    default:
        for (;;) {
        }
    }
}
