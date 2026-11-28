#include "common.h"
#include "bmap_decls.h"

/* from ovl/bmap/work/port/CHARFACE_LoadStart.c */
/* Starts (or restarts) loading of the character face textures: registers the loader task, cancels a pending read and resets the work. */
void CHARFACE_LoadStart(void)
{
    CharFaceWork *work;

    if (D_00586600 != NULL) {
        work = (CharFaceWork *)D_00586600->state;
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
        }
    } else {
        D_00586600 = SYS_RgstTask(func_00516C20, sizeof(CharFaceWork), 0xFF);
    }
    CHARFACE_DelTexture();
    work = (CharFaceWork *)D_00586600->state;
    work->unk4 = 0;
    work->state = 0;
    work->unk8 = -1;
    work->readId = -1;
}

/* from ovl/bmap/work/port/CHARFACE_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 CHARFACE_IsEndLoad(void)
{
    return D_00586600 == 0;
}

/* from ovl/bmap/work/port/func_00516C20.c */
/* Task: loads the two face textures of every party slot that has a character and no texture yet. */
void func_00516C20(Task *task)
{
    CharFaceWork *work = (CharFaceWork *)task->state;
    s32 handle;
    void *file;
    s32 slot;
    u8 chara;

    switch (work->state) {
    case 0:
        slot = work->unk4;
        if (slot == 6) {
            SYS_DelTask(task);
            D_00586600 = NULL;
        } else if (GLB_DATA->unkB90[slot].unk0 != 0xFF && win_texHList[slot] == -1) {
            chara = GLB_DATA->unkB90[slot].unk0;
            face_charaNo[slot] = chara;
            work->unk8 = chara + 0x1EA;
            work->readId = _DISC_RegistReadFile(work->unk8, 4, 0xFFFFFFFF);
            if (work->readId != -1) {
                work->state = 1;
                work->unk4++;
            }
        } else {
            work->unk4 = slot + 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(work->unk8));
            FIFO_LockMemory(handle);
            file = FIFO_GetAddress(handle);
            win_texHList[work->unk4 - 1] = B3D_SetImageTexture(func_69F730(file, 0), 1, 0, -1, win_texHTop + (work->unk4 - 1));
            win_texHList[work->unk4 + 5] = B3D_SetImageTexture(func_69F730(file, 1), 1, 0, -1, win_texHTop + 5 + work->unk4);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            if (work->unk4 == 6) {
                SYS_DelTask(task);
                D_00586600 = NULL;
            } else {
                work->state = 0;
            }
        }
        break;
    }
}

/* from ovl/bmap/work/port/CHARFACE_DelTexture.c */
/* Frees the face textures of the party slots whose character changed and records the new character. */
void CHARFACE_DelTexture(void)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB90[i].unk0 == 0xFF) {
            if (face_charaNo[i] != 0xFF) {
                face_charaNo[i] = 0xFF;
                if (win_texHList[i] != -1) {
                    B3D_DelTexture(win_texHList[i]);
                    B3D_DelTexture(win_texHList[i + 6]);
                    win_texHList[i] = -1;
                    win_texHList[i + 6] = -1;
                }
            }
        } else if (face_charaNo[i] != GLB_DATA->unkB90[i].unk0) {
            face_charaNo[i] = GLB_DATA->unkB90[i].unk0;
            if (win_texHList[i] != -1) {
                B3D_DelTexture(win_texHList[i]);
                B3D_DelTexture(win_texHList[i + 6]);
                win_texHList[i] = -1;
                win_texHList[i + 6] = -1;
            }
        }
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00516F50);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00517538);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00517688);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CALL_Test);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", initMsModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", cameraMsModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", endMsModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", openMsModel2);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", openMsModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", waitMsModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", cutMsModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", closeMsModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", setMsModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceneMsModel);

/* from ovl/bmap/work/port/CE_CmpData.c */
/* Packs the structure described by def from data into the bit stream; returns the number of bits written. */
s32 CE_CmpData(s32 *def, u8 *data, u8 *bits)
{
    D_005A6200.dataOfs = 0;
    D_005A6200.defIdx = 0;
    D_005A6200.bitPos = 0;
    func_00518098(def, data, bits);
    return D_005A6200.bitPos;
}

/* from ovl/bmap/work/port/CE_ExtData.c */
/* Unpacks the bit stream into the structure described by def. */
void CE_ExtData(s32 *def, u8 *bits, u8 *data)
{
    D_005A6200.dataOfs = 0;
    D_005A6200.defIdx = 0;
    D_005A6200.bitPos = 0;
    func_00518550(def, data, bits);
}

/* from ovl/bmap/work/port/func_00518098.c */
/* Packs every member of the structure described by def into the bit stream (nested structures one level deep). */
s32 func_00518098(s32 *def, u8 *data, u8 *bits)
{
    u32 type;
    s32 count;
    u32 size;
    s32 bitCount;
    s32 baseOfs;
    s32 next;
    u32 value;
    s32 i;
    s32 j;
    u8 *src;

    while ((D_005A6200.dataOfs = def[D_005A6200.defIdx]) != -1) {
        type = def[D_005A6200.defIdx + 1];
        if (func_00518AA0(type) == 0) {
            count = func_00518AA8(type, 0);
            size = func_00518AC8(type, 0);
            bitCount = func_00518AE8(type);
            for (i = 0; i < count; i++) {
                src = data + D_005A6200.dataOfs;
                switch (size) {
                case 1:
                    value = func_00518B08(*src, bitCount);
                    break;
                case 2:
                    value = func_00518B28(*(u16 *)src, bitCount);
                    break;
                case 4:
                    value = func_00518B48(*(u32 *)src, bitCount);
                    break;
                }
                for (j = 1; j < bitCount + 1; j++) {
                    func_00518B60(bits, D_005A6200.bitPos, (value >> (bitCount - j)) & 1);
                    D_005A6200.bitPos++;
                }
                D_005A6200.dataOfs += size;
            }
            D_005A6200.defIdx += 2;
        } else {
            baseOfs = def[D_005A6200.defIdx];
            count = func_00518AA8(type, 1);
            size = func_00518AC8(type, 1);
            D_005A6200.defIdx += 2;
            for (i = 0; i < count; i++) {
                D_005A6200.dataOfs = def[D_005A6200.defIdx];
                next = func_00518368(def, data + baseOfs + D_005A6200.dataOfs + i * size, bits, &D_005A6200);
            }
            D_005A6200.defIdx = next + 2;
        }
    }
}

/* from ovl/bmap/work/port/func_00518368.c */
/* Packs the plain members of one nested structure element; returns the definition index after them. */
s32 func_00518368(s32 *def, u8 *data, u8 *bits, CeWork *work)
{
    s32 idx;
    u32 type;
    s32 count;
    u32 size;
    s32 bitCount;
    u32 value;
    s32 i;
    s32 j;
    u8 *src;

    idx = work->defIdx;
    while ((work->dataOfs = def[idx]) != -1) {
        type = def[idx + 1];
        if (func_00518AA0(type) == 0) {
            count = func_00518AA8(type, 0);
            size = func_00518AC8(type, 0);
            bitCount = func_00518AE8(type);
            for (i = 0; i < count; i++) {
                src = data + work->dataOfs;
                switch (size) {
                case 1:
                    value = func_00518B08(*src, bitCount);
                    break;
                case 2:
                    value = func_00518B28(*(u16 *)src, bitCount);
                    break;
                case 4:
                    value = func_00518B48(*(u32 *)src, bitCount);
                    break;
                }
                for (j = 1; j < bitCount + 1; j++) {
                    func_00518B60(bits, work->bitPos, (value >> (bitCount - j)) & 1);
                    work->bitPos++;
                }
                work->dataOfs += size;
            }
            idx += 2;
        }
    }
    return idx;
}

/* from ovl/bmap/work/port/func_00518550.c */
/* Unpacks every member of the structure described by def from the bit stream (nested structures one level deep). */
s32 func_00518550(s32 *def, u8 *data, u8 *bits)
{
    u32 type;
    s32 count;
    u32 size;
    u16 bitCount;
    s32 baseOfs;
    s32 next;
    s32 value;
    s32 i;
    u8 *dst;

    while ((D_005A6200.dataOfs = def[D_005A6200.defIdx]) != -1) {
        type = def[D_005A6200.defIdx + 1];
        if (func_00518AA0(type) == 0) {
            count = func_00518AA8(type, 0);
            size = func_00518AC8(type, 0);
            bitCount = func_00518AE8(type);
            for (i = 0; i < count; i++) {
                value = func_00518C10(bits, D_005A6200.bitPos, type);
                value = func_00518CB0(func_00518AF8(type), value, bitCount);
                dst = data + D_005A6200.dataOfs;
                switch (size) {
                case 1:
                    *dst = value;
                    break;
                case 2:
                    *(u16 *)dst = value;
                    break;
                case 4:
                    *(u32 *)dst = value;
                    break;
                }
                D_005A6200.bitPos += bitCount;
                D_005A6200.dataOfs += size;
            }
            D_005A6200.defIdx += 2;
        } else {
            baseOfs = def[D_005A6200.defIdx];
            count = func_00518AA8(type, 1);
            size = func_00518AC8(type, 1);
            D_005A6200.defIdx += 2;
            for (i = 0; i < count; i++) {
                D_005A6200.dataOfs = def[D_005A6200.defIdx];
                next = func_005187B0(def, data + baseOfs + D_005A6200.dataOfs + i * size, bits, &D_005A6200);
            }
            D_005A6200.defIdx = next + 2;
        }
    }
}

/* from ovl/bmap/work/port/func_005187B0.c */
/* Unpacks the plain members of one nested structure element; returns the definition index after them. */
s32 func_005187B0(s32 *def, u8 *data, u8 *bits, CeWork *work)
{
    s32 idx = work->defIdx;

    while ((work->dataOfs = def[idx]) != -1) {
        u32 type = def[idx + 1];

        if (func_00518AA0(type) == 0) {
            s32 count = func_00518AA8(type, 0);
            u32 size = func_00518AC8(type, 0);
            u16 bitCount = func_00518AE8(type);
            s32 i;

            for (i = 0; i < count; i++) {
                s32 value = func_00518C10(bits, work->bitPos, type);
                u8 *dst;

                value = func_00518CB0(func_00518AF8(type), value, bitCount);
                dst = data + work->dataOfs;
                switch (size) {
                case 1:
                    *dst = value;
                    break;
                case 2:
                    *(u16 *)dst = value;
                    break;
                case 4:
                    *(u32 *)dst = value;
                    break;
                }
                work->bitPos += bitCount;
                work->dataOfs += size;
            }
            idx += 2;
        }
    }
    return idx;
}

/* from ovl/bmap/work/port/func_00518940.c */
/* Unpacks one plain member (all its elements) from the bit stream into the output record. */
void func_00518940(u8 *data, u8 *bits, u32 type, CeWork *work)
{
    s32 i;
    s32 value;
    u8 *dst;

    for (i = 0; i < func_00518AA8(type, 0); i++) {
        value = func_00518C10(bits, work->bitPos, type);
        value = func_00518CB0(func_00518AF8(type), value, func_00518AE8(type));
        dst = data + work->dataOfs;
        switch (func_00518AC8(type, 0)) {
        case 1:
            *dst = value;
            break;
        case 2:
            *(u16 *)dst = value;
            break;
        case 4:
            *(u32 *)dst = value;
            break;
        }
        work->bitPos += func_00518AE8(type);
        work->dataOfs += func_00518AC8(type, 0);
    }
}

/* from ovl/bmap/work/port/func_00518AA0.c */
/* Returns 1 when the value is negative (sign bit set). */
s32 func_00518AA0(s32 value)
{
    if (value < 0) {
        return 1;
    }
    return 0;
}

/* from ovl/bmap/work/port/func_00518AA8.c */
/* Element count of a packed field descriptor (10-bit count, or 15-bit when wide is set). */
s32 func_00518AA8(u32 desc, u8 wide)
{
    s32 count;

    if (wide == 0) {
        count = (desc >> 16) & 0x3FF;
    } else {
        count = (desc >> 16) & 0x7FFF;
    }
    return count + 1;
}

/* from ovl/bmap/work/port/func_00518AC8.c */
/* Element size in bytes of a packed field descriptor (or its raw low 16 bits when wide is set). */
u32 func_00518AC8(u32 desc, u8 wide)
{
    if (wide != 0) {
        return desc & 0xFFFF;
    }
    return ((desc & 0xC00) >> 10) + 1;
}

/* from ovl/bmap/work/port/func_00518AE8.c */
/* Number of bits each element of a packed field descriptor occupies in the bit stream. */
u16 func_00518AE8(u32 desc)
{
    return ((desc >> 26) & 0x1F) + 1;
}

/* from ovl/bmap/work/port/func_00518AF8.c */
/* Element type (sign-extension mode) of a packed field descriptor. */
u16 func_00518AF8(u32 desc)
{
    return (desc & 0x3000) >> 12;
}

/* from ovl/bmap/work/port/func_00518B08.c */
/* Sign-extends the low "bits" bits of a byte within 8 bits. */
u8 func_00518B08(u8 value, s32 bits)
{
    s32 shift = 8 - bits;

    return ((s32)(value << shift)) >> shift;
}

/* from ovl/bmap/work/port/func_00518B28.c */
/* Sign-extends the low "bits" bits of a halfword within 16 bits. */
u16 func_00518B28(u16 value, s32 bits)
{
    s32 shift = 16 - bits;

    return ((s32)(value << shift)) >> shift;
}

/* from ovl/bmap/work/port/func_00518B48.c */
/* Keeps only the low "bits" bits of a word. */
u32 func_00518B48(u32 value, s32 bits)
{
    s32 shift = 32 - bits;

    return (value << shift) >> shift;
}

/* from ovl/bmap/work/port/func_00518B60.c */
/* Clears (0) or sets (1) one bit of an MSB-first bit stream. */
void func_00518B60(u8 *buf, s32 bitPos, s32 value)
{
    s32 bit;
    s32 byteIdx;

    bit = bitPos / 8;
    byteIdx = bit;
    bit = bitPos - byteIdx * 8;
    switch (value) {
    case 0:
        buf[byteIdx] &= ~(0x80 >> bit);
        break;
    case 1:
        buf[byteIdx] |= 0x80 >> bit;
        break;
    }
}

/* from ovl/bmap/work/port/func_00518BD8.c */
/* Returns bit number bitPos (MSB first) of a byte stream. */
s32 func_00518BD8(u8 *data, s32 bitPos)
{
    return (data[bitPos / 8] >> (7 - bitPos % 8)) & 1;
}

/* from ovl/bmap/work/port/func_00518C10.c */
/* Reads a field of func_00517640(code) bits (MSB first) from a bit stream starting at bitPos. */
u32 func_00518C10(u8 *data, s32 bitPos, u32 code)
{
    s32 i;
    u32 value = 0;

    for (i = 0; i < func_00518AE8(code); i++) {
        s32 bit = func_00518BD8(data, bitPos + i);
        s32 top = func_00518AE8(code) - 1;

        value |= bit << (top - i);
    }
    return value;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00518CB0);

/* from ovl/bmap/work/port/func_00518D08.c */
/* Keeps the low "bits" bits of value (unsigned field). */
u32 func_00518D08(u32 value, u16 bits)
{
    u32 mask = 0xFFFFFFFF;

    mask = mask << (32 - bits) >> (32 - bits);
    return value & mask;
}

/* from ovl/bmap/work/port/func_00518D30.c */
/* Sign-extends a "bits" wide field. */
u32 func_00518D30(u32 value, u16 bits)
{
    u32 mask = 0xFFFFFFFF;

    if (value >> (bits - 1) == 1) {
        mask = mask >> bits << bits;
        value |= mask;
    }
    return value;
}

/* from ovl/bmap/work/port/func_00518D60.c */
/* Unsigned field where all bits set means "no value" (0xFFFFFFFF). */
u32 func_00518D60(u32 value, u16 bits)
{
    u32 i;
    s32 valid = 0;

    for (i = 0; i < bits; i++) {
        if (!((value >> i) & 1)) {
            valid = 1;
        }
    }
    if (!valid) {
        return 0xFFFFFFFF;
    }
    return func_00518D08(value, bits);
}

/* from ovl/bmap/work/port/func_00518DC0.c */
/* Unsigned field where all bits but the lowest set means 0xFFFFFFFE; otherwise as func_005178B8. */
u32 func_00518DC0(u32 value, u16 bits)
{
    s32 i;
    s32 valid = value & 1;

    for (i = 1; i < bits; i++) {
        if (!((value >> i) & 1)) {
            valid = 1;
        }
    }
    if (!valid) {
        return 0xFFFFFFFE;
    }
    return func_00518D60(value, bits);
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_TopMenuSelectChk);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_GetSellPrice);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_GetStockUnitSellPrice);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_GetBuyPrice);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_BuyItem);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_SellItem);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_SellStokcUnit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_KonyujiSobiChk);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_GetYadoyaCredit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_ShukuhakuShuri);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_Kyukei);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_AddGuestChk);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_AddGuest);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_SubPtMemberChk);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_SubGuest);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_MakeGuestAddList);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_MakeGuestSubList);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_MsKyokaCostLevel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_GetMsKaizoParam);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_HpKaizo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_SokoKaizo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_UndoKaizo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_KogekiKaizo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_PartsColorNameChangeChk);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_GetPartsHenkaryo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_MsPartsHenko);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_MsNorikaeKanoChk);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_MsNorikae);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051B700);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051B828);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051B980);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051BA90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051BB30);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051BC40);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051BDE0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051BE88);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ECAPW_WinOpen);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ECAPW_WinSuspendON);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ECAPW_WinSuspendOFF);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ECAPW_WinClose);

/* from ovl/bmap/work/port/ECAPW_WinIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 ECAPW_WinIsEnd(void)
{
    return D_005A62B8 == 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ECAPW_WinUpdate);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051C140);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051C310);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EvtScene_SetSceneAdr);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EvtScene_Init);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EvtScene_EndChk);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051D180);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051D740);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051D9E8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051DBC8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051DD78);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051DE48);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051DEF8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051DFE8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051E040);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051E0F0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051E288);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051E500);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051E5C8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051E988);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051EA38);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051EA90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051EB10);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051EB68);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051F128);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051F1F0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051F218);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051F2F0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051F330);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051F8A0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_PlayerWorkGet);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_PlayerSet);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_ChengSet);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_ChengGet);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_PlayerMode);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskModeSet);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskModeReset);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskOpen);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskClose);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskReset);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskStatusChk);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskSuspend);

/* from ovl/bmap/work/port/FMAP_TaskSleep.c */
/* Removes the fade task and its resources. */
void FMAP_TaskSleep(void)
{
    FMAP_TaskStatusChk();
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskWakeup);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskDispOff);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskDispOn);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_CameraMode);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_CameraAngle);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_CameraAngle2);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_MsReload);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005203F8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_chkMsReloadIsEnd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_MsFree);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskPad);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskTrg);

/* from ovl/bmap/work/port/FMAP_TaskInit.c */
/* Clears the info window task pointer. */
void FMAP_TaskInit(void)
{
    FMAP_glb_task_info = NULL;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_Encount);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_EncountTeam);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_EncountChk);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_EncountHendou);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_EncountRitsu);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00520BD0);

/* from ovl/bmap/work/port/func_00520C28.c */
/* Turns on the slot operation guide display. */
void func_00520C28(void)
{
    D_006591BA = 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00520C38);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00520C78);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005217E0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00521910);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00521B50);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00521B88);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00521C80);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005227C8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005227E8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_GetTikeiZokusei);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005232F0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00523580);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_GetPlayerTikei);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_GetPlayerIriguchiPosition);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_GetSavePointPosition);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00523820);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00523BF8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00523C68);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005242B8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005244B8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005245C0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00524C68);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventChk);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_ChkID);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getMapAreaNo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getFmapNo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005256F8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00525740);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventOpenDoor);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventCloseDoor);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventOpenDoor2);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventOpenBox);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventCloseBox);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventMoveElevator);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventStatElevator);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00525EC8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getHoukouKeyVector);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00526300);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005264F0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_MoveVectorCamera_calc);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_MoveVectorCamera);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00526790);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005269E8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00526A30);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00526A58);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005272D0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00527DE8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00527F10);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00528010);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00528180);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00529F98);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_NpcDelete);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052A270);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052A3B8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getNpcData);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcDisp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcLink);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcXYZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcXZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcY);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcZmode);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getNpcXYZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcRoteto);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcRotetoY);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_calcNpcRotetoYV);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_calcNpcRotetoYR);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getNpcRoteto);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getNpcRoteto2);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcAnime);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getNpcAnime);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_chkNpcAnimeIsEnd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getNpcModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_chkNpcLoadIsEnd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_chkNpcAtari);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052ACC0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052AD10);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052AE28);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052AF58);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052B798);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_chkNpcIdoHosei);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcLookAtNpc);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcLookAtNpc2);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcLookAtPos);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcLook);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_chkNpcLookAtIsEnd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcMoveXZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcSlidXZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcShiftXYZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcMoveNPC);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcStop);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_chkNpcMoveIsEnd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcMoveOFF);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcMoveAUTO);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getCokpitID);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052C458);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052CAC8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052DD68);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052DDE0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052DF90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052E240);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052E308);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052E820);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052EA70);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052F120);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052F200);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052F6F8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052F750);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052F780);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052F7A8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052F7D8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052FCA0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052FD20);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052FD90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052FDC8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00530258);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005302E0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00530F40);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00531600);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00532248);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00532400);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_MdlSerch);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_AnHandleSerch);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TxHandleSerch);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_MlHandleSerch);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getModelTaikei);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00532750);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00532F68);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005330B0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005331F0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00533320);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005333A0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00533560);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00533588);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005336B8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_B3D_SetAnimation);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_B3D_DelAnimation);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_LDMS_SetModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_LDMS_RemoveModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_LDMS_LightModelDisp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00533B48);

void func_00533BE8(void) {
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00533BF0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00533CF0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00533E18);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00533F18);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_maddress);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00533FF8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534038);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534040);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534060);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005340C8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_DISC_RegistReadFile);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005341D8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534228);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_DISC_ReadCancelIsEnd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_DISC_ReadCancel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_sakiyomi_open);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_sakiyomi_close);

/* from ovl/bmap/work/port/FMAP_sakiyomi_closeIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 FMAP_sakiyomi_closeIsEnd(void)
{
    return FMAP_glb_task_saki_info == 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534568);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005345C0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534810);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534920);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534A38);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534BE0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534C68);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534DA0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534E18);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534F98);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00535010);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00535298);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_MoveAutoOFF);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_MoveAutoON);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_PreloadObj);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005357D8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_CreateObj);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_CreateObjStatAll);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00535A28);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_DeleteObj);

/* from ovl/bmap/work/port/FMAP_PreloadObjCancelAll.c */
/* Removes the fade task and its resources. */
void FMAP_PreloadObjCancelAll(void)
{
    func_00534BE0();
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setSceneModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setLocateModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setLocateModelXYZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setRotetoModelXYZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setRotetoModelQut);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setTurnModel1);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setTurnModel2);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setTurnModel3);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setTurnModel4);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_statTurnModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_playMotionModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_playKihonMotionModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_seekMotionModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_cancelMotionModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_taikiMotionModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_statMotionModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_playNeckModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_cancelNeckModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_statNeckModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setWalkModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setRunModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setFlyModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setFlyModel4);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_statMoveModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setFaceModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setKageModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskSleepOn);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TaskSleepOff);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_DisebleKorijyon);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005378D0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_worldMoveLimit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_worldMoveLimitCancel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_worldTimeLimit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_worldTimeLimitCancel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00537A60);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getCharaALL);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getModelHandle);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getModelHandle2);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getAnimeHandle);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_CameraClearColor);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setIdoScriptModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setEyeLightModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getSpeed);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNomalCameraTarget);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00537E60);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventSetTyakuriku);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventStatTyakuriku);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventSetOriru);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventStatOriru);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventSetToujyo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventStatToujyo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventSetRiriku);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventStatRiriku);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventSetUtyuido);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventStatUtyuido);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_mapMsFree);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_MS_close);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getTargetColor);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005388F0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_chkShagewki);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00538AD0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcFollowOnNpc);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcFollowOffNpc);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_chkNpcFollowIsEnd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00538CA0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00538CE0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00538D40);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00538E08);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00538E78);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00539250);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00539468);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00539610);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00539CA8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_effect_woldMSalphaStart);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00539E28);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053A0A0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_effect_town_ev_camera_set);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053A1C8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053A328);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053A410);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053A430);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053A458);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053A480);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053AE08);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053B860);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053B9D8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053BB38);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053BCE0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_effect_task);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_effect_init);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_effect_close);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_effect_DispOff);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_effect_DispOn);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053C738);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053C7D8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053C898);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053C8E0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053C920);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053CA10);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053CAD0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053CB10);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053CB50);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053CB90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053CB98);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053CBB8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053CC20);

/* from ovl/bmap/work/port/GLB_SetCharaUnitStatus.c */
/* Recomputes a unit's status values from its body parts, weapons and equipment. */
void GLB_SetCharaUnitStatus(GlbCharaUnit *unit)
{
    s16 cost;
    s16 hp;
    s16 atk;
    s16 def;
    s16 spd;
    s16 en;
    s32 i;
    GlbFixedData *equip;

    cost = GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk4;
    if (unit->parts[1] != 0xFFFF) {
        cost += GLB_PARTS(GLB_ITEM(unit->parts[1])->infoNo).unk4;
    }
    if (unit->parts[2] != 0xFFFF) {
        cost += GLB_PARTS(GLB_ITEM(unit->parts[2])->infoNo).unk4;
    }
    cost += GLB_PARTS(GLB_ITEM(unit->parts[3])->infoNo).unk4;
    cost += GLB_PARTS(GLB_ITEM(unit->parts[4])->infoNo).unk4;
    cost += GLB_PARTS(GLB_ITEM(unit->parts[5])->infoNo).unk4;
    for (i = 0; i < 4; i++) {
        if (unit->weapons[i] != 0xFFFF) {
            cost += GLB_PARTS(GLB_ITEM(unit->weapons[i])->infoNo).unk4;
        }
    }
    unit->unk15 = cost;

    hp = GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk2;
    atk = GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk6;
    def = GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk8;
    spd = GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unkA;
    en = GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unkC;
    if (unit->parts[1] != 0xFFFF) {
        hp += GLB_PARTS(GLB_ITEM(unit->parts[1])->infoNo).unk2;
        atk += GLB_PARTS(GLB_ITEM(unit->parts[1])->infoNo).unk6;
        def += GLB_PARTS(GLB_ITEM(unit->parts[1])->infoNo).unk8;
        spd += GLB_PARTS(GLB_ITEM(unit->parts[1])->infoNo).unkA;
        en += GLB_PARTS(GLB_ITEM(unit->parts[1])->infoNo).unkC;
    }
    if (unit->parts[2] != 0xFFFF) {
        hp += GLB_PARTS(GLB_ITEM(unit->parts[2])->infoNo).unk2;
        atk += GLB_PARTS(GLB_ITEM(unit->parts[2])->infoNo).unk6;
        def += GLB_PARTS(GLB_ITEM(unit->parts[2])->infoNo).unk8;
        spd += GLB_PARTS(GLB_ITEM(unit->parts[2])->infoNo).unkA;
        en += GLB_PARTS(GLB_ITEM(unit->parts[2])->infoNo).unkC;
    }
    hp += GLB_PARTS(GLB_ITEM(unit->parts[3])->infoNo).unk2;
    atk += GLB_PARTS(GLB_ITEM(unit->parts[3])->infoNo).unk6;
    def += GLB_PARTS(GLB_ITEM(unit->parts[3])->infoNo).unk8;
    spd += GLB_PARTS(GLB_ITEM(unit->parts[3])->infoNo).unkA;
    en += GLB_PARTS(GLB_ITEM(unit->parts[3])->infoNo).unkC;
    hp += GLB_PARTS(GLB_ITEM(unit->parts[4])->infoNo).unk2;
    atk += GLB_PARTS(GLB_ITEM(unit->parts[4])->infoNo).unk6;
    def += GLB_PARTS(GLB_ITEM(unit->parts[4])->infoNo).unk8;
    spd += GLB_PARTS(GLB_ITEM(unit->parts[4])->infoNo).unkA;
    en += GLB_PARTS(GLB_ITEM(unit->parts[4])->infoNo).unkC;
    hp += GLB_PARTS(GLB_ITEM(unit->parts[5])->infoNo).unk2;
    atk += GLB_PARTS(GLB_ITEM(unit->parts[5])->infoNo).unk6;
    def += GLB_PARTS(GLB_ITEM(unit->parts[5])->infoNo).unk8;
    spd += GLB_PARTS(GLB_ITEM(unit->parts[5])->infoNo).unkA;
    en += GLB_PARTS(GLB_ITEM(unit->parts[5])->infoNo).unkC;
    for (i = 0; i < 4; i++) {
        if (unit->weapons[i] != 0xFFFF) {
            hp += GLB_PARTS(GLB_ITEM(unit->weapons[i])->infoNo).unk2;
            atk += GLB_PARTS(GLB_ITEM(unit->weapons[i])->infoNo).unk6;
            def += GLB_PARTS(GLB_ITEM(unit->weapons[i])->infoNo).unk8;
            spd += GLB_PARTS(GLB_ITEM(unit->weapons[i])->infoNo).unkA;
            en += GLB_PARTS(GLB_ITEM(unit->weapons[i])->infoNo).unkC;
        }
    }
    unit->unk16 = hp;
    unit->unk18 = atk;
    unit->unk1A = def;
    unit->unk1C = spd;
    unit->unk1E = en;

    unit->unk16 += (GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk2 / 10 + 10) * unit->unk12;
    unit->unk18 += (GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk6 / 20 + 3) * unit->unk13;
    unit->unk1A += (GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk8 / 20 + 3) * unit->unk13;
    unit->unk1E += ((s16)(GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unkC * 8 / 100) + 2) * unit->unk14;
    for (i = 0; i < 6; i++) {
        if (unit->sobi[i].ichi != 0xFFFF) {
            /* equip record, addressed as the fixed data moved by the record offset (as GLB_PARTS) */
            equip = (GlbFixedData *)((u8 *)GLB_GetFixedData() + GLB_ITEM(unit->sobi[i].itemNo)->infoNo * sizeof(GlbEquipInfo));
            unit->unk18 += equip->equip[0].unk8;
            unit->unk1C += equip->equip[0].unkA;
            unit->unk1E += equip->equip[0].unkC;
        }
    }
}

/* from ovl/bmap/work/port/GLB_SetCharaUnitSobiIchi.c */
/* Decides the mount position (sobi ichi) of the equipment in one slot of a unit. */
void GLB_SetCharaUnitSobiIchi(GlbCharaUnit *unit, s32 slot)
{
    u16 ichi;
    u16 equipNo;
    s32 i;

    if (unit->sobi[slot].itemNo == 0xFFFF) {
        unit->sobi[slot].ichi = 0xFFFF;
        return;
    }
    equipNo = GLB_ITEM(unit->sobi[slot].itemNo)->infoNo;
    switch (GLB_GetFixedData()->equip[equipNo].unkE) {
    case 0:
        ichi = 0;
        break;
    case 1:
        ichi = 1;
        break;
    case 2:
        ichi = 2;
        break;
    case 3:
        ichi = 4;
        for (i = 0; i < 6; i++) {
            if (unit->sobi[i].itemNo != 0xFFFF && unit->sobi[i].ichi == 4) {
                ichi = 3;
                break;
            }
        }
        break;
    case 4:
        ichi = 4;
        break;
    case 5:
        ichi = 5;
        if (GLB_GetFixedData()->equip[equipNo].unkF < 5 || GLB_GetFixedData()->equip[equipNo].unkF == 0x23) {
            ichi = 0;
        }
        if ((u8)(GLB_GetFixedData()->equip[equipNo].unkF - 0x1F) < 4) {
            if (GLB_PARTS(unit->parts[4]).unkE == unit->sobi[slot].itemNo) {
                if (GLB_PARTS(unit->parts[3]).unkE == unit->sobi[slot].itemNo) {
                    ichi = 4;
                    for (i = 0; i < 6; i++) {
                        if (unit->sobi[i].itemNo != 0xFFFF && unit->sobi[i].ichi == 4) {
                            ichi = 3;
                            break;
                        }
                    }
                } else {
                    ichi = 4;
                }
            } else if (GLB_PARTS(unit->parts[3]).unkE == unit->sobi[slot].itemNo) {
                ichi = 3;
            }
        }
        break;
    }
    unit->sobi[slot].ichi = ichi;
}

/* from ovl/bmap/work/port/GLB_SetCharaUnitExSobi.c */
/* Puts the extra equipment that comes with the unit's body parts (parts 3, 4 and 0) into its sub equipment slots. */
void GLB_SetCharaUnitExSobi(LdmsUnitModel *unit)
{
    s32 i;
    u16 exSobi;

    exSobi = GLB_PARTS_EXSOBI(GLB_ITEM_INFONO_OF(unit->parts[3]));
    if (exSobi != 0xFFFF) {
        if (exSobi == 0x260) {
            for (i = 0; i < 6 && !(unit->sub[i].kind == 0 && unit->sub[i].id < 0x261); i++) {
                if (unit->sub[i].kind == 0xFFFF || (u32)(unit->sub[i].id - 0x261) < 9) {
                    unit->sub[i].kind = 0;
                    unit->sub[i].id = exSobi;
                    break;
                }
            }
        } else {
            for (i = 0; i < 6 && unit->sub[i].kind != 3; i++) {
                if (unit->sub[i].kind == 0xFFFF) {
                    unit->sub[i].kind = 3;
                    unit->sub[i].id = exSobi;
                    break;
                }
            }
        }
    }
    exSobi = GLB_PARTS_EXSOBI(GLB_ITEM_INFONO_OF(unit->parts[4]));
    if (exSobi != 0xFFFF) {
        for (i = 0; i < 6 && unit->sub[i].kind != 4; i++) {
            if (unit->sub[i].kind == 0xFFFF) {
                unit->sub[i].kind = 4;
                unit->sub[i].id = exSobi;
                break;
            }
        }
    }
    exSobi = GLB_PARTS_EXSOBI(GLB_ITEM_INFONO_OF(unit->parts[0]));
    if (exSobi != 0xFFFF) {
        for (i = 0; i < 6; i++) {
            if (unit->sub[i].kind == 0xFFFF) {
                unit->sub[i].kind = 5;
                unit->sub[i].id = exSobi;
                break;
            }
        }
    }
}

/* from ovl/bmap/work/port/GLB_CheckItemAdd.c */
/* Returns 1 when the item may be added to the inventory (0 for ids 0x261-0x26A and equipment of joint type 5). */
s32 GLB_CheckItemAdd(s32 itemNo)
{
    GlbItemRow *item = GLB_ITEM_ROW(itemNo);

    if (GLB_ITEM_KIND(item) == 1) {
        if ((u32)(itemNo - 0x261) < 10) {
            return 0;
        }
        if (GLB_EQUIP_JOINT(GLB_ITEM_INFONO(item)) == 5) {
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GMENU_GetNeedECAP);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GMENU_WinOpen);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GMENU_WinSuspendON);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GMENU_WinSuspendOFF);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GMENU_WinDispON_OFF);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GMENU_WinClose);

/* from ovl/bmap/work/port/GMENU_WinIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 GMENU_WinIsEnd(void)
{
    return D_00630EA8 == 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GMENU_WinGetInfo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GMENU_WinUpdate);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053DED0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053E8B8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053E998);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_SetFGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_EndFGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_OpenBigFGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_CloseBigFGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_GetJotaiBigFGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_SetPadBigFGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_OpenSmallFGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_CloseSmallFGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_SetDGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_EndDGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_OpenBigDGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_CloseBigDGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_GetJotaiBigDGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_SetPadBigDGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_OpenSmallDGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", GM_CloseSmallDGMap);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00540CF8);

/* from ovl/bmap/work/port/func_00540E00.c */
/* Returns the address of a section of a global data file from its offset table (offset rounded down to 4 bytes). */
u8 *func_00540E00(void *data, s32 index)
{
    return (u8 *)data + (((u32 *)data)[(u8)index + 3] >> 2 << 2);
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00540E20);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00541390);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005414B8);

/* from ovl/bmap/work/port/func_00541558.c */
/* Returns 1 (and deletes the task) once the memory card check has finished. */
s32 func_00541558(void)
{
    McCheckWork *work = (McCheckWork *)D_00630F58->state;

    if (work->isEnd == 1) {
        SYS_DelTask(D_00630F58);
        D_00630F58 = NULL;
        return 1;
    }
    return 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005415A0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005415D0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005418F8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005419B0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00541CB8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00542068);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00542100);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00542330);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00542C58);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00543518);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00543588);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00545EC0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005473E0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00547440);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00547518);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00547EC8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005480E8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005481B8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00548390);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MapNaibu_AcidJikko);

/* from ovl/bmap/work/port/BIT_ADDSUM.c */
/* Scrambles size bytes of src with key into work (key, data, 16-bit sum) and packs that into 255-byte blocks with a sum byte each. */
s32 BIT_ADDSUM(u16 *src, u8 *work, u8 *dst, s32 size, u16 key)
{
    s32 i;
    s32 j;
    s32 sum;
    s32 total;
    s32 blocks;
    s32 len;
    u16 offset;
    u16 *in;
    u16 *wp;
    u8 *bp;

    /* word count first, later the payload size (key + data + sum, word aligned) */
    total = size / 2;
    total += size & 1;
    in = src;
    offset = 0;
    *(u16 *)work = key;
    wp = (u16 *)(work + 2);
    for (i = 0; i < total; i++) {
        *wp++ = *in++ ^ (key + offset);
        offset += 2;
    }
    bp = work + 2;
    sum = 0;
    for (i = 0; i < size; i++) {
        sum += *bp++;
    }
    total = size & 1;
    total = (total == 0) ? size + 4 : size + 5;
    *wp = sum;
    if (total % 255 == 0) {
        blocks = total / 255;
    } else {
        blocks = total / 255 + 1;
    }
    for (i = 0; i < blocks; i++) {
        if (total / ((i + 1) * 255) != 0) {
            len = 255;
        } else {
            len = total % 255;
        }
        bp = dst;
        for (j = 0; j < 255; j++) {
            if (j < len) {
                *dst = *work++;
            } else {
                *dst = 0;
            }
            dst++;
        }
        sum = 0;
        for (j = 0; j < 255; j++) {
            sum += *bp++;
        }
        *dst++ = sum;
    }
    return 1;
}

/* from ovl/bmap/work/port/BIT_CHKSUM.c */
/* Verifies the 255-byte blocks of src, unpacks them into work, checks the 16-bit sum and unscrambles size bytes into dst. */
s32 BIT_CHKSUM(u8 *src, u8 *work, u16 *dst, s32 size)
{
    s32 i;
    s32 j;
    s32 sum;
    s32 total;
    s32 packed;
    s32 offset;
    s32 ret;
    s32 words;
    u16 key;
    u16 *kp;
    u8 *bp;
    u8 *wp;

    /* size of the packed data: 256 bytes (255 + sum byte) per block of the size + 4 payload bytes */
    packed = (((size + 4) % 255 == 0) ? (size + 4) / 255 : (size + 4) / 255 + 1) * 256;
    total = ((size & 1) == 0) ? size + 4 : size + 5;
    bp = src;
    for (i = 0; i < packed / 256; i++) {
        sum = 0;
        for (j = 0; j < 255; j++) {
            sum += *bp++;
        }
        ret = -1; /* set before the test: the compiler reuses this -1 for the division below */
        if ((sum & 0xFF) != *bp++) {
            return ret;
        }
    }
    bp = src;
    wp = work;
    sum = 0;
    for (i = 0; i < packed / 256; i++) {
        for (j = 0; j < 255; j++) {
            *wp++ = *bp++;
            sum++;
            if (sum >= total) {
                break;
            }
        }
        bp++;
    }
    /* 16-bit sum over the scrambled data, stored after it (word aligned) */
    wp = work + 2;
    sum = 0;
    for (i = 0; i < size; i++) {
        sum += *wp++;
    }
    wp += size & 1;
    if ((sum & 0xFFFF) != *(u16 *)wp) {
        return -1;
    }
    kp = (u16 *)work;
    key = *kp++;
    words = size / 2;
    words += size & 1;
    offset = 0;
    for (i = 0; i < words; i++) {
        *dst++ = *kp++ ^ (key + offset);
        offset += 2;
    }
    return 1;
}

/* from ovl/bmap/work/port/SL_StartGameDataLoad.c */
/* Registers the game-data load task and clears its work and the load globals. */
void SL_StartGameDataLoad(void)
{
    SlLoadWork *work;

    D_00632448 = SYS_RgstTask(func_0054BF50, sizeof(SlLoadWork), 0xFF);
    work = (SlLoadWork *)D_00632448->state;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_00632458 = 0;
    D_0063245C = 0;
    D_00633108 = 0;
    SYS_SetValResetKyokaFlag(0);
}

/* from ovl/bmap/work/port/SL_GetGameDataLoadStat.c */
/* Returns the status of the game-data load task. */
s32 SL_GetGameDataLoadStat(void)
{
    return ((SlLoadWork *)D_00632448->state)->stat;
}

/* from ovl/bmap/work/port/SL_GameDataLoadPadOn.c */
/* Suspends the item sort window (sets the flag at 0x10, named closing in the shared struct). */
void SL_GameDataLoadPadOn(void)
{
    ((ItemSortWinWork *)D_00632448->state)->closing = 1;
}

/* from ovl/bmap/work/port/SL_EndGameDataLoad.c */
/* Deletes the game-data load task and allows soft reset again. */
void SL_EndGameDataLoad(void)
{
    SYS_DelTask(D_00632448);
    D_00632448 = NULL;
    SYS_SetValResetKyokaFlag(1);
}

/* from ovl/bmap/work/port/SL_StartSaveKakunin.c */
/* Registers the save confirmation task, forbids soft reset and stops the play-time counter. */
void SL_StartSaveKakunin(void)
{
    SlKakuninWork *work;

    D_00632444 = SYS_RgstTask(func_0054C8B0, sizeof(SlKakuninWork), 0xFF);
    work = (SlKakuninWork *)D_00632444->state;
    work->unkC = 1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_00633108 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", SL_SaveKakuninPadOn);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", SL_GetSaveKakuninStat);

/* from ovl/bmap/work/port/SL_EndSaveKakunin.c */
/* Unlinks the save confirmation's 2D primitives, deletes its task and restarts the play-time counter. */
void SL_EndSaveKakunin(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6BF);
        B3D_UnLink2DDrawPrim(i + 0x6C1);
        B3D_UnLink2DDrawPrim(i + 0x6C3);
    }
    B3D_UnLink2DDrawPrim(0x6C5);
    SYS_DelTask(D_00632444);
    D_00632444 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}

/* from ovl/bmap/work/port/SL_StartGameDataSave.c */
/* Starts the save-game screen task and stops the play-time counter while it runs. */
void SL_StartGameDataSave(s16 arg0, s16 arg1)
{
    SlSaveWork *work;
    Task *task;

    task = SYS_RgstTask(func_0054CF08, sizeof(SlSaveWork), 0xFF);
    work = (SlSaveWork *)task->state;
    D_00632448 = task;
    work->unk22 = arg1;
    work->unk20 = arg0;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->unk0 = 0;
    D_00632458 = 0;
    D_0063245C = 0;
    D_00633108 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}

/* from ovl/bmap/work/port/SL_GetGameDataSaveStat.c */
/* Returns the status of the game-data load task. */
s32 SL_GetGameDataSaveStat(void)
{
    return ((SlLoadWork *)D_00632448->state)->stat;
}

/* from ovl/bmap/work/port/SL_GameDataSavePadOn.c */
/* Suspends the item sort window (sets the flag at 0x10, named closing in the shared struct). */
void SL_GameDataSavePadOn(void)
{
    ((ItemSortWinWork *)D_00632448->state)->closing = 1;
}

/* from ovl/bmap/work/port/SL_EndGameDataSave.c */
/* Deletes the save screen task and restarts the play-time counter. */
void SL_EndGameDataSave(void)
{
    SYS_DelTask(D_00632448);
    D_00632448 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}

/* from ovl/bmap/work/port/SL_SlotSosaDispOn.c */
/* Turns on the slot operation guide display. */
void SL_SlotSosaDispOn(void)
{
    D_00633108 = 1;
}

/* from ovl/bmap/work/port/func_00548B70.c */
/* Starts the black full-screen fade panel (prim 0x71C): fadeOut != 0 starts opaque and fades out, 0 fades in. */
void func_00548B70(s8 fadeOut)
{
    Task *task;
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    task = SYS_RgstTask(func_00548C80, sizeof(SlFadeWork), 0xFF);
    work = (SlFadeWork *)task->state;
    D_00632454 = task;
    work->done = 0;
    prim = B3D_Get2DDrawPrim(0x71C);
    prim->unk8 = 0xF81;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 0xFF;
    prim->unkF = 3;
    prim->color.r = 0;
    prim->color.g = 0;
    prim->color.b = 0;
    prim->unk28 = -1;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x200;
    prim->unk30 = 0x1C0;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x71C);
    if (fadeOut == 0) {
        prim->color.a = 0;
        work->mode = 1;
        work->alpha = 0;
    } else {
        prim->color.a = 0xFF;
        work->alpha = 0xFF;
        work->mode = 0;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00548C80);

/* from ovl/bmap/work/port/func_00548D18.c */
/* If the fade has finished, removes the fade panel and its task and returns 1; otherwise returns 0. */
s32 func_00548D18(void)
{
    if (((SlFadeWork *)D_00632454->state)->done != 1) {
        return 0;
    }
    B3D_UnLink2DDrawPrim(0x71C);
    SYS_DelTask(D_00632454);
    D_00632454 = NULL;
    return 1;
}

/* from ovl/bmap/work/port/func_00548D68.c */
/* Loads the save screen's three textures from file fileNo and sets up the background quad and the bar/line prims. */
void func_00548D68(u16 fileNo)
{
    B3dRGBA colors[4] = { { 0xBE, 0xB7, 0xB1, 0xFF }, { 0x79, 0x6A, 0x5C, 0xFF }, { 0xBE, 0xB7, 0xB1, 0xFF }, { 0x79, 0x6A, 0x5C, 0xFF } };
    s32 handle;
    void *data;
    B3d2DDrawPrim *back;
    B3d2DDrawQuad *quad;
    s32 i;

    handle = FIFO_GetHandle(DISC_GetFifoId(fileNo));
    FIFO_LockMemory(handle);
    data = FIFO_GetAddress(handle);
    B3D_SetImageTexture(func_0054BF30(data, 0), 1, 0, -1, 0x40);
    B3D_SetImageTexture(func_0054BF30(data, 1), 1, 0, -1, 0x41);
    B3D_SetImageTexture(func_0054BF30(data, 2), 1, 0, -1, 0x42);
    FIFO_UnLockMemory(handle);
    FIFO_OpenMemory(handle);

    back = B3D_Get2DDrawPrim(0x6CA);
    quad = (B3d2DDrawQuad *)back;
    back->unk8 = 0x4F81;
    back->unkC = 3;
    back->unkD = 1;
    back->unkE = 0;
    back->unkF = 3;
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = colors[i].r;
        quad->colors[i].g = colors[i].g;
        quad->colors[i].b = colors[i].b;
        quad->colors[i].a = colors[i].a;
    }
    quad->u[0] = 0;
    quad->u[1] = 0x200;
    quad->u[2] = 0x200;
    quad->u[3] = 0;
    quad->v[0] = 0;
    quad->v[1] = 0;
    quad->v[2] = 0x1C0;
    quad->v[3] = 0x1C0;
    quad->x[0] = 0.0f;
    quad->x[1] = 512.0f;
    quad->x[2] = 512.0f;
    quad->x[3] = 0.0f;
    quad->y[0] = 0.0f;
    quad->y[1] = 0.0f;
    quad->y[2] = 448.0f;
    quad->y[3] = 448.0f;
    quad->z[0] = 0.0f;
    quad->z[1] = 0.0f;
    quad->z[2] = 0.0f;
    quad->z[3] = 0.0f;
    quad->unk98 = 0x40;
    B3D_Link2DDrawPrim(0x6CA);

    for (i = 0; i < 2; i++) {
        B3d2DDrawPrim *bar = B3D_Get2DDrawPrim(i + 0x6CB);

        bar->unk8 = 0xF81;
        bar->unkC = 3;
        bar->unkD = 1;
        bar->unkE = 1;
        bar->unkF = 3;
        bar->color.r = 5;
        bar->color.g = 5;
        bar->color.b = 5;
        bar->color.a = 0xFF;
        bar->unk28 = -1;
        bar->unk2A = 0;
        bar->unk2C = 0;
        bar->unk2E = 0x200;
        bar->unk30 = 0x45 - i * 0x20;
        bar->unk32 = 0;
        bar->unk34 = 0;
        bar->unk38 = 1.0f;
        bar->unk3C = 0;
        bar->x = 1.0f;
        bar->y = i * 0x19B;
        bar->unk48 = 0.0f;
        B3D_Link2DDrawPrim(i + 0x6CB);
    }

    for (i = 0; i < 2; i++) {
        B3d2DDrawPrim *line = B3D_Get2DDrawPrim(i + 0x6CD);

        line->unk8 = 0xF81;
        line->unkC = 3;
        line->unkD = 1;
        line->unkE = 2;
        line->unkF = 3;
        line->color.r = 0x5F;
        line->color.g = 0x32;
        line->color.b = 0x2B;
        line->color.a = 0xFF;
        line->unk28 = -1;
        line->unk2A = 0;
        line->unk2C = 0;
        line->unk2E = 0x200;
        line->unk30 = 2;
        line->unk32 = 0;
        line->unk34 = 0;
        line->unk38 = 1.0f;
        line->unk3C = 0;
        line->x = 0.0f;
        line->y = 0x3C + i * 0x172;
        line->unk48 = 0.0f;
        B3D_Link2DDrawPrim(i + 0x6CD);
    }
}

/* from ovl/bmap/work/port/func_00549118.c */
/* Removes the save screen background prims (0x6CA-0x6CE) and deletes its three textures. */
void func_00549118(void)
{
    s32 i;

    B3D_UnLink2DDrawPrim(0x6CA);
    for (i = 0; i < 2; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6CB);
    }
    for (i = 0; i < 2; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6CD);
    }
    B3D_DelTexture(0x40);
    B3D_DelTexture(0x41);
    B3D_DelTexture(0x42);
}

/* from ovl/bmap/work/port/func_00549190.c */
/* Marks all 16 save file entries as unused (slot 0xFF). */
void func_00549190(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        D_00632760[i].slot = 0xFF;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005491C8);

/* from ovl/bmap/work/port/func_00549200.c */
/* Save file list state machine: finds the save directories on the memory card, checks the files of each
   one and reads its header. Returns 0 while busy, 1 when done and -1 when there is no card. */
s32 func_00549200(void)
{
    s32 ret;
    s32 i;
    s32 blocks;
    s32 count;
    s32 slot;
    char *name;

    switch (D_005937F8) {
    case 0:
        func_00549190();
        func_005491C8();
        D_00632C70 = 0;
        strcpy(D_00632C30, "/BASLUS-21270G*");
        D_005937F8 = 1;
        break;
    case 1:
        ret = MC_GetDir(D_00632C30, 0x10, D_00631300);
        if (ret > 0) {
            D_00632C70 = ret;
            for (i = 0; i < D_00632C70; i++) {
                strcpy(D_00632760[i].path, "/");
                strcat(D_00632760[i].path, D_00631300[i].name);
                D_00632760[i].year = D_00631300[i].modified.year;
                D_00632760[i].month = D_00631300[i].modified.month;
                D_00632760[i].day = D_00631300[i].modified.day;
                D_00632760[i].hour = D_00631300[i].modified.hour;
                D_00632760[i].min = D_00631300[i].modified.min;
                D_00632760[i].sec = D_00631300[i].modified.sec;
                D_00632760[i].slot = slot; /* not set yet here in the original either; case 2 fills it in */
            }
            D_00631B40 = 0;
            D_005937F8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_005937F8 = 0;
            return 1;
        } else if (ret == -2 || ret == -1) {
            D_005937F8 = 0;
            return -1;
        }
        break;
    case 2:
        strcpy((char *)D_00631B00, D_00632760[D_00631B40].path);
        strcat((char *)D_00631B00, "/*");
        slot = (D_00631B00[0x10] - '0') * 10 + (D_00631B00[0x11] - '0');
        D_005937F8 = 3;
        D_00632760[D_00631B40].slot = slot;
        break;
    case 3:
        ret = MC_GetDir((char *)D_00631B00, 6, D_00631700);
        if (ret > 0) {
            blocks = 0;
            for (i = 0; i < ret; i++) {
                blocks += (D_00631700[i].size + 0x3FF) >> 10;
            }
            blocks += (ret - 1) / 2;
            blocks += 2;
            if (blocks != 0x5E) {
                D_00632480[D_00631B40].unk0 = 0xFF;
                D_00631B40++;
                if (D_00631B40 >= D_00632C70) {
                    D_005937F8 = 0;
                    return 1;
                }
                D_005937F8 = 2;
            } else {
                count = 0;
                for (i = 0; i < ret; i++) {
                    name = D_00631700[i].name;
                    if (strncmp(name, "BASLUS-21270G", 13) == 0 && D_00631700[i].size == 0xF200) {
                        count++;
                    }
                    if (strncmp(name, "icon.sys", 8) == 0 && D_00631700[i].size == 0x3C4) {
                        count++;
                    }
                    if (strncmp(name, "pad.bin", 7) == 0 && D_00631700[i].size == 0x400) {
                        count++;
                    }
                    if (strncmp(name, "user.ico", 8) == 0 && D_00631700[i].size == 0x6A96) {
                        count++;
                    }
                }
                if (count == 4 && ret == 6) {
                    strcpy((char *)D_00631B00, D_00632760[D_00631B40].path);
                    strcat((char *)D_00631B00, "/");
                    strcat((char *)D_00631B00, "pad.bin");
                    D_005937F8 = 4;
                } else {
                    D_00632480[D_00631B40].unk0 = 0xFF;
                    D_00631B40++;
                    if (D_00631B40 >= D_00632C70) {
                        D_005937F8 = 0;
                        return 1;
                    }
                    D_005937F8 = 2;
                }
            }
        } else if (ret == -4 || ret == -3) {
            D_00632480[D_00631B40].unk0 = 0xFF;
            D_00631B40++;
            if (D_00631B40 >= D_00632C70) {
                D_005937F8 = 0;
                return 1;
            }
            D_005937F8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_005937F8 = 0;
            D_00632C70 = 0;
            return -1;
        }
        break;
    case 4:
        ret = MC_Read((char *)D_00631B00, (u8 *)&D_00632480[D_00631B40], sizeof(SlFileHead));
        if (ret == 1) {
            D_00631B40++;
            if (D_00631B40 >= D_00632C70) {
                D_005937F8 = 0;
                return 1;
            }
            D_005937F8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_00632480[D_00631B40].unk0 = 0xFF;
            D_00631B40++;
            if (D_00631B40 >= D_00632C70) {
                D_005937F8 = 0;
                return 1;
            }
            D_005937F8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_005937F8 = 0;
            D_00632C70 = 0;
            return -1;
        }
        break;
    }
    return 0;
}

/* from ovl/bmap/work/port/func_00549748.c */
/* Sorts the save file entries and their headers by save slot number; unused slots become empty. */
void func_00549748(void)
{
    SlSaveFileEntry entries[16];
    SlFileHead headers[16];
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        entries[i].slot = 0xFF;
        headers[i].unk0 = 0xFE;
    }
    /* i is the save slot here, j the directory index */
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            if (D_00632760[j].slot == i) {
                entries[i] = D_00632760[j];
                headers[i] = D_00632480[j];
            }
        }
    }
    for (i = 0; i < 16; i++) {
        D_00632760[i] = entries[i];
        D_00632480[i] = headers[i];
    }
}

/* from ovl/bmap/work/port/func_00549A80.c */
/* Registers the memory card slot selection task and sets up its work. */
void func_00549A80(void)
{
    SlPortSelWork *work;

    D_0063244C = SYS_RgstTask(func_00549B30, sizeof(SlPortSelWork), 0xFF);
    work = (SlPortSelWork *)D_0063244C->state;
    work->cursor = D_00632458;
    work->state = 0;
    work->result = 0;
    work->done = 0;
    work->slot = D_0063245C;
}

/* from ovl/bmap/work/port/func_00549AD8.c */
/* When the memory card slot selection task is done, returns its result in *result, deletes the task and returns 1. */
s32 func_00549AD8(s32 *result)
{
    SlPortSelWork *work;

    work = (SlPortSelWork *)D_0063244C->state;
    if (work->done == 1) {
        *result = work->result;
        SYS_DelTask(D_0063244C);
        D_0063244C = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/bmap/work/port/func_00549B30.c */
/* Task of the memory card slot selection: two windows and a cursor quad, up/down moves, circle picks the port, cross cancels. */
void func_00549B30(Task *task)
{
    SlPortSelWork *work = (SlPortSelWork *)task->state;
    B3d2DQuadPrim *prim;
    s32 i;

    switch (work->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            D_00632C78[i].unk0 = 3;
            D_00632C78[i].unk4 = i * 5 + 0x6CF;
            D_00632C78[i].unkC = i * 0x40 + 0x50;
            D_00632C78[i].unk8 = 0x28;
            D_00632C78[i].unk10 = 0xCE;
            D_00632C78[i].unk14 = 0x28;
            D_00632C78[i].unk18 = 0xFF;
            D_00632C78[i].unk1C = 0xFF;
            D_00632C78[i].unk20 = 1;
            D_00632C78[i].unk38 = D_00632CF8[i];
            D_00632C78[i].unk3C = D_00632D88[i];
            func_6A1410(&D_00632C78[i]);
            func_6A1AB0(&D_00632C78[i]);
        }
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6D9);
        prim->unk8 = 0x4F85;
        prim->unkD = 2;
        prim->unkE = 0xA;
        prim->unkC = 3;
        prim->unkF = 3;
        for (i = 0; i < 4; i++) {
            prim->colors[i].r = D_005937A8[i].r;
            prim->colors[i].g = D_005937A8[i].g;
            prim->colors[i].b = D_005937A8[i].b;
            prim->colors[i].a = D_005937A8[i].a;
        }
        prim->x[3] = prim->x[0] = 42.0f;
        prim->x[2] = prim->x[1] = 244.0f;
        prim->y[1] = prim->y[0] = work->cursor * 0x40 + 0x52;
        prim->y[3] = prim->y[2] = prim->y[0] + 36.0f;
        prim->q[0] = 0.0f;
        prim->q[1] = 0.0f;
        prim->q[2] = 0.0f;
        prim->q[3] = 0.0f;
        prim->unk98 = -1;
        B3D_Link2DDrawPrim(0x6D9);
        work->state = 1;
        break;
    case 1:
        if (sys_padRepeat[0] & 0x1000) {
            work->cursor--;
            if (work->cursor < 0) {
                if (sys_padTrig[0] & 0x1000) {
                    work->cursor = 1;
                    SNDDRV_StartSound(0xFC);
                } else {
                    work->cursor = 0;
                }
            } else {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            work->cursor++;
            if (work->cursor >= 2) {
                if (sys_padTrig[0] & 0x4000) {
                    work->cursor = 0;
                    SNDDRV_StartSound(0xFC);
                } else {
                    work->cursor = 1;
                }
            } else {
                SNDDRV_StartSound(0xFC);
            }
        }
        if (sys_padTrig[0] & 0x20) {
            work->result = -1;
            work->state = 2;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            D_00632458 = work->cursor;
            D_0063245C = work->slot;
            MC_SetPort(D_00632458);
            MC_SetSlot(D_0063245C);
            work->result = 1;
            work->state = 2;
            SNDDRV_StartSound(0xFD);
        }
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6D9);
        prim->y[1] = prim->y[0] = work->cursor * 0x40 + 0x52;
        prim->y[3] = prim->y[2] = prim->y[0] + 36.0f;
        FSF_SetFont(0);
        FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0);
        FSF_SetPriority(5);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_MoveFocus(1, 60.0f, 89.0f);
        FSF_Print("MEMORY CARD slot 1");
        FSF_MoveFocus(1, 60.0f, 153.0f);
        FSF_Print("MEMORY CARD slot 2");
        if ((s8)D_00633108 == 1) {
            FSF_SetFont(1);
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0);
            FSF_SetPriority(5);
            FSF_SetFontColor(0xFF, 0xFF, 0, 0xFF);
            FSF_MoveFocus(1, 320.0f, 408.0f);
            FSF_Print("\x81\x9B button\x81\x46Save Done");
        }
        break;
    case 2:
        for (i = 0; i < 10; i++) {
            B3D_UnLink2DDrawPrim(i + 0x6CF);
        }
        B3D_UnLink2DDrawPrim(0x6D9);
        work->done = 1;
        work->state = 3;
        break;
    }
}

/* from ovl/bmap/work/port/func_0054A018.c */
/* Starts the save-file list task and puts the cursor on the newest file (or, when saving, on the file last used). */
void func_0054A018(s32 mode)
{
    SlFileListWork *work;
    s32 file;
    s32 i;

    D_00632450 = SYS_RgstTask(func_0054A918, sizeof(SlFileListWork), 0xFF);
    work = (SlFileListWork *)D_00632450->state;
    work->unk18 = 0xFF;
    work->state = 0;
    work->unk4 = 0;
    work->unk8 = 0;
    work->result = -1;
    work->mode = mode;
    if (mode == 0) {
        file = func_0054E8A0();
    } else {
        file = func_0054E8A0();
        if ((s8)SL_LAST_SAVE->slot != -1) {
            for (i = 0; i < 16; i++) {
                if (D_00632760[i].slot == (s8)SL_LAST_SAVE->slot) {
                    SlFileHead *head = &D_00632480[i];

                    if (SL_LAST_SAVE->unk2D2D == head->unk28
                        && SL_LAST_SAVE->unk2D2E == head->unk29
                        && SL_LAST_SAVE->unk2D2F == head->unk2A
                        && SL_LAST_SAVE->unk2D30 == head->unk2B
                        && SL_LAST_SAVE->unk2D31 == head->unk2C
                        && SL_LAST_SAVE->unk2D32 == head->unk2D) {
                        file = i;
                    }
                }
            }
        }
    }
    if (file >= 5) {
        work->top = file - 4;
        work->cursor = file - work->top;
        if (file + 1 < D_00632C71) {
            work->top++;
            work->cursor--;
        }
    } else {
        work->top = 0;
        work->cursor = file;
        if (file == 4 && file + 1 < D_00632C71) {
            work->top++;
            work->cursor--;
        }
    }
}

/* from ovl/bmap/work/port/func_0054A1D8.c */
/* Closes the save-file list: ends its five windows, unlinks its draw prims and deletes the task. */
void func_0054A1D8(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        func_6A1DE0(&D_00632DC8[i]);
    }
    for (i = 0; i < 5; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6F3);
    }
    for (i = 0; i < 20; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6F8);
    }
    B3D_UnLink2DDrawPrim(0x70C);
    for (i = 0; i < 5; i++) {
        B3D_UnLink2DDrawPrim(i + 0x70D);
    }
    for (i = 0; i < 10; i++) {
        B3D_UnLink2DDrawPrim(i + 0x712);
    }
    SYS_DelTask(D_00632450);
    D_00632450 = NULL;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0054A2C0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0054A308);

/* from ovl/bmap/work/port/func_0054A320.c */
/* Returns the index of the file under the cursor of the save-file list. */
s32 func_0054A320(void)
{
    SlFileListWork *work = (SlFileListWork *)D_00632450->state;

    return work->top + work->cursor;
}

/* from ovl/bmap/work/port/func_0054A340.c */
/* Makes the save-file list active again: clears its result and redraws its windows and prims at full brightness. */
void func_0054A340(void)
{
    SlFileListWork *work = (SlFileListWork *)D_00632450->state;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    s32 j;
    s32 k;

    work->state = 1;
    work->result = -1;
    work->unk18 = 0xFF;
    for (i = 0; i < 5 && i < D_00632C71; i++) {
        D_00632DC8[i].unk18 = work->unk18;
        func_6A1AB0(&D_00632DC8[i]);
    }
    for (i = 0; i < 5; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x6F3);
        prim->color.r = work->unk18 / 51;
        prim->color.g = work->unk18 / 51;
        prim->color.b = work->unk18 / 51;
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(i * 4 + 0x6F8 + j);
            for (k = 0; k < 4; k++) {
                quad->colors[k].r = D_005937B8[j][k].r * work->unk18 / 255;
                quad->colors[k].g = D_005937B8[j][k].g * work->unk18 / 255;
                quad->colors[k].b = D_005937B8[j][k].b * work->unk18 / 255;
            }
        }
    }
    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x70C);
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = D_005937A8[i].r * work->unk18 / 255;
        quad->colors[i].g = D_005937A8[i].g * work->unk18 / 255;
        quad->colors[i].b = D_005937A8[i].b * work->unk18 / 255;
    }
    for (i = 0; i < 5; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x70D);
        prim->color.r = work->unk18;
        prim->color.g = work->unk18;
        prim->color.b = work->unk18;
    }
    for (i = 0; i < 10; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x712);
        prim->color.r = work->unk18;
        prim->color.g = work->unk18;
        prim->color.b = work->unk18;
    }
}

/* from ovl/bmap/work/port/func_0054A630.c */
/* Makes the save-file list inactive: redraws its windows and prims at half brightness. */
void func_0054A630(void)
{
    SlFileListWork *work = (SlFileListWork *)D_00632450->state;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    s32 j;
    s32 k;

    work->state = 2;
    work->unk18 = 0x80;
    for (i = 0; i < 5 && i < D_00632C71; i++) {
        D_00632DC8[i].unk18 = work->unk18;
        func_6A1AB0(&D_00632DC8[i]);
    }
    for (i = 0; i < 5; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x6F3);
        prim->color.r = work->unk18 / 51;
        prim->color.g = work->unk18 / 51;
        prim->color.b = work->unk18 / 51;
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(i * 4 + 0x6F8 + j);
            for (k = 0; k < 4; k++) {
                quad->colors[k].r = D_005937B8[j][k].r * work->unk18 / 255;
                quad->colors[k].g = D_005937B8[j][k].g * work->unk18 / 255;
                quad->colors[k].b = D_005937B8[j][k].b * work->unk18 / 255;
            }
        }
    }
    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x70C);
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = D_005937A8[i].r * work->unk18 / 255;
        quad->colors[i].g = D_005937A8[i].g * work->unk18 / 255;
        quad->colors[i].b = D_005937A8[i].b * work->unk18 / 255;
    }
    for (i = 0; i < 5; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x70D);
        prim->color.r = work->unk18;
        prim->color.g = work->unk18;
        prim->color.b = work->unk18;
    }
    for (i = 0; i < 10; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x712);
        prim->color.r = work->unk18;
        prim->color.g = work->unk18;
        prim->color.b = work->unk18;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0054A918);

/* from ovl/bmap/work/port/func_0054BF30.c */
/* Returns the address of a section of a global data file from its offset table (offset rounded down to 4 bytes). */
u8 *func_0054BF30(void *data, s32 index)
{
    return (u8 *)data + (((u32 *)data)[(u8)index + 3] >> 2 << 2);
}

/* from ovl/bmap/work/port/func_0054BF50.c */
/* Game-data load screen task: loads the screen, asks for confirmation, checks the memory card, lists the files, reads the chosen one and closes. */
void func_0054BF50(Task *task)
{
    SlLoadWork *work = (SlLoadWork *)task->state;
    s32 result;
    s32 ret;
    s32 file;
    s32 handle;

    switch (work->state) {
    case 0:
        work->unk18 = _DISC_RegistReadFile(0x6489, 4, 0xFFFFFFFF);
        if (work->unk18 != -1) {
            work->state = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->unk18) == 1) {
            func_00548D68(0x6489);
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_00548B70(1);
            func_6A97A0(-1, NULL);
            work->state = 2;
        }
        break;
    case 2:
        if (func_00548D18() == 1) {
            work->state = 3;
        }
        break;
    case 3:
        if (work->padOn == 1) {
            work->state = 4;
        }
        break;
    case 4:
        func_00549A80();
        func_6A9B10(0x56, NULL);
        work->state = 5;
        break;
    case 5:
        if (func_00549AD8(&result) == 1) {
            if (result == 1) {
                func_6A9B10(-1, NULL);
                work->state = 6;
            } else {
                work->state = 0x18;
            }
        }
        break;
    case 6:
        MCW_OpenMcWindow(0);
        work->nextState = 7;
        work->state = 0x13;
        break;
    case 7:
        ret = MC_GetInfo(&D_00632460, &D_00632464, &D_00632468);
        if (ret == 1) {
            if (D_00632460 == 2) {
                if (D_00632468 == 1) {
                    work->state = 10;
                } else {
                    MCW_CloseMcWindow();
                    work->unk14 = 2;
                    work->nextState = 9;
                    work->state = 0x14;
                }
            } else {
                MCW_CloseMcWindow();
                work->unk14 = 1;
                work->nextState = 8;
                work->state = 0x14;
            }
        }
        break;
    case 8:
        if (MC_GetInfo(&D_00632460, NULL, NULL) == 1 && D_00632460 == 2) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x14;
        } else if (MCW_GetMcWindowKey() != -1) {
            MCW_CloseMcWindow();
            work->nextState = 4;
            work->retryState = 0x14;
            work->state = 0x15;
        }
        break;
    case 9:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            if (MCW_GetMcWindowKey() != -1) {
                MCW_CloseMcWindow();
                work->nextState = 4;
                work->retryState = 0x14;
                work->state = 0x15;
            }
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x14;
        } else if (ret == -2) {
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 8;
            work->state = 0x14;
        }
        break;
    case 10:
        ret = func_00549200();
        if (ret == 1) {
            if (D_00632C70 == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 2;
                work->nextState = 0xB;
                work->state = 0x14;
            } else {
                func_00549748();
                MCW_CloseMcWindow();
                work->nextState = 0xC;
                work->state = 0x14;
            }
        } else if (ret == -1) {
            work->state = 7;
        }
        break;
    case 11:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            if (MCW_GetMcWindowKey() != -1) {
                MCW_CloseMcWindow();
                work->nextState = 4;
                work->retryState = 0x14;
                work->state = 0x15;
            }
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x14;
        } else if (ret == -2) {
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 8;
            work->state = 0x14;
        }
        break;
    case 12:
        D_00632C71 = 0x10;
        func_0054A018(0);
        func_6A9B10(0x57, NULL);
        work->state = 0xD;
        break;
    case 13:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_0054A308();

            if (sel == 0) {
                file = func_0054A320();
                if (D_00632480[file].unk0 == 0xFF) {
                    SNDDRV_StartSound(0xFD);
                    func_0054A630();
                    MCW_OpenMcWindow(0xF);
                    work->nextState = 0xE;
                    work->state = 0x13;
                } else if (D_00632480[file].unk0 != 0xFE) {
                    SNDDRV_StartSound(0xFD);
                    func_0054A630();
                    D_00633107 = file;
                    strcpy(D_00631B48, D_00632760[file].path);
                    strcat(D_00631B48, D_00632760[file].path);
                    MC_InitSLSize();
                    MCW_OpenMcWindow(3);
                    work->nextState = 0xF;
                    work->state = 0x13;
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            } else if (sel == 1) {
                func_0054A1D8();
                func_6A9B10(-1, NULL);
                work->state = 4;
            }
        } else if (ret == -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x12;
        } else if (ret == -2) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_OpenMcWindow(1);
            work->nextState = 8;
            work->state = 0x13;
        }
        break;
    case 14:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            if (MCW_GetMcWindowKey() != -1) {
                func_0054A340();
                MCW_CloseMcWindow();
                work->nextState = 0xD;
                work->retryState = 0x14;
                work->state = 0x15;
            }
        } else if (ret == -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        } else if (ret == -2) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        }
        break;
    case 15:
        handle = FIFO_GetHandle(0xD837);
        ret = MC_Read(D_00631B48, FIFO_GetAddress(handle), 0xF200);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            func_0054E7B0();
            SL_LAST_SAVE->slot = D_00632760[D_00633107].slot;
            head = &D_00632480[D_00633107];
            SL_LAST_SAVE->unk2D2D = head->unk28;
            SL_LAST_SAVE->unk2D2E = head->unk29;
            SL_LAST_SAVE->unk2D2F = head->unk2A;
            SL_LAST_SAVE->unk2D30 = head->unk2B;
            SL_LAST_SAVE->unk2D31 = head->unk2C;
            SL_LAST_SAVE->unk2D32 = head->unk2D;
            MCW_CloseMcWindow();
            work->unk14 = 5;
            work->nextState = 0x10;
            work->state = 0x14;
        } else if (ret == -1 || ret == -3) {
            MCW_CloseMcWindow();
            work->unk14 = 4;
            work->nextState = 0x11;
            work->state = 0x14;
        } else if (ret == -2) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 8;
            work->state = 0x14;
        } else if (ret == -4) {
            MCW_CloseMcWindow();
            work->unk14 = 0xF;
            work->nextState = 0x11;
            work->state = 0x14;
        }
        break;
    case 16:
        if (MCW_GetMcWindowKey() != -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x16;
            work->state = 0x14;
        }
        break;
    case 17:
        if (MCW_GetMcWindowKey() != -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 0x14;
            work->nextState = 4;
            work->state = 0x15;
        }
        break;
    case 18:
        break;
    case 19:
        if (MCW_OpenMcWindowIsEnd() == 1) {
            work->state = work->nextState;
        }
        break;
    case 20:
        if (MCW_CloseMcWindowIsEnd() == 1) {
            if (work->unk14 != -1) {
                MCW_OpenMcWindow(work->unk14);
                work->unk14 = -1;
                work->state = 0x13;
            } else {
                work->state = work->nextState;
            }
        }
        break;
    case 21:
        if (MC_CheckConnect() != 0) {
            work->state = work->retryState;
        }
        break;
    case 22:
        func_00548B70(0);
        func_6AA008();
        work->state = 0x17;
        break;
    case 23:
        if (func_00548D18() == 1 && func_6AA020() == 1) {
            func_00549118();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 1;
            work->state = 0x1A;
        }
        break;
    case 24:
        func_00548B70(0);
        func_6AA008();
        work->state = 0x19;
        break;
    case 25:
        if (func_00548D18() == 1 && func_6AA020() == 1) {
            func_00549118();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 2;
            work->state = 0x1A;
        }
        break;
    }
}

/* from ovl/bmap/work/port/func_0054C8B0.c */
/* Task of the "save your progress?" confirmation: builds its bars, lines and cursor, moves the cursor and reports Yes/No. */
void func_0054C8B0(Task *task)
{
    B3dRGBA cursorColors[4] = { { 0x00, 0x21, 0x98, 0xFF }, { 0x28, 0x2A, 0x7B, 0xFF }, { 0x28, 0x2A, 0x7B, 0xFF }, { 0x00, 0x21, 0x98, 0xFF } };
    f32 leftAlpha[4] = { 0.0f, 128.0f, 128.0f, 0.0f };
    f32 rightAlpha[4] = { 128.0f, 0.0f, 0.0f, 128.0f };
    SlKakuninWork *work = (SlKakuninWork *)task->state;
    B3d2DQuadPrim *quad;
    s32 i;
    s32 j;
    s16 lineSpace;

    switch (work->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            B3d2DDrawPrim *bar = B3D_Get2DDrawPrim(i + 0x6BF);

            bar->unk8 = 0xF81;
            bar->unkC = 3;
            bar->unkD = 1;
            bar->unkE = 1;
            bar->unkF = 3;
            bar->color.r = 5;
            bar->color.g = 5;
            bar->color.b = 5;
            bar->color.a = 0xFF;
            bar->unk28 = -1;
            bar->unk2A = 0;
            bar->unk2C = 0;
            bar->unk2E = 0x200;
            bar->unk30 = 0xE0;
            bar->unk32 = 0;
            bar->unk34 = 0;
            bar->unk38 = 1.0f;
            bar->unk3C = 0;
            bar->x = 0.0f;
            bar->y = i * 0xE0;
            bar->unk48 = 0.0f;
            B3D_Link2DDrawPrim(i + 0x6BF);
        }

        for (i = 0; i < 2; i++) {
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x6C1);
            quad->unk8 = 0x4F85;
            quad->unkC = 3;
            quad->unkD = 1;
            quad->unkE = 2;
            quad->unkF = 3;
            for (j = 0; j < 4; j++) {
                quad->colors[j].r = 0;
                quad->colors[j].g = 0x5C;
                quad->colors[j].b = 0xCD;
                quad->colors[j].a = leftAlpha[j];
            }
            quad->x[0] = 0.0f;
            quad->x[1] = 256.0f;
            quad->x[2] = quad->x[1];
            quad->x[3] = quad->x[0];
            quad->y[0] = i * 0xA0 + 0x6A;
            quad->y[1] = quad->y[0];
            quad->y[2] = quad->y[0] + 2.0f;
            quad->y[3] = quad->y[2];
            quad->q[0] = 0.0f;
            quad->q[1] = 0.0f;
            quad->q[2] = 0.0f;
            quad->q[3] = 0.0f;
            quad->unk98 = -1;
            B3D_Link2DDrawPrim(i + 0x6C1);

            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x6C3);
            quad->unk8 = 0x4F85;
            quad->unkC = 3;
            quad->unkD = 1;
            quad->unkE = 2;
            quad->unkF = 3;
            for (j = 0; j < 4; j++) {
                quad->colors[j].r = 0;
                quad->colors[j].g = 0x5C;
                quad->colors[j].b = 0xCD;
                quad->colors[j].a = rightAlpha[j];
            }
            quad->x[0] = 256.0f;
            quad->x[1] = 512.0f;
            quad->x[2] = quad->x[1];
            quad->x[3] = quad->x[0];
            quad->y[0] = i * 0xA0 + 0x6A;
            quad->y[1] = quad->y[0];
            quad->y[2] = quad->y[0] + 2.0f;
            quad->y[3] = quad->y[2];
            quad->q[0] = 0.0f;
            quad->q[1] = 0.0f;
            quad->q[2] = 0.0f;
            quad->q[3] = 0.0f;
            quad->unk98 = -1;
            B3D_Link2DDrawPrim(i + 0x6C3);
        }

        quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C5);
        quad->unk8 = 0x4F84;
        quad->unkC = 3;
        quad->unkD = 2;
        quad->unkE = 10;
        quad->unkF = 3;
        for (i = 0; i < 4; i++) {
            quad->colors[i].r = cursorColors[i].r;
            quad->colors[i].g = cursorColors[i].g;
            quad->colors[i].b = cursorColors[i].b;
            quad->colors[i].a = cursorColors[i].a;
        }
        quad->x[0] = 100.0f;
        quad->x[1] = 180.0f;
        quad->x[2] = quad->x[1];
        quad->x[3] = quad->x[0];
        quad->y[0] = work->unkC * 24 + 200;
        quad->y[1] = quad->y[0];
        quad->y[2] = quad->y[0] + 24.0f;
        quad->y[3] = quad->y[2];
        quad->q[0] = 0.0f;
        quad->q[1] = 0.0f;
        quad->q[2] = 0.0f;
        quad->q[3] = 0.0f;
        quad->unk98 = -1;
        B3D_Link2DDrawPrim(0x6C5);
        work->state = 1;
        break;
    case 1:
        if (work->padOn == 1) {
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C5);
            quad->unk8 |= 1;
            work->state = 2;
        }
        break;
    case 2:
        if (sys_padRepeat[0] & 0x5000) {
            work->unkC = (work->unkC + 1) & 1;
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C5);
            quad->y[0] = work->unkC * 24 + 200;
            quad->y[1] = quad->y[0];
            quad->y[2] = quad->y[0] + 24.0f;
            quad->y[3] = quad->y[2];
            SNDDRV_StartSound(0xFC);
        }
        if (sys_padTrig[0] & 0x20) {
            work->stat = 2;
            work->state = 3;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            if (work->unkC == 0) {
                work->stat = 1;
                SNDDRV_StartSound(0xFD);
            } else {
                work->stat = 2;
                SNDDRV_StartSound(0xFE);
            }
            work->state = 3;
        }
        break;
    }

    FSF_SetFont(0);
    FSF_SetDispArea(100, 132, 512, 448, 0);
    FSF_SetPriority(5);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_MoveFocus(1, 0.0f, 0.0f);
    lineSpace = FSF_SetLineSpace(24);
    FSF_Print("Do you want to save your game progress?\n\n\n  Yes\n  No");
    FSF_SetLineSpace(lineSpace);
}

/* from ovl/bmap/work/port/func_0054CF08.c */
/* Game-data save screen task: loads the screen, asks for confirmation, checks/formats the memory card, lists the files, writes the chosen one and closes. */
void func_0054CF08(Task *task)
{
    SlSaveWork *work = (SlSaveWork *)task->state;
    s32 result;
    s32 ret;
    s32 key;
    s32 file;
    s32 handle;

    switch (work->unk0) {
    case 0:
        work->unk18 = _DISC_RegistReadFile(0x6489, 4, 0xFFFFFFFF);
        if (work->unk18 == -1) {
            break;
        }
        work->unk0 = 1;
    case 1:
        work->unk1C = _DISC_RegistReadFile(0x648A, 4, 0xFFFFFFFF);
        if (work->unk1C != -1) {
            work->unk0 = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk(work->unk18) && DISC_ReadEndChk(work->unk1C)) {
            func_00548D68(0x6489);
            FIFO_LockMemory(FIFO_GetHandle(DISC_GetFifoId(0x648A)));
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_0054E660();
            func_00548B70(1);
            func_6A97A0(-1, NULL);
            work->unk0 = 3;
        }
        break;
    case 3:
        if (func_00548D18() == 1) {
            work->unk0 = 4;
        }
        break;
    case 4:
        if (work->padOn == 1) {
            work->unk0 = 5;
        }
        break;
    case 5:
        func_00549A80();
        func_6A9B10(0x32, NULL);
        work->unk0 = 6;
        break;
    case 6:
        if (func_00549AD8(&result) == 1) {
            if (result == 1) {
                func_6A9B10(-1, NULL);
                work->unk0 = 7;
            } else {
                work->unk0 = 0x21;
            }
        }
        break;
    case 7:
        MCW_OpenMcWindow(0);
        work->nextState = 8;
        work->unk0 = 0x1C;
        break;
    case 8:
        ret = MC_GetInfo(&D_00632460, &D_00632464, &D_00632468);
        if (ret == 1) {
            if (D_00632460 == 2) {
                if (D_00632468 == 1) {
                    work->unk0 = 0xD;
                } else {
                    MCW_CloseMcWindow();
                    work->unk14 = 6;
                    work->nextState = 0xA;
                    work->unk0 = 0x1D;
                }
            } else {
                MCW_CloseMcWindow();
                work->unk14 = 1;
                work->nextState = 9;
                work->unk0 = 0x1D;
            }
        }
        break;
    case 9:
        if (MC_GetInfo(&D_00632460, NULL, NULL) == 1 && D_00632460 == 2) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 8;
            work->unk0 = 0x1D;
        } else if (MCW_GetMcWindowKey() != -1) {
            MCW_CloseMcWindow();
            work->nextState = 5;
            work->retryState = 0x1D;
            work->unk0 = 0x1E;
        }
        break;
    case 10:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            key = MCW_GetMcWindowKey();
            if (key == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 7;
                work->nextState = 0xB;
                work->retryState = 0x1D;
                work->unk0 = 0x1E;
            } else if (key == 1) {
                MCW_CloseMcWindow();
                work->nextState = 5;
                work->retryState = 0x1D;
                work->unk0 = 0x1E;
            }
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 8;
            work->unk0 = 0x1D;
        } else if (ret == -2) {
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 9;
            work->unk0 = 0x1D;
        }
        break;
    case 11:
        ret = MC_Format();
        if (ret == 1) {
            MCW_CloseMcWindow();
            work->nextState = 0xE;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 8;
            work->nextState = 0xC;
            work->unk0 = 0x1D;
        }
        break;
    case 12:
        if (MCW_GetMcWindowKey() != -1) {
            MCW_CloseMcWindow();
            work->nextState = 5;
            work->retryState = 0x1D;
            work->unk0 = 0x1E;
        }
        break;
    case 13:
        ret = func_00549200();
        if (ret == 1) {
            func_00549748();
            MCW_CloseMcWindow();
            work->nextState = 0x10;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            work->unk0 = 8;
        }
        break;
    case 14:
        if (MC_GetInfo(&D_00632460, &D_00632464, &D_00632468) == 1) {
            work->unk0 = 0xF;
        }
        break;
    case 15:
        ret = func_00549200();
        if (ret == 1) {
            func_00549748();
            work->unk0 = 0x10;
        } else if (ret == -1) {
            work->unk0 = 0xE;
        }
        break;
    case 16:
        D_00632C71 = 0x10;
        func_0054A018(1);
        func_6A9B10(0x33, NULL);
        work->unk0 = 0x12;
        break;
    case 17:
        func_0054A340();
        work->unk0 = 0x12;
        break;
    case 18:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_0054A308();

            if (sel == 0) {
                SNDDRV_StartSound(0xFD);
                MC_InitSLSize();
                file = func_0054A320();
                D_00633107 = file;
                if (D_00632480[file].unk0 == 0xFE) {
                    if (D_00632464 >= 0x5EU) {
                        MCW_OpenMcWindow(0x10);
                        work->nextState = 0x14;
                        work->unk0 = 0x1C;
                    } else {
                        MCW_OpenMcWindow(9);
                        work->nextState = 0x13;
                        work->unk0 = 0x1C;
                    }
                } else {
                    MCW_OpenMcWindow(0xE);
                    work->nextState = 0x19;
                    work->unk0 = 0x1C;
                }
                func_0054A630();
            } else if (sel == 1) {
                func_0054A1D8();
                func_6A9B10(-1, NULL);
                work->unk0 = 5;
            }
        } else if (ret == -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_OpenMcWindow(0);
            work->nextState = 8;
            work->unk0 = 0x1C;
        } else if (ret == -2) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_OpenMcWindow(1);
            work->nextState = 9;
            work->unk0 = 0x1C;
        }
        break;
    case 19:
        if (MCW_GetMcWindowKey() != -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 5;
            work->retryState = 0x1D;
            work->unk0 = 0x1E;
        }
        break;
    case 20:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            key = MCW_GetMcWindowKey();
            if (key == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 0xA;
                work->nextState = 0x15;
                work->unk0 = 0x1D;
            } else if (key == 1) {
                MCW_CloseMcWindow();
                work->nextState = 0x11;
                work->unk0 = 0x1D;
            }
        } else if (ret == -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 21:
        ret = func_0054DA38(0, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            D_00633107 = D_00633106;
            SL_LAST_SAVE->slot = D_00632760[D_00633107].slot;
            head = &D_00632480[D_00633107];
            SL_LAST_SAVE->unk2D2D = head->unk28;
            SL_LAST_SAVE->unk2D2E = head->unk29;
            SL_LAST_SAVE->unk2D2F = head->unk2A;
            SL_LAST_SAVE->unk2D30 = head->unk2B;
            SL_LAST_SAVE->unk2D31 = head->unk2C;
            SL_LAST_SAVE->unk2D32 = head->unk2D;
            MCW_CloseMcWindow();
            work->unk14 = 0xB;
            work->nextState = 0x16;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0xC;
            work->nextState = 0x17;
            work->unk0 = 0x1D;
        } else if (ret == -2) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 9;
            work->unk0 = 0x1D;
        }
        break;
    case 22:
        if (MCW_GetMcWindowKey() != -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x1F;
            work->unk0 = 0x1D;
        }
        break;
    case 23:
    case 24:
        if (MCW_GetMcWindowKey() != -1) {
            func_0054A1D8();
            MCW_CloseMcWindow();
            func_6A9B10(-1, NULL);
            work->nextState = 5;
            work->retryState = 0x1D;
            work->unk0 = 0x1E;
        }
        break;
    case 25:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            key = MCW_GetMcWindowKey();
            if (key == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 0xD;
                work->nextState = 0x1A;
                work->unk0 = 0x1D;
            } else if (key == 1) {
                MCW_CloseMcWindow();
                work->nextState = 0x11;
                work->unk0 = 0x1D;
            }
        } else if (ret == -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 26:
        ret = func_0054DA38(1, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            SL_LAST_SAVE->slot = D_00632760[D_00633107].slot;
            head = &D_00632480[D_00633107];
            SL_LAST_SAVE->unk2D2D = head->unk28;
            SL_LAST_SAVE->unk2D2E = head->unk29;
            SL_LAST_SAVE->unk2D2F = head->unk2A;
            SL_LAST_SAVE->unk2D30 = head->unk2B;
            SL_LAST_SAVE->unk2D31 = head->unk2C;
            SL_LAST_SAVE->unk2D32 = head->unk2D;
            MCW_CloseMcWindow();
            work->unk14 = 0xB;
            work->nextState = 0x16;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0xC;
            work->nextState = 0x17;
            work->unk0 = 0x1D;
        } else if (ret == -2) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 9;
            work->unk0 = 0x1D;
        }
        break;
    case 27:
        break;
    case 28:
        if (MCW_OpenMcWindowIsEnd() == 1) {
            work->unk0 = work->nextState;
        }
        break;
    case 29:
        if (MCW_CloseMcWindowIsEnd() == 1) {
            if (work->unk14 != -1) {
                MCW_OpenMcWindow(work->unk14);
                work->unk14 = -1;
                work->unk0 = 0x1C;
            } else {
                work->unk0 = work->nextState;
            }
        }
        break;
    case 30:
        if (MC_CheckConnect() != 0) {
            work->unk0 = work->retryState;
        }
        break;
    case 31:
        func_00548B70(0);
        func_6AA008();
        work->unk0 = 0x20;
        break;
    case 32:
        ret = func_00548D18();
        if (ret == 1) {
            s32 end = func_6AA020();

            if (end == ret) {
                func_00549118();
                handle = FIFO_GetHandle(DISC_GetFifoId(0x648A));
                FIFO_OpenMemory(handle);
                FIFO_UnLockMemory(handle);
                FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
                work->stat = end;
                work->unk0 = 0x23;
            }
        }
        break;
    case 33:
        func_00548B70(0);
        func_6AA008();
        work->unk0 = 0x22;
        break;
    case 34:
        if (func_00548D18() == 1 && func_6AA020() == 1) {
            func_00549118();
            handle = FIFO_GetHandle(DISC_GetFifoId(0x648A));
            FIFO_OpenMemory(handle);
            FIFO_UnLockMemory(handle);
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 2;
            work->unk0 = 0x23;
        }
        break;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0054DA38);

/* from ovl/bmap/work/port/func_0054E660.c */
/* Builds the save file image: compresses the global data, then scrambles it with a key made from the clock; returns the image. */
u8 *func_0054E660(void)
{
    sceCdCLOCK clock;
    s32 handle;
    u8 *packed;
    u8 *image;
    u8 *work;

    handle = FIFO_GetMemory(0xD836, 0xF066);
    FIFO_LockMemory(handle);
    packed = FIFO_GetAddress(handle);
    memset(packed, 0, 0xF066);
    CE_CmpData(D_00593378, (u8 *)0x01FDD000, packed);
    image = FIFO_GetAddress(FIFO_GetHandle(0xD837));
    handle = FIFO_GetMemory(0xD838, 0xF200);
    FIFO_LockMemory(handle);
    work = FIFO_GetAddress(handle);
    sceCdReadClock(&clock);
    BIT_ADDSUM((u16 *)packed, work, image, 0xF066,
               clock.second + (clock.year + (clock.month + (clock.day + (clock.hour + (clock.minute + clock.second * 60) * 24) * 30) * 12) * 100));
    FIFO_UnLockMemory(FIFO_GetHandle(0xD836));
    FIFO_UnLockMemory(FIFO_GetHandle(0xD838));
    return image;
}

/* from ovl/bmap/work/port/func_0054E7B0.c */
/* Unpacks the loaded save file image: unscrambles it, expands it into the global data and fixes up a few fields. */
void func_0054E7B0(void)
{
    s32 handle;
    u8 *image;
    u8 *packed;

    image = FIFO_GetAddress(FIFO_GetHandle(0xD837));
    handle = FIFO_GetMemory(0xD836, 0xF066);
    FIFO_LockMemory(handle);
    packed = FIFO_GetAddress(handle);
    handle = FIFO_GetMemory(0xD838, 0xF200);
    FIFO_LockMemory(handle);
    BIT_CHKSUM(image, FIFO_GetAddress(handle), (u16 *)packed, 0xF066);
    CE_ExtData(D_00593378, packed, (u8 *)0x01FDD000);
    SL_LAST_SAVE->unk25AE = SL_LAST_SAVE->unk25AD;
    SL_LAST_SAVE->unk2870 = -1;
    SL_LAST_SAVE->unk2D22 = 1;
    FIFO_UnLockMemory(FIFO_GetHandle(0xD836));
    FIFO_UnLockMemory(FIFO_GetHandle(0xD838));
}

/* from ovl/bmap/work/port/func_0054E8A0.c */
/* Returns the index of the valid save file with the newest time stamp. */
s32 func_0054E8A0(void)
{
    s32 newest;
    s32 i;

    newest = 0;
    for (i = 1; i < 16; i++) {
        if (D_00632760[i].slot == 0xFF) {
            continue;
        }
        if (D_00632480[i].unk0 == 0xFF) {
            continue;
        }
        if (D_00632760[newest].year < D_00632760[i].year) {
            newest = i;
        } else if (D_00632760[newest].year == D_00632760[i].year) {
            if (D_00632760[newest].month < D_00632760[i].month) {
                newest = i;
            } else if (D_00632760[newest].month == D_00632760[i].month) {
                if (D_00632760[newest].day < D_00632760[i].day) {
                    newest = i;
                } else if (D_00632760[newest].day == D_00632760[i].day) {
                    if (D_00632760[newest].hour < D_00632760[i].hour) {
                        newest = i;
                    } else if (D_00632760[newest].hour == D_00632760[i].hour) {
                        if (D_00632760[newest].min < D_00632760[i].min) {
                            newest = i;
                        } else if (D_00632760[newest].min == D_00632760[i].min) {
                            if (D_00632760[newest].sec < D_00632760[i].sec) {
                                newest = i;
                            }
                        }
                    }
                }
            }
        }
    }
    return newest;
}

/* from ovl/bmap/work/port/MCW_OpenMcWindow.c */
/* Opens the memory card message window for the given message. */
void MCW_OpenMcWindow(s32 message)
{
    McWinWork *work;

    D_00633180 = SYS_RgstTask(func_0054EB68, 0x20, 0xFF);
    work = (McWinWork *)D_00633180->state;
    work->state = 0;
    work->message = message;
    work->unk1C = gMCWIN_PARAM[message].unk0;
    work->unk1E = 1;
    work->key = -1;
    work->unk1D = 0;
    if (message == 17) {
        work->unk10 = 0x68;
        work->unk14 = 0xF0;
        work->unk18 = 0xB2;
    } else if (message == 18) {
        work->unk10 = 0x5C;
        work->unk14 = 0x108;
        work->unk18 = 0xCA;
    } else if (message == 6) {
        work->unk10 = 0x74;
        work->unk14 = 0xD8;
        work->unk18 = 0x9A;
    } else if (message == 14) {
        work->unk14 = 0xBC;
        work->unk10 = 0x82;
        work->unk18 = 0x82;
    } else {
        work->unk10 = 0x94;
        work->unk14 = 0x98;
        work->unk18 = 0x5C;
    }
    if (message == 3) {
        work->dataSize = 0xF066;
    } else {
        work->dataSize = 0x162C0;
    }
}

/* from ovl/bmap/work/port/MCW_OpenMcWindowIsEnd.c */
/* Returns 1 once the memory card window has finished opening. */
s32 MCW_OpenMcWindowIsEnd(void)
{
    McWinWork *work = (McWinWork *)D_00633180->state;

    return work->unk1D == 1;
}

/* from ovl/bmap/work/port/MCW_CloseMcWindow.c */
/* Starts closing the memory card window. */
void MCW_CloseMcWindow(void)
{
    McWinWork *work = (McWinWork *)D_00633180->state;

    work->state = 2;
    work->unk1D = 2;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MCW_CloseMcWindowIsEnd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MCW_GetMcWindowKey);

/* from ovl/bmap/work/port/func_0054EB68.c */
/* Task of the memory card message window: builds the frame, the Yes/No cursor and the progress bar, prints the
   message, handles the confirm / Yes-No input or advances the progress bar, and removes the prims on close. */
void func_0054EB68(Task *task)
{
    B3dRGBA cursorColors[4] = { { 0x00, 0x21, 0x98, 0xFF }, { 0x28, 0x2A, 0x7B, 0xFF }, { 0x28, 0x2A, 0x7B, 0xFF }, { 0x00, 0x21, 0x98, 0xFF } };
    B3dRGBA shadeColors[2][4] = {
        { { 0x02, 0x4B, 0x9E, 0x00 }, { 0x02, 0x4B, 0x9E, 0x64 }, { 0x02, 0x4B, 0x9E, 0x64 }, { 0x02, 0x4B, 0x9E, 0x00 } },
        { { 0x02, 0x4B, 0x9E, 0x64 }, { 0x02, 0x4B, 0x9E, 0x00 }, { 0x02, 0x4B, 0x9E, 0x00 }, { 0x02, 0x4B, 0x9E, 0x64 } },
    };
    B3dRGBA barBackColors[4] = { { 0x14, 0x14, 0x14, 0x80 }, { 0x14, 0x14, 0x14, 0x80 }, { 0x61, 0x61, 0x61, 0x80 }, { 0x61, 0x61, 0x61, 0x80 } };
    B3dRGBA barColors[4] = { { 0xF1, 0xB6, 0x4C, 0xFF }, { 0xF1, 0xBA, 0x4C, 0xFF }, { 0xF2, 0x70, 0x28, 0xFF }, { 0xF2, 0x70, 0x28, 0xFF } };
    McWinWork *work = (McWinWork *)task->state;
    B3d2DQuadPrim *prim;
    B3d2DDrawPrim *line;
    s16 lineSpace;
    s32 i;
    s32 j;

    switch (work->state) {
    case 0:
        D_00633188.unk0 = 3;
        D_00633188.unk4 = 0x6BF;
        D_00633188.unk8 = 0x50;
        D_00633188.unkC = work->unk10;
        D_00633188.unk10 = 0x160;
        D_00633188.unk14 = work->unk14;
        D_00633188.unk18 = 0xFF;
        D_00633188.unk1C = 0xFF;
        D_00633188.unk20 = 0xD;
        D_00633188.unk38 = D_006331C8;
        D_00633188.unk3C = D_00633210;
        func_6A1410(&D_00633188);
        func_6A1AB0(&D_00633188);

        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C4);
        prim->unk8 = 0x4F84;
        prim->unkD = 2;
        prim->unkE = 0xE;
        prim->unkC = 3;
        prim->unkF = 3;
        for (i = 0; i < 4; i++) {
            prim->colors[i].r = cursorColors[i].r;
            prim->colors[i].g = cursorColors[i].g;
            prim->colors[i].b = cursorColors[i].b;
            prim->colors[i].a = cursorColors[i].a;
        }
        prim->x[3] = prim->x[0] = 88.0f;
        prim->x[2] = prim->x[1] = 424.0f;
        prim->y[1] = prim->y[0] = work->unk10 + 9 + work->unk18 + work->unk1E * 0x18;
        prim->y[3] = prim->y[2] = prim->y[0] + 20.0f;
        prim->q[0] = 0.0f;
        prim->q[1] = 0.0f;
        prim->q[2] = 0.0f;
        prim->q[3] = 0.0f;
        prim->unk98 = -1;
        B3D_Link2DDrawPrim(0x6C4);

        for (i = 0; i < 2; i++) {
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x6C5);
            prim->unk8 = 0x4F84;
            prim->unkD = 1;
            prim->unkE = 0xE;
            prim->unkC = 3;
            prim->unkF = 3;
            for (j = 0; j < 4; j++) {
                prim->colors[j].r = shadeColors[i][j].r;
                prim->colors[j].g = shadeColors[i][j].g;
                prim->colors[j].b = shadeColors[i][j].b;
                prim->colors[j].a = shadeColors[i][j].a;
            }
            prim->x[0] = prim->x[3] = i * 0xAE + 0x52;
            prim->x[2] = prim->x[1] = prim->x[0] + 174.0f;
            prim->y[1] = prim->y[0] = 260.0f;
            prim->y[3] = prim->y[2] = 282.0f;
            prim->q[0] = 0.0f;
            prim->q[1] = 0.0f;
            prim->q[2] = 0.0f;
            prim->q[3] = 0.0f;
            prim->unk98 = -1;
            B3D_Link2DDrawPrim(i + 0x6C5);
        }

        line = B3D_Get2DDrawPrim(0x6C7);
        line->unk8 = 0xF80;
        line->unkC = 3;
        line->unkD = 1;
        line->unkE = 0xF;
        line->unkF = 3;
        line->color.r = 0x1E;
        line->color.g = 0x1E;
        line->color.b = 0x1E;
        line->color.a = 0xFF;
        line->unk28 = -1;
        line->unk2A = 0;
        line->unk2C = 0;
        line->unk2E = 0xCE;
        line->unk30 = 0x10;
        line->unk32 = 0;
        line->unk34 = 0;
        line->unk38 = 1.0f;
        line->unk3C = 0;
        line->x = 149.0f;
        line->y = 263.0f;
        line->unk48 = 0.0f;
        B3D_Link2DDrawPrim(0x6C7);

        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C8);
        prim->unk8 = 0x4F84;
        prim->unkD = 2;
        prim->unkE = 0x10;
        prim->unkC = 3;
        prim->unkF = 3;
        for (i = 0; i < 4; i++) {
            prim->colors[i].r = barBackColors[i].r;
            prim->colors[i].g = barBackColors[i].g;
            prim->colors[i].b = barBackColors[i].b;
            prim->colors[i].a = barBackColors[i].a;
        }
        prim->x[0] = 152.0f;
        prim->x[1] = 352.0f;
        prim->x[2] = 352.0f;
        prim->x[3] = 152.0f;
        prim->y[0] = 266.0f;
        prim->y[1] = 266.0f;
        prim->y[2] = 276.0f;
        prim->y[3] = 276.0f;
        prim->q[0] = 0.0f;
        prim->q[1] = 0.0f;
        prim->q[2] = 0.0f;
        prim->q[3] = 0.0f;
        prim->unk98 = -1;
        B3D_Link2DDrawPrim(0x6C8);

        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C9);
        prim->unk8 = 0x4784;
        prim->unkD = 2;
        prim->unkE = 0x11;
        prim->unkC = 3;
        prim->unkF = 3;
        for (i = 0; i < 4; i++) {
            prim->colors[i].r = barColors[i].r;
            prim->colors[i].g = barColors[i].g;
            prim->colors[i].b = barColors[i].b;
            prim->colors[i].a = barColors[i].a;
        }
        prim->x[3] = prim->x[2] = prim->x[1] = prim->x[0] = 152.0f;
        prim->y[1] = prim->y[0] = 266.0f;
        prim->y[3] = prim->y[2] = 276.0f;
        prim->q[3] = prim->q[2] = prim->q[1] = prim->q[0] = 0.0f;
        prim->unk98 = -1;
        B3D_Link2DDrawPrim(0x6C9);

        work->unk1D = 1;
        work->state = 1;
        break;
    case 1:
        FSF_SetFont(0);
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(0x5F, (s16)(work->unk10 + 0xA), 0x160, (u16)work->unk14, 0);
        FSF_SetPriority(0xF);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_MoveFocus(1, 0.0f, 0.0f);
        lineSpace = FSF_SetLineSpace(0x18);
        switch (work->message) {
        case 1:
            FSF_Print(gMCWIN_PARAM[work->message].text, MC_GetPort() + 1);
            break;
        case 9:
        case 17:
        case 18:
            FSF_Print(gMCWIN_PARAM[work->message].text, 0x5E);
            break;
        default:
            FSF_Print(gMCWIN_PARAM[work->message].text);
            break;
        }
        FSF_SetLineSpace(lineSpace);

        if (work->unk1C == 1) {
            if (sys_padTrig[0] & 0x60) {
                work->key = 0;
                SNDDRV_StartSound(0xFD);
            }
        } else if (work->unk1C >= 2 && work->unk1C <= 3) {
            if (sys_padTrig[0] & 0x5000) {
                work->unk1E = (work->unk1E + 1) & 1;
                SNDDRV_StartSound(0xFC);
            }
            if (sys_padTrig[0] & 0x20) {
                work->key = 1;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                if (work->unk1E == 0) {
                    work->key = 0;
                    SNDDRV_StartSound(0xFD);
                } else {
                    work->key = 1;
                    SNDDRV_StartSound(0xFE);
                }
            }
            FSF_MoveFocus(1, 16.0f, work->unk18);
            FSF_Print("Yes");
            FSF_MoveFocus(1, 16.0f, work->unk18 + 0x18);
            FSF_Print("No");
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C4);
            prim->unk8 |= 1;
            prim->x[3] = prim->x[0] = 88.0f;
            prim->x[2] = prim->x[1] = 424.0f;
            prim->y[1] = prim->y[0] = work->unk10 + 9 + work->unk18 + work->unk1E * 0x18;
            prim->y[3] = prim->y[2] = prim->y[0] + 20.0f;
        } else if (work->unk1C == 4) {
            for (i = 0; i < 2; i++) {
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x6C5);
                prim->unk8 |= 1;
            }
            line = B3D_Get2DDrawPrim(0x6C7);
            line->unk8 |= 1;
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C8);
            prim->unk8 |= 1;
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C9);
            prim->unk8 |= 1;
            prim->x[2] = prim->x[1] = prim->x[0] + (MC_GetSLSize() * 100 / work->dataSize) * 2;
        }
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            B3D_UnLink2DDrawPrim(i + 0x6BF);
        }
        B3D_UnLink2DDrawPrim(0x6C4);
        for (i = 0; i < 2; i++) {
            B3D_UnLink2DDrawPrim(i + 0x6C5);
        }
        B3D_UnLink2DDrawPrim(0x6C7);
        B3D_UnLink2DDrawPrim(0x6C8);
        B3D_UnLink2DDrawPrim(0x6C9);
        work->state = 3;
        break;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", SNTEND_LoadStart);

/* from ovl/bmap/work/port/SNTEND_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTEND_IsEndLoad(void)
{
    return D_00594CFC == 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", SNTEND_LoadReset);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0054F6E0);

/* from ovl/bmap/work/port/SMENU_LoadInit.c */
/* Clears the info window task pointer. */
void SMENU_LoadInit(void)
{
    D_00594CFC = NULL;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", SMENU_LoadStart);

/* from ovl/bmap/work/port/SMENU_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SMENU_IsEndLoad(void)
{
    return D_00594CFC == 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0054F890);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", SMENU_LoadReset);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TMENU_StatusWinInit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TMENU_StatusWinOpen);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TMENU_StatusWinClose);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TMENU_StatusWinGetInfo);

/* from ovl/bmap/work/port/TMENU_StatusWinIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 TMENU_StatusWinIsEnd(void)
{
    return D_00633230 == 0;
}

/* from ovl/bmap/work/port/TMENU_StatusWinReset.c */
/* Kills the status window task and all of its sub-windows at once. */
void TMENU_StatusWinReset(void)
{
    if (D_00633230 != NULL) {
        func_6A5E48();
        func_6AD150();
        func_6B2F58();
        func_6AB3D8();
        func_6AEBC0();
        func_6AE3C8();
        SYS_DelTask(D_00633230);
        D_00633230 = NULL;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0054FF90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TMENU_StatusWinChangeChara);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00550260);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", SUBGAMEN_LoadStart);

/* from ovl/bmap/work/port/SUBGAMEN_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SUBGAMEN_IsEndLoad(void)
{
    return D_00633234 == 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", SUBGAME_LoadReset);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00550540);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", BMMF_BMapMainBoot);

/* from ovl/bmap/work/port/BMMF_BMapMainQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 BMMF_BMapMainQuery(void)
{
    return CMMV_taskcmain != NULL;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CharaHaichiCheck);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CMMF_CMapMainBoot);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CMMF_CMapMainSetVisitFlag);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CMMF_Rand);

/* from ovl/bmap/work/port/func_00550C78.c */
/* Sub-screen main task: runs the handler of the current state until one reports that the frame is done. */
void func_00550C78(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_00596290[work->unk0](work) != 1);
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00550CD8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00550F18);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00550FF0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00551098);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00551118);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00551150);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00551390);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00551580);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00551710);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005517C8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00551BA8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00551BE0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CMMF_GetSwEffectInfo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00551D68);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00551E10);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00551E48);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00551E80);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00552110);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005521A8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00552360);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00552438);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00552660);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00552900);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00552A00);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00552CC0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00552F10);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00553BB0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00553C20);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00553CD0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00553D08);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00553D18);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00553E98);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CMMF_DoEvent_CheckItemBox);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00553F78);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00553FF8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00554088);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005544E0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00554598);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00554728);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00554C08);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00554D90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005550B8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555118);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555140);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555270);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005552D8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555348);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005553A8);

/* from ovl/bmap/work/port/func_00555420.c */
/* Removes the fade task and its resources. */
void func_00555420(void)
{
    func_005552D8();
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555440);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555500);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005555B8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555618);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555658);

/* from ovl/bmap/work/port/func_005556D0.c */
/* Returns 1 while the sub-screen main task exists. */
s32 func_005556D0(void)
{
    return D_00594DB4 != NULL;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005556E0);

/* from ovl/bmap/work/port/func_00555770.c */
/* Removes the fade task and its resources. */
void func_00555770(void)
{
    func_005556E0();
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555790);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005558E8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555958);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555980);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005559B0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005559D0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555A38);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555A60);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555A88);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555AA8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555B60);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555B90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555BD8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555C38);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555CA0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555CC8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555CF0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555D10);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555D78);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555DA0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555DC8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555DE8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555E50);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555E78);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555EA0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555EC0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555F40);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555F90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00555F98);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_RgstTask);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_SetModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_RemoveModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_SetCameraParam);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_OpenCockpitGamen);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_OpenCockpitGamen1);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_OpenCockpitGamen2);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_CloseCockpitGamen);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_OpenMonitor);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_CloseMonitor);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_GetMonitorStat);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_DelTask);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_StartShindoCockpit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_EndShindoCockpit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00557670);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00557DE0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00558000);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00558110);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005585B0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00558868);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_StartEffectModelAnime);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_StopEffectModelAnime);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00558DB0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00558F48);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_EffectInit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00559228);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005596B0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005596D8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00559B08);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00559C58);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055A4E0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055A520);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_PauseOnEffectModelAnime);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_PauseOffEffectModelAnime);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ENCRADAR_RegistData);

/* from ovl/bmap/work/port/ENCRADAR_RegistCheck.c */
/* Returns nonzero while the config window is open. */
s32 ENCRADAR_RegistCheck(void)
{
    return D_00596C7C;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ENCRADAR_Open);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ENCRADAR_Close);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ENCRADAR_DelData);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055AB70);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055AC80);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EvList_Open);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EvList_Close);

/* from ovl/bmap/work/port/EvList_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 EvList_GetStat(void)
{
    return D_00596C98;
}

/* from ovl/bmap/work/port/EvList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 EvList_GetPressButton(void)
{
    return D_0063EDFC;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EvList_GetFloorNo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055B258);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVENT_funcM);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055E880);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055E918);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055E988);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055E9F8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055EA68);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055EAD8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055EBC0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055ECC8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055ED70);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055EDF0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055EE78);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055EF28);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055EF98);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F008);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F408);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F480);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F510);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F588);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F600);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F670);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F6E0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F758);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F7D0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F848);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F8C0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F938);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055FF10);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055FF88);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055FFF0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00560028);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_InitMsg);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_InitNpcMsg);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_IsUseMsg);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_ResetMsg);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_ExitMsg);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_GetMsgAddr);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_GetNpcInfo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_GetItemBoxInfo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_SetCharMsg);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_SetMsg);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_DelMsg);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_SetInsVal);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_GetInsVal);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_SetPriority);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_SetPageCursor);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_SetCamera);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_GetCamera);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_SetTrigger);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_SetWndPos);

/* from ovl/bmap/work/port/EVMF_SetInsWord.c */
/* Removes the fade task and its resources. */
void EVMF_SetInsWord(void)
{
    EVMF_SetInsVal();
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00560D98);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00560EE8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00560FD0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00561090);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00561228);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00561248);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_MsgAnimCallBack);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005616F0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00561A08);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_MsgAnimCallBack_Pgcur);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_MsgAnimCallBack_Edcur);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00561C70);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", LFaceAnimInit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", LFaceAnimGetBuf);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", LFaceAnimSetDefaultBuf);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", LFaceAnimCallbackFunc);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", HFaceAnimInit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", HFaceAnimGetBuf);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", HFaceAnimGetAnimDuration);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", HFaceAnimGetPakDuration);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", HFaceAnimRegistTask);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", HFaceAnimDelTask);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00562350);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00562BD0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", Kakunin2_Open);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", Kakunin2_GetStat);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", Kakunin2_GetPressButton);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", Kakunin2_GetCursorPos);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", Kakunin2_Close);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", Kakunin2_Suspend);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00562E68);

void MMSF_MapNameStart(void) {
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MMSF_ApplyItemCount);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MEFFECT_Init);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MEFFECT_SozaiRegist);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MEFFECT_SozaiGetStat);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MEFFECT_SozaiRegistCancel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MEFFECT_SozaiDel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MEFFECT_EffectStart);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MEFFECT_EffectGetWork);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MEFFECT_EffectDel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MEFFECT_GetStat);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MEFFECT_Term);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00563BD8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00563F68);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005641D8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005645B0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00564B30);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00564E30);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005650F8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00565368);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00565648);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00565B48);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005662A8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00566310);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00566470);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00566848);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005669D8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00566AA8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00566D98);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00566F48);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00567020);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00567088);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005671D8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005674B8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MemberList_Open);

/* from ovl/bmap/work/port/MemberList_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 MemberList_GetStat(void)
{
    return D_00598904;
}

/* from ovl/bmap/work/port/MemberList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 MemberList_GetPressButton(void)
{
    return D_0065706C;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MemberList_GetCharaNo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MemberList_IsSelect);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MemberList_ButtonMode);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MemberList_Refresh);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MemberList_Suspend);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MemberList_Disp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MemberList_Close);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00567A60);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MNMF_MapMenuMainBoot);

/* from ovl/bmap/work/port/MNMF_MapMenuMainQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 MNMF_MapMenuMainQuery(void)
{
    return D_00598918 != NULL;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MNMF_MapMenuMainBreak);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MNMF_MapMenuMsgInit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MNMF_MapMenuMsgExit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MNMF_MapMenuMsgSpeed);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MNMF_GSysMenuMainBoot);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MNMF_GSysMenuMainQuery);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MNMF_GSysMenuMainStockIndex);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MNMF_GSysMenuMainSend);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00568698);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00568728);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00568810);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005688C0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00568AB8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00568BB8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00569140);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00569278);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005699B0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00569E28);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056A098);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056A5F0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056A7F8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056A8B0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056ABE0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056AEE0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056B120);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056B258);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056B4E8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056B778);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056B970);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056BC50);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056BEA8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056C150);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056C240);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056C420);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056C6F0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056C968);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056C9F0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056CA78);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056CAF8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056CB70);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056CBE8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056CCE8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056CDB8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056CE88);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056CF08);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056CFD0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D030);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D0B0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D178);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D1F8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D2F8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D370);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D3C8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D408);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D478);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D4A8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D4D8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D508);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D538);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D568);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D5A8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D638);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D6A8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D748);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D7C8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D838);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D898);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D8A8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D8B0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D8F8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D930);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D968);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056DAF0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056DB90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056DC30);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056DC78);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056DD80);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056DEE8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056E1C8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056E680);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056EB58);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056ED10);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F030);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F0D0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F158);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F1A8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F1F0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F280);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F2C8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F310);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F368);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F3C0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F400);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F430);

/* from ovl/bmap/work/port/func_0056F4F8.c */
/* Sub-screen main task: runs the handler of the current state until one reports that the frame is done. */
void func_0056F4F8(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_00599040[work->unk0](work) != 1);
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F558);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F5E0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F618);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F958);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056FD38);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056FE50);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MNMF_GSysCreateStockMS);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MakeMS_TaskStart);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MakeMS_Close);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MakeMS_SetCharaUnitNo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MakeMS_SetStockUnitNo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MakeMS_Reflesh);

/* from ovl/bmap/work/port/MakeMS_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 MakeMS_GetStat(void)
{
    return D_00657390;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MakeMS_SceneSetModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MakeMS_LightDispOFF);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00571090);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00571FC8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00572248);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00572748);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00572B38);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSDispWindow_Open);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSDispWindow_SetUnitNo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSDispWindow_Refresh);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSDispWindow_Rotation);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSDispWindow_ResetDir);

/* from ovl/bmap/work/port/MSDispWindow_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 MSDispWindow_GetStat(void)
{
    return D_006573BC;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSDispWindow_Close);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00573258);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00573508);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_SetupForm);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_UpdateForm);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_RemoveForm);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSM_AttrForm);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_Setup2DColWnd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_Setup2DGrdWnd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_Setup2DSprite);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_Update2D);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_Remove2D);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00573E98);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_Init);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_Exit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgCreate);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgDestroy);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgAdd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetInsertCallBack);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetSelectCallBack);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetSoundCallBack);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetPakCallBack);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetAnimCallBack_Wnd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetAnimCallBack_Pgcur);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetAnimCallBack_Edcur);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetAnimCallBack_Slcur);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgOn);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgOff);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgReqOff);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGetStatus);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGeBusy);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGetWndStatus);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGetContext);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetPosition);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetOffset);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetColor);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetSpeed);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetPriority);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetSpkColor);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetSpaceSize);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetCamera);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGetCamera);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetFlag);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgTriggerAssign);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGetTrigger);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgTriggerOn);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgTriggerAutoOn);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetFade);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGetSizeMax);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetRegion);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetRegionFlag);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGetLetterNum);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00575980);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00575A50);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00575CB8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00575DE8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00575EB0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00575F90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00576D50);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00576DE0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00576F90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00577210);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00577310);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00577590);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005776A0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00577D20);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00577E58);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00578BB0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005791A0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00579238);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00579608);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005796B8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00579770);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSList_Open);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSList_ButtonMode);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSList_Suspend);

/* from ovl/bmap/work/port/MSList_GetSata.c */
/* Returns nonzero while the config window is open. */
s32 MSList_GetSata(void)
{
    return D_0059AD00;
}

/* from ovl/bmap/work/port/MSList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 MSList_GetPressButton(void)
{
    return D_00657E24;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSList_GetMSNo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSList_IsSelect);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSList_Disp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSList_Bright);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSList_Close);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSList_Refresh);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057A298);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVPF_PakStart);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVPF_PakStartSnd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVPF_PakStop);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVPF_PakPause);

/* from ovl/bmap/work/port/EVPF_PakQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PakQuery(void)
{
    return D_0059AD20 != NULL;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVPF_PachiStart);

/* from ovl/bmap/work/port/EVPF_PachiStop.c */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void EVPF_PachiStop(void)
{
    if (D_0059AD24 != NULL) {
        func_0057C2E8();
        SYS_DelTask(D_0059AD24);
        D_0059AD24 = NULL;
    }
}

/* from ovl/bmap/work/port/EVPF_PachiQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PachiQuery(void)
{
    return D_0059AD24 != NULL;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVPF_PachiReset);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVPF_PachiCharaFaceStart);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVPF_PachiCharaSleep);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVPF_PachiCharaGetStat);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVPF_PachiGetHandle);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057B320);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057B4C0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057B500);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057C0F8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057C2E8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057C390);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057C4E0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057CAF0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057CDF0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PartsList_Open);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PartsList_Refresh);

/* from ovl/bmap/work/port/PartsList_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 PartsList_GetStat(void)
{
    return D_0059AD78;
}

/* from ovl/bmap/work/port/PartsList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 PartsList_GetPressButton(void)
{
    return D_006589EC;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PartsList_GetSelectItem);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PartsInfoPanel_Suspend);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PartsList_SetBright);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PartsList_Close);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057DA70);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sobiChuItemCnt);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PilotList_Open);

/* from ovl/bmap/work/port/PilotList_GetSata.c */
/* Returns nonzero while the config window is open. */
s32 PilotList_GetSata(void)
{
    return D_0059AD9C;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PilotList_ButtonMode);

/* from ovl/bmap/work/port/PilotList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 PilotList_GetPressButton(void)
{
    return D_00658A08;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PilotList_GetCharNo);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PilotList_IsSelect);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PilotList_Suspend);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PilotList_Disp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PilotList_Bright);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PilotList_Refresh);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", PilotList_Close);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057EB60);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_ScreenEffectStart);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_ScreenEffectStop);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057F530);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_ScreenEffectQuery);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_ScreenEffectPause);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_LFilterMakeChunk);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_LFilterMake);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_LFilterRemove);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_LFilterQuery);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_LFilterGetData);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_LFilterSetData);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_LFilterSetDispChunk);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_LFilterSetDisp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_LFilterMakeForBattle);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_LFilterMakeForEventBtl);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057FF00);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057FF88);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057FFD0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00580018);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00580050);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00580088);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005800E8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005803C8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00580428);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005806F8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00580758);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00580840);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005808A0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00580B48);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00580BA8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00580CB0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00580D10);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00580E40);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00580EA0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00580FB0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00581010);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005814B8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00581A70);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00582240);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00582450);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00582508);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005825E0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00582780);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ShopMenu_Open);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ShopMenu_Suspend);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ShopMenu_GetSata);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ShopMenu_GetPressButton);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ShopMenu_GetCurosrPos);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ShopMenu_SetCursorPos);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ShopMenu_Disp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ShopMenu_Bright);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ShopMenu_Close);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ShopMenu_Refresh);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00582D68);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", SosaGuide_Open);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", SosaGuide_Close);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00583340);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __do_global_dtors);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __do_global_ctors);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __main);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __pack_d);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __unpack_d);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00583748);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", dpadd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", dpsub);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", dpmul);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", dpdiv);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __fpcmp_parts_d);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", dpcmp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", litodp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", dptoli);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", dptoul);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __negdf2);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __make_dp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", dptofp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __pack_f);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __unpack_f);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00584410);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", fpadd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", fpsub);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", fpmul);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", fpdiv);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __fpcmp_parts_f);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", fpcmp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sitofp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", fptosi);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", fptoui);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __negsf2);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __make_fp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", fptodp);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", __muldi3);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ApplyMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0MulMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0OuterProduct);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0InnerProduct);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0Normalize);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0TransposeMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0InversMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0DivVector);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0DivVectorXYZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0InterVector);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0AddVector);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0SubVector);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0MulVector);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ScaleVector);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0TransMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0CopyVector);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0CopyMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0FTOI4Vector);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0FTOI0Vector);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ITOF4Vector);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ITOF0Vector);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0UnitMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00585830);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0RotMatrixZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0RotMatrixX);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0RotMatrixY);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0RotMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ClampVector);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0CameraMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0NormalLightMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0LightColorMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ViewScreenMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0DropShadowMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0RotTransPersN);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0RotTransPers);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0CopyVectorXYZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0InterVectorXYZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ScaleVectorXYZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ClipScreen);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ClipScreen3);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ClipAll);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVpu0Reset);
