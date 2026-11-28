#include "common.h"
#include "title_decls.h"

/* from ovl/title/work/t000/CE_CmpData.c */
/* Packs the structure described by def from data into the bit stream; returns the number of bits written. */
s32 CE_CmpData(s32 *def, u8 *data, u8 *bits)
{
    D_00543500.dataOfs = 0;
    D_00543500.defIdx = 0;
    D_00543500.bitPos = 0;
    func_00516BF0(def, data, bits);
    return D_00543500.bitPos;
}

/* from ovl/title/work/t000/CE_ExtData.c */
/* Unpacks the bit stream into the structure described by def. */
void CE_ExtData(s32 *def, u8 *bits, u8 *data)
{
    D_00543500.dataOfs = 0;
    D_00543500.defIdx = 0;
    D_00543500.bitPos = 0;
    func_005170A8(def, data, bits);
}

/* from ovl/title/work/t000/func_00516BF0.c */
/* Packs every member of the structure described by def into the bit stream (nested structures one level deep). */
s32 func_00516BF0(s32 *def, u8 *data, u8 *bits)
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

    while ((D_00543500.dataOfs = def[D_00543500.defIdx]) != -1) {
        type = def[D_00543500.defIdx + 1];
        if (func_005175F8(type) == 0) {
            count = func_00517600(type, 0);
            size = func_00517620(type, 0);
            bitCount = func_00517640(type);
            for (i = 0; i < count; i++) {
                src = data + D_00543500.dataOfs;
                switch (size) {
                case 1:
                    value = func_00517660(*src, bitCount);
                    break;
                case 2:
                    value = func_00517680(*(u16 *)src, bitCount);
                    break;
                case 4:
                    value = func_005176A0(*(u32 *)src, bitCount);
                    break;
                }
                for (j = 1; j < bitCount + 1; j++) {
                    func_005176B8(bits, D_00543500.bitPos, (value >> (bitCount - j)) & 1);
                    D_00543500.bitPos++;
                }
                D_00543500.dataOfs += size;
            }
            D_00543500.defIdx += 2;
        } else {
            baseOfs = def[D_00543500.defIdx];
            count = func_00517600(type, 1);
            size = func_00517620(type, 1);
            D_00543500.defIdx += 2;
            for (i = 0; i < count; i++) {
                D_00543500.dataOfs = def[D_00543500.defIdx];
                next = func_00516EC0(def, data + baseOfs + D_00543500.dataOfs + i * size, bits, &D_00543500);
            }
            D_00543500.defIdx = next + 2;
        }
    }
}

/* from ovl/title/work/t000/func_00516EC0.c */
/* Packs the plain members of one nested structure element; returns the definition index after them. */
s32 func_00516EC0(s32 *def, u8 *data, u8 *bits, CeWork *work)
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
        if (func_005175F8(type) == 0) {
            count = func_00517600(type, 0);
            size = func_00517620(type, 0);
            bitCount = func_00517640(type);
            for (i = 0; i < count; i++) {
                src = data + work->dataOfs;
                switch (size) {
                case 1:
                    value = func_00517660(*src, bitCount);
                    break;
                case 2:
                    value = func_00517680(*(u16 *)src, bitCount);
                    break;
                case 4:
                    value = func_005176A0(*(u32 *)src, bitCount);
                    break;
                }
                for (j = 1; j < bitCount + 1; j++) {
                    func_005176B8(bits, work->bitPos, (value >> (bitCount - j)) & 1);
                    work->bitPos++;
                }
                work->dataOfs += size;
            }
            idx += 2;
        }
    }
    return idx;
}

/* from ovl/title/work/t000/func_005170A8.c */
/* Unpacks every member of the structure described by def from the bit stream (nested structures one level deep). */
s32 func_005170A8(s32 *def, u8 *data, u8 *bits)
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

    while ((D_00543500.dataOfs = def[D_00543500.defIdx]) != -1) {
        type = def[D_00543500.defIdx + 1];
        if (func_005175F8(type) == 0) {
            count = func_00517600(type, 0);
            size = func_00517620(type, 0);
            bitCount = func_00517640(type);
            for (i = 0; i < count; i++) {
                value = func_00517768(bits, D_00543500.bitPos, type);
                value = func_00517808(func_00517650(type), value, bitCount);
                dst = data + D_00543500.dataOfs;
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
                D_00543500.bitPos += bitCount;
                D_00543500.dataOfs += size;
            }
            D_00543500.defIdx += 2;
        } else {
            baseOfs = def[D_00543500.defIdx];
            count = func_00517600(type, 1);
            size = func_00517620(type, 1);
            D_00543500.defIdx += 2;
            for (i = 0; i < count; i++) {
                D_00543500.dataOfs = def[D_00543500.defIdx];
                next = func_00517308(def, data + baseOfs + D_00543500.dataOfs + i * size, bits, &D_00543500);
            }
            D_00543500.defIdx = next + 2;
        }
    }
}

/* from ovl/title/work/t000/func_00517308.c */
/* Unpacks the plain members of one nested structure element; returns the definition index after them. */
s32 func_00517308(s32 *def, u8 *data, u8 *bits, CeWork *work)
{
    s32 idx = work->defIdx;

    while ((work->dataOfs = def[idx]) != -1) {
        u32 type = def[idx + 1];

        if (func_005175F8(type) == 0) {
            s32 count = func_00517600(type, 0);
            u32 size = func_00517620(type, 0);
            u16 bitCount = func_00517640(type);
            s32 i;

            for (i = 0; i < count; i++) {
                s32 value = func_00517768(bits, work->bitPos, type);
                u8 *dst;

                value = func_00517808(func_00517650(type), value, bitCount);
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

/* from ovl/title/work/t001/func_00517498.c */
/* Unpacks one plain member (all its elements) from the bit stream into the output record. */
void func_00517498(u8 *data, u8 *bits, u32 type, CeWork *work)
{
    s32 i;
    s32 value;
    u8 *dst;

    for (i = 0; i < func_00517600(type, 0); i++) {
        value = func_00517768(bits, work->bitPos, type);
        value = func_00517808(func_00517650(type), value, func_00517640(type));
        dst = data + work->dataOfs;
        switch (func_00517620(type, 0)) {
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
        work->bitPos += func_00517640(type);
        work->dataOfs += func_00517620(type, 0);
    }
}

/* from ovl/title/work/t001/func_005175F8.c */
/* Returns 1 when the value is negative (sign bit set). */
s32 func_005175F8(s32 value)
{
    if (value < 0) {
        return 1;
    }
    return 0;
}

/* from ovl/title/work/t001/func_00517600.c */
/* Element count of a packed field descriptor (10-bit count, or 15-bit when wide is set). */
s32 func_00517600(u32 desc, u8 wide)
{
    s32 count;

    if (wide == 0) {
        count = (desc >> 16) & 0x3FF;
    } else {
        count = (desc >> 16) & 0x7FFF;
    }
    return count + 1;
}

/* from ovl/title/work/t001/func_00517620.c */
/* Element size in bytes of a packed field descriptor (or its raw low 16 bits when wide is set). */
u32 func_00517620(u32 desc, u8 wide)
{
    if (wide != 0) {
        return desc & 0xFFFF;
    }
    return ((desc & 0xC00) >> 10) + 1;
}

/* from ovl/title/work/t001/func_00517640.c */
/* Number of bits each element of a packed field descriptor occupies in the bit stream. */
u16 func_00517640(u32 desc)
{
    return ((desc >> 26) & 0x1F) + 1;
}

/* from ovl/title/work/t001/func_00517650.c */
/* Element type (sign-extension mode) of a packed field descriptor. */
u16 func_00517650(u32 desc)
{
    return (desc & 0x3000) >> 12;
}

/* from ovl/title/work/t001/func_00517660.c */
/* Sign-extends the low "bits" bits of a byte within 8 bits. */
u8 func_00517660(u8 value, s32 bits)
{
    s32 shift = 8 - bits;

    return ((s32)(value << shift)) >> shift;
}

/* from ovl/title/work/t001/func_00517680.c */
/* Sign-extends the low "bits" bits of a halfword within 16 bits. */
u16 func_00517680(u16 value, s32 bits)
{
    s32 shift = 16 - bits;

    return ((s32)(value << shift)) >> shift;
}

/* from ovl/title/work/t001/func_005176A0.c */
/* Keeps only the low "bits" bits of a word. */
u32 func_005176A0(u32 value, s32 bits)
{
    s32 shift = 32 - bits;

    return (value << shift) >> shift;
}

/* from ovl/title/work/t001/func_005176B8.c */
/* Clears (0) or sets (1) one bit of an MSB-first bit stream. */
void func_005176B8(u8 *buf, s32 bitPos, s32 value)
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

/* from ovl/title/work/t002/func_00517730.c */
/* Returns bit number bitPos (MSB first) of a byte stream. */
s32 func_00517730(u8 *data, s32 bitPos)
{
    return (data[bitPos / 8] >> (7 - bitPos % 8)) & 1;
}

/* from ovl/title/work/t002/func_00517768.c */
/* Reads a field of func_00517640(code) bits (MSB first) from a bit stream starting at bitPos. */
u32 func_00517768(u8 *data, s32 bitPos, u32 code)
{
    s32 i;
    u32 value = 0;

    for (i = 0; i < func_00517640(code); i++) {
        s32 bit = func_00517730(data, bitPos + i);
        s32 top = func_00517640(code) - 1;

        value |= bit << (top - i);
    }
    return value;
}

/* from ovl/title/work/t002/func_00517808.c */
/* Converts a raw bit field with the decoder selected by type (unsigned, signed, ...). */
u32 func_00517808(u16 type, u32 value, u16 bits)
{
    u32 (*decoders[4])(u32 value, u16 bits) = { func_00517860, func_00517888, func_005178B8, func_00517918 };

    return decoders[type](value, bits);
}

/* from ovl/title/work/t002/func_00517860.c */
/* Keeps the low "bits" bits of value (unsigned field). */
u32 func_00517860(u32 value, u16 bits)
{
    u32 mask = 0xFFFFFFFF;

    mask = mask << (32 - bits) >> (32 - bits);
    return value & mask;
}

/* from ovl/title/work/t002/func_00517888.c */
/* Sign-extends a "bits" wide field. */
u32 func_00517888(u32 value, u16 bits)
{
    u32 mask = 0xFFFFFFFF;

    if (value >> (bits - 1) == 1) {
        mask = mask >> bits << bits;
        value |= mask;
    }
    return value;
}

/* from ovl/title/work/t002/func_005178B8.c */
/* Unsigned field where all bits set means "no value" (0xFFFFFFFF). */
u32 func_005178B8(u32 value, u16 bits)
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
    return func_00517860(value, bits);
}

/* from ovl/title/work/t002/func_00517918.c */
/* Unsigned field where all bits but the lowest set means 0xFFFFFFFE; otherwise as func_005178B8. */
u32 func_00517918(u32 value, u16 bits)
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
    return func_005178B8(value, bits);
}

/* from ovl/title/work/t002/FADE_SetFlag.c */
/* Sets the flag of the running fade task. */
void FADE_SetFlag(s32 flag)
{
    ((TitleFadeWork *)D_00543510->state)->flag = flag;
}

/* from ovl/title/work/t002/FADEIN_Start.c */
/* Starts the fade-in task. */
void FADEIN_Start(s32 frames)
{
    D_00543510 = SYS_RgstTask(func_00517AB0, 0x18, 0xFE);
    func_00517CC0(0x261, 4, 0xA0, 0xFF, frames);
}

/* from ovl/title/work/t002/FADEOUT_Start.c */
/* Starts the fade-out task. */
void FADEOUT_Start(s32 frames)
{
    D_00543510 = SYS_RgstTask(func_00517BB8, 0x18, 0xFE);
    func_00517CC0(0x261, 4, 0xA0, 0, frames);
}

/* from ovl/title/work/t003/FADEIN_IsEnd.c */
/* Returns 1 when the fade-in has finished (or no fade task exists). */
s32 FADEIN_IsEnd(void)
{
    if (D_00543510 == NULL) {
        return 1;
    }
    return ((TitleFadeWork *)D_00543510->state)->unk14;
}

/* from ovl/title/work/t003/FADEOUT_IsEnd.c */
/* Returns 1 when the fade-out has finished (or no fade task exists). */
s32 FADEOUT_IsEnd(void)
{
    if (D_00543510 == NULL) {
        return 1;
    }
    return ((TitleFadeWork *)D_00543510->state)->unk14;
}

/* from ovl/title/work/t003/FADE_Reset.c */
/* Removes the fade task and its resources. */
void FADE_Reset(void)
{
    func_00517E30();
}

/* from ovl/title/work/t003/func_00517AB0.c */
/* Fade task step: draws the full-screen panel and ramps its alpha down over work->unkC frames. */
void func_00517AB0(Task *task)
{
    WinDrawParam param;
    TitleFadeWork *work;
    B3d2DDrawPrim *prim;

    work = (TitleFadeWork *)task->state;
    param.unk0 = work->unk2;
    param.unk4 = 1;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = 0xFF;
    param.unk1C = 0;
    param.unk20 = 0xFF;
    param.unk24 = D_0052EC00;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_0052EC18;
    WIN_Draw(&param);
    prim = B3D_Get2DDrawPrim(work->unk2);
    prim->unk48 = 65535.0f;
    if (work->unk0 < work->unkC) {
        prim->color.a = ~(work->unk0 * 0xFF / (work->unkC - 1));
        if (work->flag != 0) {
            work->unk0++;
        }
    } else {
        prim->color.a = 0;
        work->unk14 = 1;
    }
}

/* from ovl/title/work/t003/func_00517BB8.c */
/* Fade task step: draws the full-screen panel and ramps its alpha up over work->unkC frames. */
void func_00517BB8(Task *task)
{
    WinDrawParam param;
    TitleFadeWork *work;
    B3d2DDrawPrim *prim;

    work = (TitleFadeWork *)task->state;
    param.unk0 = work->unk2;
    param.unk4 = 1;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = 0xFF;
    param.unk1C = 0;
    param.unk20 = 0xFF;
    param.unk24 = D_0052EC00;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_0052EC18;
    WIN_Draw(&param);
    prim = B3D_Get2DDrawPrim(work->unk2);
    prim->unk48 = 65535.0f;
    if (work->unk0 < work->unkC) {
        prim->color.a = work->unk0 * 0xFF / (work->unkC - 1);
        if (work->flag != 0) {
            work->unk0++;
        }
    } else {
        prim->color.a = 0xFF;
        work->unk14 = 1;
    }
}

/* from ovl/title/work/t003/func_00517CC0.c */
/* Sets up the fade work: camera, sub raster, and the full-screen panel primitive. */
void func_00517CC0(s32 prim, s32 cameraHandle, s32 textureHandle, s32 alpha, s32 frames)
{
    WinDrawInitParam init;
    WinDrawParam param;
    TitleFadeWork *work;
    B3dCamera *camera;

    work = (TitleFadeWork *)D_00543510->state;
    work->flag = 1;
    work->unk2 = prim;
    work->unk0 = 0;
    work->unk14 = 0;
    work->unkC = frames;
    work->camera = B3D_CreateCamera(cameraHandle);
    work->texture = B3D_MakeSubRaster(0, 0, 0x200, 0x1C0, textureHandle);
    camera = B3D_GetCamera(work->camera);
    camera->unk20 = 3;
    camera->unk4C = 0;
    camera->unk4D = 0;
    camera->unk4E = 0;
    camera->unk12 = work->texture;
    init.unk0 = cameraHandle;
    init.unk4 = prim;
    init.unk8 = 0x200;
    init.unkC = 0x1C0;
    init.unk10 = 1;
    init.unk14 = D_0052EC18;
    init.unk18 = 0;
    init.unk1C = D_0052EC00;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    param.unk0 = prim;
    param.unk4 = 1;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = 0xFF;
    param.unk1C = alpha;
    param.unk20 = 0xFF;
    param.unk24 = D_0052EC00;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_0052EC18;
    WIN_Draw(&param);
}

/* from ovl/title/work/t003/func_00517E30.c */
/* Frees the fade task: sub raster, camera, panel primitive and the task itself. */
void func_00517E30(void)
{
    TitleFadeWork *work;

    if (D_00543510 != NULL) {
        work = (TitleFadeWork *)D_00543510->state;
        B3D_DelTexture(work->texture);
        B3D_DelCamera(work->camera);
        B3D_UnLink2DDrawPrim(work->unk2);
        SYS_DelTask(D_00543510);
        D_00543510 = NULL;
    }
}

/* from ovl/title/work/t004/GLB_SetCharaUnitStatus.c */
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

/* from ovl/title/work/t004/GLB_SetCharaUnitSobiIchi.c */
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

/* from ovl/title/work/t005/GLB_SetCharaUnitExSobi.c */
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

/* from ovl/title/work/t005/GLB_CheckItemAdd.c */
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

/* from ovl/title/work/t005/INPUTCHARANAME_Start.c */
/* Starts the character name input task for the given character. */
void INPUTCHARANAME_Start(s32 charaNo)
{
    u8 *work;

    D_00543514 = SYS_RgstTask(func_00518B58, 0x12, 0xA);
    if (D_00543514 == NULL) {
        PS2_SysError2("INPUTCHARNAME_OPEN::RGST TASK FAILED\n");
    }
    work = D_00543514->state;
    work[1] = charaNo;
    work[0] = 0;
}

/* from ovl/title/work/t005/INPUTCHARANAME_IsEnd.c */
/* Returns the result of the name input once its task is gone, 0 while it runs. */
s32 INPUTCHARANAME_IsEnd(void)
{
    if (D_00543514 != NULL) {
        return 0;
    }
    return D_00543518;
}

/* from ovl/title/work/t005/func_00518B58.c */
/* Character name input task: name entry, confirmation, then stores the name (trailing spaces cut) and fades out. */
void func_00518B58(Task *task)
{
    s32 info[4];
    InputCharaNameWork *work = (InputCharaNameWork *)task->state;
    char *name;
    s32 i;
    s32 found;
    s32 ended;

    switch (work->state) {
    case 0:
        INPUTNAME_Init();
        YESNOMESW_Init();
        INFOW_Init();
        INPUTNAME_Open(0, work->charaNo);
        INFOW_Open(0x55, NULL);
        work->state = 1;
        break;
    case 1:
        INPUTNAME_GetInfo(info);
        if (info[0] == 10) {
            INPUTNAME_SuspendON();
            INFOW_SuspendON();
            YESNOMESW_Open(0x2A, NULL);
            work->state = 2;
        } else if (info[0] == 2) {
            D_00543518 = 2;
            FADEOUT_Start(6);
            work->state = 5;
        }
        break;
    case 2:
        YESNOMESW_GetInfo(info);
        if (info[0] == 2) {
            YESNOMESW_Close();
            INPUTNAME_SuspendOFF();
            INFOW_SuspendOFF();
            work->state = 1;
        } else if (info[0] == 1) {
            name = work->name;
            found = 0;
            INPUTNAME_GetName(name);
            for (i = 11; i >= 0; i--) {
                if (strncmp(&work->name[i], " ", 1) != 0) {
                    found = 1;
                    name[i + 1] = 0;
                    break;
                }
            }
            if (!found) {
                work->name[0] = 0;
            }
            strcpy((char *)0x01FDE880, name);
            FADEOUT_Start(6);
            work->state = 3;
            D_00543518 = 1;
        }
        break;
    case 3:
        if (FADEOUT_IsEnd() == 1) {
            INPUTNAME_Close();
            INFOW_Close();
            YESNOMESW_Close();
            work->state = 4;
        }
        break;
    case 4:
        if ((i = INPUTNAME_IsEnd()) == 1 && (ended = INFOW_IsEnd()) == 1 && YESNOMESW_IsEnd() == 1) {
            FADE_Reset();
            SYS_DelTask(task);
            D_00543514 = NULL;
        }
        break;
    case 5:
        if (FADEOUT_IsEnd() == 1) {
            INPUTNAME_Close();
            INFOW_Close();
            work->state = 6;
        }
        break;
    case 6:
        if ((ended = INPUTNAME_IsEnd()) == 1 && INFOW_IsEnd() == 1) {
            FADE_Reset();
            SYS_DelTask(task);
            D_00543514 = NULL;
        }
        break;
    }
}

/* from ovl/title/work/t005/INFOW_Init.c */
/* Clears the info window task pointer. */
void INFOW_Init(void)
{
    D_00543920 = NULL;
}

/* from ovl/title/work/t005/INFOW_Open.c */
/* Opens the info window with message msgNo (or just changes the message when it is already open). */
void INFOW_Open(s32 msgNo, s32 *args)
{
    InfowWork *work;
    Task *task;

    if (D_00543920 != NULL) {
        work = (InfowWork *)D_00543920->state;
        INFOW_ChangeMessage(msgNo, args);
        work->state = 1;
    } else {
        task = SYS_RgstTask(func_00519770, 0x20, 0xFE);
        work = (InfowWork *)task->state;
        D_00543920 = task;
        work->state = 0;
        work->suspend = 0;
        work->fade = 0;
        work->slide = 4;
        work->msgNo = -1;
        work->camera = 3;
        INFOW_ChangeMessage(msgNo, args);
        func_005196F8();
    }
}

/* from ovl/title/work/t005/INFOW_SetDamageMessage.c */
/* Sets the info window text to "Total <n> Damage" / "Average <n> Damage" (n in full-width digits, at most 4). */
void INFOW_SetDamageMessage(s32 kind, s32 damage)
{
    u8 digits[16];
    char prefix[2][9] = { "Total ", "Average " };
    char num[16];
    char buf[0x200];
    f32 size[4];
    InfowWork *work;
    s32 value;
    s32 rest;
    s32 count;
    s32 i;
    s32 j;
    s32 pos;
    s32 len;

    work = (InfowWork *)D_00543920->state;
    value = -damage;
    strcpy(buf, prefix[kind]);
    count = 0;
    pos = 0;
    for (i = 1; i < 5; i++) {
        digits[pos++] = value % 10;
        count++;
        rest = value / 10;
        if (rest == 0) {
            break;
        }
        value = rest;
    }
    pos = 0;
    for (i = count - 1; i >= 0; i--) {
        num[pos++] = 0x82;
        num[pos++] = digits[i] + 0x4F;
    }
    num[pos] = 0;
    strcat(buf, num);
    strcat(buf, " Damage");
    strcpy(D_00543520[0], buf);
    FSF_SetDispArea(0, 0xB, 0x200, 0x22, 0);
    FSF_SetFont(0);
    FSF_CalDispSize(&size[0], NULL, NULL, D_00543520[0]);
    if (size[0] + 16.0f > 496.0f) {
        work->wait = 60;
        len = strlen(D_00543520[0]);
        for (j = 11; j >= 0; j--) {
            D_00543520[0][len++] = ' ';
        }
        D_00543520[0][len] = 0;
        FSF_CalDispSize(&size[0], NULL, NULL, D_00543520[0]);
        strcpy(D_00543520[1], D_00543520[0]);
        work->width = size[0];
        work->scrollX[0] = 16;
        work->lineCount = 2;
        work->scrollX[1] = size[0] + work->scrollX[0];
    } else {
        work->wait = -1;
        work->lineCount = 1;
        work->scrollX[0] = 16;
    }
    work->regionPrint = 1;
    work->hasMessage = 1;
}

/* from ovl/title/work/t006/INFOW_ChangeMessage.c */
/* Sets the info window text to message msgNo; with args, Shift-JIS "(yen)insert(name)" tags are replaced by names looked up from args. */
void INFOW_ChangeMessage(s32 msgNo, s32 *args)
{
    char name[0x80];
    char buf[0x200];
    f32 width;
    InfowWork *work;
    char *src;
    s32 len;
    s32 i;
    s32 pos;

    work = (InfowWork *)D_00543920->state;
    if ((u32)msgNo >= 0x355) {
        msgNo = -1;
    }
    if (msgNo == -1) {
        work->msgNo = msgNo;
        work->hasMessage = 0;
        return;
    }
    if (work->msgNo == msgNo && args == NULL) {
        return;
    }
    if ((u32)(msgNo - 0x59) < 0xC || (u32)(msgNo - 0x66) < 0xB) {
        work->regionPrint = 1;
    } else {
        work->regionPrint = 0;
    }
    if (args != NULL) {
        src = infow_msgTbl[msgNo];
        len = 0;
        while (*src != 0) {
            if (strncmp(src, "\201\217\221\175\223\374\201\151", 8) == 0) { /* SJIS "(yen)insert(" opens a tag */
                src += 8;
                for (i = 0; strncmp(src, "\201\152", 2) != 0; i++, src++) { /* SJIS ")" closes it */
                    name[i] = *src;
                }
                name[i] = 0;
                src += 2;
                if (strcmp(name, "\203\134\201\133\203\147\203\201\203\152\203\205\201\133") == 0) { /* "sort menu" */
                    strncpy(buf + len, D_0052ECC0[*args], strlen(D_0052ECC0[*args]));
                    len += strlen(D_0052ECC0[*args++]);
                } else if (strcmp(name, "\216\300\215\163\225\220\212\355") == 0) { /* "weapon used" */
                    strncpy(buf + len, (char *)0x1FDF2FC + *args * 0x28, strlen((char *)0x1FDF2FC + *args * 0x28));
                    len += strlen((char *)0x1FDF2FC + *args++ * 0x28);
                } else if (strcmp(name, "\216\300\215\163\203\165\201\133\203\130\203\147\213\132") == 0) { /* "boost attack used" */
                    strncpy(buf + len, (char *)0x1FEF024 + *args * 0x23, strlen((char *)0x1FEF024 + *args * 0x23));
                    len += strlen((char *)0x1FEF024 + *args++ * 0x23);
                } else if (strcmp(name, "\216\300\215\163\203\145\203\116\203\152\203\142\203\116") == 0) { /* "technique used" */
                    strncpy(buf + len, (char *)0x1FEE6D8 + *args * 0x22, strlen((char *)0x1FEE6D8 + *args * 0x22));
                    len += strlen((char *)0x1FEE6D8 + *args++ * 0x22);
                } else if (strcmp(name, "\216\300\215\163\203\101\203\103\203\145\203\200") == 0) { /* "item used" */
                    strncpy(buf + len, (char *)0x1FDF2FC + *args * 0x28, strlen((char *)0x1FDF2FC + *args * 0x28));
                    len += strlen((char *)0x1FDF2FC + *args++ * 0x28);
                }
            } else {
                buf[len++] = *src++;
            }
        }
        buf[len] = 0;
    } else {
        strcpy(buf, infow_msgTbl[msgNo]);
    }
    strcpy(D_00543520[0], buf);
    FSF_SetDispArea(0, 0xB, 0x200, 0x22, 0);
    FSF_SetFont(0);
    FSF_CalDispSize(&width, NULL, NULL, D_00543520[0]);
    if (width + 16.0f > 496.0f) {
        work->wait = 60;
        pos = strlen(D_00543520[0]);
        for (i = 11; i >= 0; i--) {
            D_00543520[0][pos++] = ' ';
        }
        D_00543520[0][pos] = 0;
        FSF_CalDispSize(&width, NULL, NULL, D_00543520[0]);
        strcpy(D_00543520[1], D_00543520[0]);
        work->width = width;
        work->scrollX[0] = 16;
        work->lineCount = 2;
        work->scrollX[1] = width + work->scrollX[0];
    } else {
        work->wait = -1;
        work->lineCount = 1;
        work->scrollX[0] = 16;
    }
    work->hasMessage = 1;
    work->msgNo = msgNo;
}

/* from ovl/title/work/t006/INFOW_SuspendON.c */
/* Makes the info window slide away while something else is shown. */
void INFOW_SuspendON(void)
{
    ((InfowWork *)D_00543920->state)->suspend = 1;
}

/* from ovl/title/work/t006/INFOW_SuspendOFF.c */
/* Lets the info window slide back in. */
void INFOW_SuspendOFF(void)
{
    ((InfowWork *)D_00543920->state)->suspend = 0;
}

/* from ovl/title/work/t006/INFOW_Close.c */
/* Starts closing the info window. */
void INFOW_Close(void)
{
    ((InfowWork *)D_00543920->state)->state = 2;
}

/* from ovl/title/work/t006/INFOW_IsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 INFOW_IsEnd(void)
{
    return D_00543920 == NULL;
}

/* from ovl/title/work/t006/INFOW_Reset.c */
/* Removes the info window task and its draw prims. */
void INFOW_Reset(void)
{
    if (D_00543920 != NULL) {
        if (((InfowWork *)D_00543920->state)->state != 0) {
            func_00519AD8();
        }
        SYS_DelTask(D_00543920);
        D_00543920 = NULL;
    }
}

/* from ovl/title/work/t006/func_005196F8.c */
/* Creates the draw prims of the info window frame. */
void func_005196F8(void)
{
    WinDrawInitParam param;

    param.unk0 = ((InfowWork *)D_00543920->state)->camera;
    param.unk4 = 0x262;
    param.unk8 = 0x200;
    param.unkC = 0x22;
    param.unk10 = 5;
    param.unk14 = D_0052ECB8;
    param.unk18 = 0;
    param.unk1C = NULL;
    param.unk20 = (s32)D_0052EC20;
    param.unk24 = 0;
    param.unk28 = 0;
    WIN_DrawInit(&param);
}

/* from ovl/title/work/t006/func_00519770.c */
/* Info window task: runs the open/close fade and the suspend slide, then draws. */
void func_00519770(Task *task)
{
    InfowWork *work = (InfowWork *)D_00543920->state;

    if (work->state == 0) {
        work->state = 1;
    }
    if (work->suspend == 1) {
        if (work->slide > 0) {
            work->slide--;
        }
    } else if (work->slide < 4) {
        work->slide++;
    }
    if (work->state < 2) {
        if (work->fade < 8) {
            work->fade = 8;
        }
    } else if (work->state == 2) {
        if (work->fade > 0) {
            work->fade = 0;
        }
        if (work->fade == 0) {
            work->state = 3;
        }
    }
    if (work->state == 3) {
        INFOW_Reset();
    } else {
        func_00519850(work);
    }
}

/* from ovl/title/work/t006/func_00519850.c */
/* Draws the info window frame and its (scrolling) message. */
void func_00519850(InfowWork *work)
{
    WinDrawParam param;
    u8 alpha = work->fade * 255 / 8; /* open/close fade */
    u8 color = work->slide * 127 / 4 - 0x80; /* dimmed while suspended */
    s32 oldCamera;
    s32 i;

    param.unk0 = 0x262;
    param.unk4 = 5;
    param.unk8 = 0;
    param.unkC = 0xB;
    param.unk10 = 0x200;
    param.unk14 = 0x22;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x8A;
    param.unk24 = NULL;
    param.unk28 = (s32)D_0052EC20;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_0052ECB8;
    WIN_Draw(&param);
    if (work->hasMessage) {
        if (work->wait > 0) {
            work->wait--;
        }
        if (work->wait == 0) {
            work->scrollX[0] -= 2;
            work->scrollX[1] -= 2;
            if (work->scrollX[0] + work->width < 0) {
                work->scrollX[0] = work->scrollX[1] + work->width;
            }
            if (work->scrollX[1] + work->width < 0) {
                work->scrollX[1] = work->scrollX[0] + work->width;
            }
        }
        FSF_SetDispArea(0, 0xB, 0x200, 0x22, 0);
        FSF_SetFont(0);
        FSF_SetPriority(0x8C);
        FSF_SetFontColor(color, color, color, alpha);
        oldCamera = FSF_ChangeCamera(work->camera);
        if (!work->regionPrint) {
            for (i = 0; i < work->lineCount; i++) {
                if (work->scrollX[i] <= 0x200) {
                    FSF_MoveFocus(1, work->scrollX[i], 6.0f);
                    FSF_Print("%s", D_00543520[i]);
                }
            }
        } else {
            FSF_SetRegion(0, 0x200, 2);
            FSF_MoveFocus(1, 0.0f, 6.0f);
            FSF_PrintRegion("%s", D_00543520[0]);
            FSF_SetRegion(0, 0, 0);
        }
        FSF_ChangeCamera(oldCamera);
    }
}

/* from ovl/title/work/t006/func_00519AD8.c */
/* Unlinks the five 2D draw prims of the info window frame. */
void func_00519AD8(void)
{
    s32 id;

    for (id = 0x262; id < 0x267; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}

/* from ovl/title/work/t007/GLB_InitGlbData.c */
/* Resets the whole global game data block (save data image at 0x01FDD000) to its new-game defaults. */
void GLB_InitGlbData(void)
{
    s32 i;
    s32 j;

    GLB_DATA->unk0 = 0;
    for (i = 0; i < 983; i++) {
        GLB_DATA->unk4[i] = 0xFFFF;
        GLB_DATA->unk7B2[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        GLB_DATA->unkB89[i] = 0xFF;
    }
    GLB_DATA->unkB8F = 0;
    for (i = 0; i < 6; i++) {
        GLB_DATA->unkB90[i].unk0 = 0xFF;
        GLB_DATA->unkB90[i].unk1 = 0;
        GLB_DATA->unkB90[i].unk2 = 0;
        GLB_DATA->unkB90[i].unk4 = 0;
        GLB_DATA->unkB90[i].unk6 = 0;
        GLB_DATA->unkB90[i].unk8 = 0;
    }
    for (i = 0; i < 45; i++) {
        GLB_DATA->unkBD8[i].unk0 = 0;
        GLB_DATA->unkBD8[i].unk12 = 0;
        GLB_DATA->unkBD8[i].unk13 = 0;
        GLB_DATA->unkBD8[i].unk14 = 0;
        GLB_DATA->unkBD8[i].unk15 = 0;
        GLB_DATA->unkBD8[i].unk16[0] = 0;
        GLB_DATA->unkBD8[i].unk16[1] = 0;
        GLB_DATA->unkBD8[i].unk16[2] = 0;
        GLB_DATA->unkBD8[i].unk16[3] = 0;
        GLB_DATA->unkBD8[i].unk16[4] = 0;
        GLB_DATA->unkBD8[i].unk20[0] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[1] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[2] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[3] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[4] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[5] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[6] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[7] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[8] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[9] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk34[0] = 0;
        GLB_DATA->unkBD8[i].unk34[1] = 0;
        GLB_DATA->unkBD8[i].unk34[2] = 0;
        GLB_DATA->unkBD8[i].unk34[3] = 0;
        GLB_DATA->unkBD8[i].unk34[4] = 0;
        GLB_DATA->unkBD8[i].unk34[5] = 0;
        GLB_DATA->unkBD8[i].unk34[6] = 0;
        GLB_DATA->unkBD8[i].unk34[7] = 0;
        GLB_DATA->unkBD8[i].unk34[8] = 0;
        GLB_DATA->unkBD8[i].unk34[9] = 0;
        GLB_DATA->unkBD8[i].unk34[10] = 0;
        GLB_DATA->unkBD8[i].unk40 = 0;
        GLB_DATA->unkBD8[i].unk44 = 0;
    }
    for (i = 0; i < 11; i++) {
        GLB_DATA->unk1880[i].unk0 = 0;
        GLB_DATA->unk1880[i].unkE = 0;
        GLB_DATA->unk1880[i].unkF = 0;
        GLB_DATA->unk1880[i].unk10 = 0;
        GLB_DATA->unk1880[i].unk14[0] = 0;
        GLB_DATA->unk1880[i].unk14[1] = 0;
        GLB_DATA->unk1880[i].unk14[2] = 0;
        GLB_DATA->unk1880[i].unk14[3] = 0;
        GLB_DATA->unk1880[i].unk14[4] = 0;
        GLB_DATA->unk1880[i].unk14[5] = 0;
        for (j = 0; j < 28; j++) {
            GLB_DATA->unk1880[i].unk20[j] = 0xFFFF;
        }
        for (j = 0; j < 14; j++) {
            GLB_DATA->unk1880[i].unk58[j] = 0xFFFF;
        }
        GLB_DATA->unk1880[i].unk74 = 0;
        GLB_DATA->unk1880[i].unk75 = 0;
        GLB_DATA->unk1880[i].unk76 = 0;
    }
    for (i = 0; i < 11; i++) {
        GLB_DATA->unk1DA8[i].unk0 = 0;
        GLB_DATA->unk1DA8[i].unk12 = 0;
        GLB_DATA->unk1DA8[i].unk13 = 0;
        GLB_DATA->unk1DA8[i].unk14 = 0;
        GLB_DATA->unk1DA8[i].unk15 = 0;
        GLB_DATA->unk1DA8[i].unk16[0] = 0;
        GLB_DATA->unk1DA8[i].unk16[1] = 0;
        GLB_DATA->unk1DA8[i].unk16[2] = 0;
        GLB_DATA->unk1DA8[i].unk16[3] = 0;
        GLB_DATA->unk1DA8[i].unk16[4] = 0;
        for (j = 0; j < 6; j++) {
            GLB_DATA->unk1DA8[i].unk22[j].type = 0;
            GLB_DATA->unk1DA8[i].unk22[j].part = 0;
            GLB_DATA->unk1DA8[i].unk3A[j].type = 0;
            GLB_DATA->unk1DA8[i].unk3A[j].part = 0;
        }
        GLB_DATA->unk1DA8[i].unk20 = 0;
        GLB_DATA->unk1DA8[i].unk21 = 0;
        GLB_DATA->unk1DA8[i].unk52[0] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[1] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[2] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[3] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[4] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[5] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[6] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[7] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[8] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[9] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk66[0] = 0;
        GLB_DATA->unk1DA8[i].unk66[1] = 0;
        GLB_DATA->unk1DA8[i].unk66[2] = 0;
        GLB_DATA->unk1DA8[i].unk66[3] = 0;
        GLB_DATA->unk1DA8[i].unk66[4] = 0;
        GLB_DATA->unk1DA8[i].unk66[5] = 0;
        GLB_DATA->unk1DA8[i].unk66[6] = 0;
        GLB_DATA->unk1DA8[i].unk66[7] = 0;
        GLB_DATA->unk1DA8[i].unk66[8] = 0;
        GLB_DATA->unk1DA8[i].unk66[9] = 0;
        GLB_DATA->unk1DA8[i].unk66[10] = 0;
        GLB_DATA->unk1DA8[i].unk74 = 0;
        GLB_DATA->unk1DA8[i].unk78 = 0;
    }
    for (i = 0; i < 983; i++) {
        GLB_DATA->unk22FC[i].unk0 = 0;
        GLB_DATA->unk22FC[i].unk1E = 0;
        GLB_DATA->unk22FC[i].unk1F = 0;
        GLB_DATA->unk22FC[i].unk20 = 0;
        GLB_DATA->unk22FC[i].unk24 = 0;
    }
    for (i = 0; i < 131; i++) {
        GLB_DATA->unkBC94[i].unk0 = 0;
        GLB_DATA->unkBC94[i].unk1 = 0;
        GLB_DATA->unkBC94[i].unk2 = 0;
        for (j = 0; j < 2; j++) {
            GLB_DATA->unkBC94[i].unk3[j] = 0;
        }
        GLB_DATA->unkBC94[i].unk5 = 0;
    }
    for (i = 0; i < 440; i++) {
        GLB_DATA->unkBFA8[i].unk0 = 0;
        GLB_DATA->unkBFA8[i].unk2 = 0;
        GLB_DATA->unkBFA8[i].unk4 = 0;
        GLB_DATA->unkBFA8[i].unk5 = 0;
        GLB_DATA->unkBFA8[i].unk6 = 0;
        GLB_DATA->unkBFA8[i].unk7 = 0;
        GLB_DATA->unkBFA8[i].unk8 = 0;
        GLB_DATA->unkBFA8[i].unkA = 0;
        GLB_DATA->unkBFA8[i].unkC = 0;
        GLB_DATA->unkBFA8[i].unkE = 0;
        GLB_DATA->unkBFA8[i].unkF = 0;
        GLB_DATA->unkBFA8[i].unk10 = 0;
        GLB_DATA->unkBFA8[i].unk14 = 0;
        GLB_DATA->unkBFA8[i].unk16 = 0;
        GLB_DATA->unkBFA8[i].unk18 = 0;
        GLB_DATA->unkBFA8[i].unk1A = 0;
        GLB_DATA->unkBFA8[i].unk1B = 0;
        GLB_DATA->unkBFA8[i].unk1C = 0;
    }
    for (i = 0; i < 412; i++) {
        GLB_DATA->unkF6A8[i].unk0 = 0;
        GLB_DATA->unkF6A8[i].unk1 = 0;
        GLB_DATA->unkF6A8[i].unk2 = 0;
        GLB_DATA->unkF6A8[i].unk4 = 0;
        GLB_DATA->unkF6A8[i].unk6 = 0;
        GLB_DATA->unkF6A8[i].unk8 = 0;
        GLB_DATA->unkF6A8[i].unkA = 0;
        GLB_DATA->unkF6A8[i].unkC = 0;
        GLB_DATA->unkF6A8[i].unkE = 0xFFFF;
        GLB_DATA->unkF6A8[i].unk10 = 0;
    }
    for (i = 0; i < 70; i++) {
        GLB_DATA->unk116D8[i].unk0 = 0;
        GLB_DATA->unk116D8[i].unk18 = 0;
        GLB_DATA->unk116D8[i].unk19 = 0xFF;
        GLB_DATA->unk116D8[i].unk1A = 0;
        GLB_DATA->unk116D8[i].unk1B = 0;
        for (j = 0; j < 3; j++) {
            GLB_DATA->unk116D8[i].unk1C[j] = 0xFF;
        }
        GLB_DATA->unk116D8[i].unk1F = 0;
        GLB_DATA->unk116D8[i].unk20 = 0;
        GLB_DATA->unk116D8[i].unk21 = 0;
    }
    for (i = 0; i < 111; i++) {
        GLB_DATA->unk12024[i].unk0 = 0;
        GLB_DATA->unk12024[i].unk18 = 0;
        GLB_DATA->unk12024[i].unk19 = 0xFF;
        GLB_DATA->unk12024[i].unk1A = 0;
        GLB_DATA->unk12024[i].unk1B = 0;
        for (j = 0; j < 3; j++) {
            GLB_DATA->unk12024[i].unk1C[j] = 0xFF;
        }
        GLB_DATA->unk12024[i].unk1F = 0;
        GLB_DATA->unk12024[i].unk20 = 0;
        GLB_DATA->unk12024[i].unk21 = 0;
        GLB_DATA->unk12024[i].unk22 = 0;
    }
    GLB_DATA->unk12F52 = 0;
    GLB_DATA->unk12F53 = 0;
    GLB_DATA->unk12F54[0] = 0xFFFF;
    GLB_DATA->unk12F54[1] = 0xFFFF;
    GLB_DATA->unk12F54[2] = 0xFFFF;
    GLB_DATA->unk12F54[3] = 0xFFFF;
    GLB_DATA->unk12F5C = 0xFFFF;
    GLB_DATA->unk12F5E = 0;
    for (i = 0; i < 5; i++) {
        GLB_DATA->unk12F60[i].unk0 = 0xFFFF;
        GLB_DATA->unk12F60[i].unk2 = 0;
        GLB_DATA->unk12F60[i].unk4 = 0;
        GLB_DATA->unk12F60[i].unk8 = 0;
        GLB_DATA->unk12F60[i].unkA = 0;
        GLB_DATA->unk12F60[i].unkC = 0;
    }
    for (i = 0; i < 270; i++) {
        GLB_DATA->unk12FB0[i].unk0 = 0;
        GLB_DATA->unk12FB0[i].unk2 = 0;
        GLB_DATA->unk12FB0[i].unk4 = 0;
        GLB_DATA->unk12FB0[i].unk6 = 0xFFFF;
        GLB_DATA->unk12FB0[i].unk8 = 0xFFFF;
        GLB_DATA->unk12FB0[i].unkA = 0;
        GLB_DATA->unk12FB0[i].unkB = 0;
        GLB_DATA->unk12FB0[i].unkC = 0;
        GLB_DATA->unk12FB0[i].unkE = 0;
        GLB_DATA->unk12FB0[i].unk10 = 0;
        GLB_DATA->unk12FB0[i].unk11 = 0;
        GLB_DATA->unk12FB0[i].unk12 = 0;
        GLB_DATA->unk12FB0[i].unk13 = 0;
    }
    for (i = 0; i < 270; i++) {
        GLB_DATA->unk144C8[i].unk0 = 0;
        GLB_DATA->unk144C8[i].unkE = 0;
        GLB_DATA->unk144C8[i].unk10[0] = 0;
        GLB_DATA->unk144C8[i].unk10[1] = 0;
        GLB_DATA->unk144C8[i].unk10[2] = 0;
        GLB_DATA->unk144C8[i].unk10[3] = 0;
        GLB_DATA->unk144C8[i].unk10[4] = 0;
        GLB_DATA->unk144C8[i].unk10[5] = 0;
        for (j = 0; j < 28; j++) {
            GLB_DATA->unk144C8[i].unk1C[j] = 0xFFFF;
        }
        for (j = 0; j < 14; j++) {
            GLB_DATA->unk144C8[i].unk54[j] = 0xFFFF;
        }
    }
    for (i = 0; i < 270; i++) {
        GLB_DATA->unk1BAE8[i].unk0 = 0;
        GLB_DATA->unk1BAE8[i].unk14 = 0;
        GLB_DATA->unk1BAE8[i].unk13 = 0;
        GLB_DATA->unk1BAE8[i].unk18[0] = 100;
        GLB_DATA->unk1BAE8[i].unk18[1] = 100;
        GLB_DATA->unk1BAE8[i].unk18[2] = 100;
        GLB_DATA->unk1BAE8[i].unk18[3] = 100;
        GLB_DATA->unk1BAE8[i].unk22[0].type = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk22[1].type = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk22[2].type = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk22[3].type = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk22[4].type = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk22[5].type = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[0] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[1] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[2] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[3] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[4] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[5] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[6] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[7] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[8] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[9] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk4E[0] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[1] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[2] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[3] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[4] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[5] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[6] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[7] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[8] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[9] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[10] = 0;
        GLB_DATA->unk1BAE8[i].unk5C = 0;
        GLB_DATA->unk1BAE8[i].unk60 = 0;
    }
    GLB_DATA->playHour = 0;
    GLB_DATA->playMinute = 0;
    GLB_DATA->playSecond = 0;
    for (i = 0; i < 270; i++) {
        GLB_DATA->unk22463[i] = 0;
    }
    GLB_DATA->unk22571 = 0;
    GLB_DATA->unk22572 = 0;
    GLB_DATA->unk22573 = 1;
    GLB_DATA->unk22574 = 0;
    GLB_DATA->unk22575 = 0;
    GLB_DATA->unk22577 = 1;
    GLB_DATA->unk22578 = 0;
    GLB_DATA->unk22576 = 3;
    GLB_DATA->unk225AC = 1;
    GLB_DATA->unk2257A = 0;
    for (i = 0; i < 3; i++) {
        GLB_DATA->unk2257C[i] = 0;
        GLB_DATA->unk22594[i] = 0;
        GLB_DATA->unk22D34[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        GLB_DATA->unk22588[i] = 0;
        GLB_DATA->unk225A0[i] = 0;
    }
    GLB_DATA->unk225AD = 0;
    GLB_DATA->unk225AE = 0;
    for (i = 0; i < 175; i++) {
        GLB_DATA->unk225B4[i] = 0;
    }
    GLB_DATA->unk22870 = 0;
    GLB_DATA->unk22872 = 0;
    GLB_DATA->unk22874 = 0;
    GLB_DATA->unk22878 = -1;
    GLB_DATA->unk2287C = -1;
    for (i = 0; i < 683; i++) {
        GLB_DATA->unk22880[i] = 1;
    }
    GLB_DATA->unk225AF = 0;
    GLB_DATA->unk225B0 = 0;
    GLB_DATA->unk22B2C = 0;
    GLB_DATA->unk22D28 = 0;
    GLB_DATA->unk22B30 = 0;
    for (i = 0; i < 27; i++) {
        GLB_DATA->unk22B34[i].unk0 = 0;
        GLB_DATA->unk22B34[i].unk4 = 0;
        GLB_DATA->unk22B34[i].unk8 = 0;
    }
    GLB_DATA->unk22C78 = 0;
    for (i = 0; i < 6; i++) {
        GLB_DATA->unk22C79[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            GLB_DATA->unk22C7F[i][j] = 0;
            GLB_DATA->unk22C8C[i][j] = 0;
            GLB_DATA->unk22CA4[i][j] = 0;
            GLB_DATA->unk22CBC[i][j] = 0;
            GLB_DATA->unk22CD4[i][j] = 0;
            GLB_DATA->unk22CF0[i][j] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        GLB_DATA->unk22CEC[i] = 0;
        GLB_DATA->unk22D08[i] = 0;
        GLB_DATA->unk22D0C[i] = 0;
        GLB_DATA->unk22D10[i] = 0;
        GLB_DATA->unk22D14[i] = 0;
    }
    GLB_DATA->unk22D18 = 0;
    GLB_DATA->unk22D1A = 100;
    GLB_DATA->unk22D1C = 0;
    GLB_DATA->unk22D1E = 100;
    GLB_DATA->unk22D20 = 0;
    GLB_DATA->unk22D21 = 0;
    GLB_DATA->unk22D22 = 0;
    GLB_DATA->unk22D23 = 0;
    GLB_DATA->unk22D24 = 1;
    GLB_DATA->unk22D2C = -1;
    for (i = 0; i < 6; i++) {
        GLB_DATA->unk22D2D[i] = 0;
    }
}

/* from ovl/title/work/t007/GLB_LoadGlbData.c */
/* Starts the task that loads the global game data and clears its two state bytes. */
void GLB_LoadGlbData(void)
{
    Task *task = SYS_RgstTask(func_0051A718, 2, 0xFF);
    u8 *state = task->state;

    D_00543928 = task;
    state[0] = 0;
    state[1] = 0;
}

/* from ovl/title/work/t008/GLB_CheckEndLoadGlbData.c */
/* Returns 1 (and deletes the loader task) once the global data load task has finished. */
s32 GLB_CheckEndLoadGlbData(void)
{
    Task *task = D_00543928;

    if (task->state[1] != 1) {
        return 0;
    }
    SYS_DelTask(task);
    return 1;
}

/* from ovl/title/work/t008/GLB_StartGameData.c */
/* Puts the first character into the party and adds every party member's starting equipment to the item stock. */
void GLB_StartGameData(void)
{
    s32 i;
    s32 j;
    u8 charaNo;

    GLB_DATA->unkB90[0].unk0 = 0;
    GLB_DATA->unkB90[0].unk1 = GLB_DATA->unk1DA8[0].unk15;
    GLB_DATA->unkB90[0].unk2 = GLB_DATA->unk1880[0].unk14[0];
    GLB_DATA->unkB90[0].unk4 = GLB_DATA->unk1DA8[0].unk16[0];
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB90[i].unk0 != 0xFF) {
            charaNo = GLB_DATA->unkB90[i].unk0;
            func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[0], 1);
            if (GLB_DATA->unk1DA8[charaNo].unk52[1] != 0xFFFF) {
                func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[1], 1);
            }
            if (GLB_DATA->unk1DA8[charaNo].unk52[2] != 0xFFFF) {
                func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[2], 1);
            }
            func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[3], 1);
            func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[4], 1);
            func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[5], 1);
            for (j = 0; j < 4; j++) {
                if (GLB_DATA->unk1DA8[charaNo].unk52[j + 6] != 0xFFFF) {
                    func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[j + 6], 1);
                }
            }
            for (j = 0; j < 6; j++) {
                if (GLB_DATA->unk1DA8[charaNo].unk22[j].type != 0xFFFF) {
                    if (GLB_CheckItemAdd(GLB_DATA->unk1DA8[charaNo].unk22[j].part) == 1) {
                        func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk22[j].part, 1);
                    }
                }
            }
        }
    }
}

/* from ovl/title/work/t008/func_0051A718.c */
/* Task: reads the global data file (file 14), unpacks all its sections into the game data and sets up a new game. */
void func_0051A718(Task *task)
{
    u8 *state = task->state;
    s32 handle;
    void *data;
    s32 ret;

    switch (state[0]) {
    case 0:
        D_0054392C = _DISC_RegistReadFile(0xE, 4, 0xFFFFFFFF);
        if (D_0054392C != -1) {
            state[0] = 1;
        }
        break;
    case 1:
        ret = DISC_ReadEndChk(D_0054392C);
        if (ret == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(0xE));
            FIFO_LockMemory(handle);
            data = FIFO_GetAddress(handle);
            func_0051A950(data);
            func_0051AAD8(data);
            func_0051ADA8(data);
            func_0051AE50(data);
            func_0051AED0(data);
            func_0051AFE0(data);
            func_0051B090(data);
            func_0051B120(data);
            func_0051B1B8(data);
            func_0051B228(data);
            func_0051B3B8(data);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            func_0051B9D0();
            func_0051BD78();
            func_0051B650();
            func_0051A898(data);
            func_0051A928(data);
            func_0051BDC8();
            func_0051C1D8();
            state[1] = ret;
            state[0] = 2;
        }
        break;
    case 2:
        break;
    }
}

/* from ovl/title/work/t008/func_0051A898.c */
/* Resets money and party state, then adds the initial items listed in section 11 of the global data file. */
void func_0051A898(void *data)
{
    s16 *entry = (s16 *)func_0051C1F8(data, 0xB);
    u16 item;
    u16 id;

    GLB_DATA->unk0 = 200;
    GLB_DATA->unkB89[0] = 0;
    GLB_DATA->unkB8F = 0;
    while (id = *(u16 *)entry, (s16)id != -1) {
        item = id;
        func_0051B6A0(item, entry[1]);
        entry += 2;
        func_0051B730(item);
    }
    item = 0; /* dead store, but needed: it keeps "item" a register of its own (s0) */
}

/* from ovl/title/work/t008/func_0051A928.c */
/* Puts the first character into party slot 0 with its default MS data. */
void func_0051A928(void *data)
{
    GlbGameData *glb = GLB_DATA;

    glb->party[0].charaNo = 0;
    glb->party[0].unk1 = glb->chara[0].unk15;
    glb->party[0].unk2 = glb->ms[0].unk14;
    glb->party[0].unk4 = glb->chara[0].unk16;
}

/* from ovl/title/work/t008/func_0051A950.c */
/* Copies section 0 of the global data file (the 11 player MS records) into the game data. */
void func_0051A950(void *data)
{
    u8 *src = func_0051C1F8(data, 0);
    s32 i;
    s32 j;

    for (i = 0; i < 11; i++) {
        strcpy((char *)&GLB_DATA->unk1880[i].unk0, (char *)src);
        src += 0xE;
        GLB_DATA->unk1880[i].unkE = *src;
        src++;
        GLB_DATA->unk1880[i].unkF = *src;
        src++;
        GLB_DATA->unk1880[i].unk10 = *(s32 *)src;
        src += 4;
        GLB_DATA->unk1880[i].unk14[0] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1880[i].unk14[1] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1880[i].unk14[2] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1880[i].unk14[3] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1880[i].unk14[4] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1880[i].unk14[5] = *(u16 *)src;
        src += 2;
        for (j = 0; j < 28; j++) {
            GLB_DATA->unk1880[i].unk20[j] = *(u16 *)src;
            src += 2;
        }
        for (j = 0; j < 14; j++) {
            GLB_DATA->unk1880[i].unk58[j] = *(u16 *)src;
            src += 2;
        }
        GLB_DATA->unk1880[i].unk74 = *src;
        src++;
        GLB_DATA->unk1880[i].unk75 = *src;
        src += 3;
    }
}

/* from ovl/title/work/t008/func_0051AAD8.c */
/* Copies section 1 of the global data file (the 11 player character records) into the game data. */
void func_0051AAD8(void *data)
{
    u8 *src = func_0051C1F8(data, 1);
    s32 i;
    s32 j;

    for (i = 0; i < 11; i++) {
        strcpy((char *)&GLB_DATA->unk1DA8[i].unk0, (char *)src);
        src += 0x12;
        for (j = 0; j < 3; j++) {
            (&GLB_DATA->unk1DA8[i].unk12)[j] = *src;
            src++;
        }
        GLB_DATA->unk1DA8[i].unk15 = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk16[0] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk16[1] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk16[2] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk16[3] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk16[4] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk20 = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk21 = *src;
        src++;
        for (j = 0; j < 6; j++) {
            GLB_DATA->unk1DA8[i].unk22[j].type = *(u16 *)src;
            src += 2;
            GLB_DATA->unk1DA8[i].unk22[j].part = *(u16 *)src;
            src += 2;
        }
        for (j = 0; j < 6; j++) {
            GLB_DATA->unk1DA8[i].unk3A[j].type = *(u16 *)src;
            src += 2;
            GLB_DATA->unk1DA8[i].unk3A[j].part = *(u16 *)src;
            src += 2;
        }
        GLB_DATA->unk1DA8[i].unk52[0] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk52[1] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk52[2] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk52[3] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk52[4] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk52[5] = *(u16 *)src;
        src += 2;
        for (j = 0; j < 4; j++) {
            GLB_DATA->unk1DA8[i].unk52[j + 6] = *(u16 *)src;
            src += 2;
        }
        GLB_DATA->unk1DA8[i].unk66[0] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[1] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[2] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[3] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[4] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[5] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[6] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[7] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[8] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[9] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[10] = *src;
        src += 4;
        GLB_DATA->unk1DA8[i].unk74 = *(s32 *)src;
        src += 4;
        GLB_DATA->unk1DA8[i].unk78 = *(s32 *)src;
        src += 4;
    }
}

/* from ovl/title/work/t008/func_0051ADA8.c */
/* Copies section 2 of the global data file (the item table) into the game data. */
void func_0051ADA8(void *data)
{
    u8 *src = func_0051C1F8(data, 2);
    s32 i;

    for (i = 0; i < 983; i++) {
        strcpy((char *)&GLB_DATA->unk22FC[i].unk0, (char *)src);
        src += 0x1E;
        GLB_DATA->unk22FC[i].unk1E = *src;
        src++;
        GLB_DATA->unk22FC[i].unk1F = *src;
        src++;
        GLB_DATA->unk22FC[i].unk20 = *(u16 *)src;
        src += 4;
        GLB_DATA->unk22FC[i].unk24 = *(s32 *)src;
        src += 4;
    }
}

/* from ovl/title/work/t008/func_0051AE50.c */
/* Copies section 3 of the global data file (131 six-byte records) into the game data. */
void func_0051AE50(void *data)
{
    u8 *src = func_0051C1F8(data, 3);
    s32 i;

    for (i = 0; i < 131; i++) {
        GLB_DATA->unkBC94[i].unk0 = *src;
        src++;
        GLB_DATA->unkBC94[i].unk1 = *src;
        src++;
        GLB_DATA->unkBC94[i].unk2 = *src;
        src++;
        GLB_DATA->unkBC94[i].unk3[0] = *src;
        src++;
        GLB_DATA->unkBC94[i].unk3[1] = *src;
        src++;
        GLB_DATA->unkBC94[i].unk5 = *src;
        src++;
    }
}

/* from ovl/title/work/t009/func_0051AED0.c */
/* Unpacks table 4 of the global data file into the equipment records. */
void func_0051AED0(void *data)
{
    u8 *src;
    s32 i;

    src = func_0051C1F8(data, 4);
    for (i = 0; i < 440; i++) {
        GLB_DATA->unkBFA8[i].unk0 = *src;
        src += 2;
        GLB_DATA->unkBFA8[i].unk2 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkBFA8[i].unk4 = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk5 = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk6 = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk7 = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk8 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkBFA8[i].unkA = *(u16 *)src;
        src += 2;
        GLB_DATA->unkBFA8[i].unkC = *(u16 *)src;
        src += 2;
        GLB_DATA->unkBFA8[i].unkE = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unkF = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk10 = *(s32 *)src;
        src += 4;
        GLB_DATA->unkBFA8[i].unk14 = *src;
        src += 2;
        GLB_DATA->unkBFA8[i].unk16 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkBFA8[i].unk18 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkBFA8[i].unk1A = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk1B = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk1C = *src;
        src += 4;
    }
}

/* from ovl/title/work/t009/func_0051AFE0.c */
/* Unpacks table 5 of the global data file into the weapon records. */
void func_0051AFE0(void *data)
{
    u8 *src;
    s32 i;

    src = func_0051C1F8(data, 5);
    for (i = 0; i < 412; i++) {
        GLB_DATA->unkF6A8[i].unk0 = *src;
        src += 1;
        GLB_DATA->unkF6A8[i].unk1 = *src;
        src += 1;
        GLB_DATA->unkF6A8[i].unk2 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkF6A8[i].unk4 = *src;
        src += 2;
        GLB_DATA->unkF6A8[i].unk6 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkF6A8[i].unk8 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkF6A8[i].unkA = *(u16 *)src;
        src += 2;
        GLB_DATA->unkF6A8[i].unkC = *(u16 *)src;
        src += 2;
        GLB_DATA->unkF6A8[i].unkE = *(u16 *)src;
        src += 2;
        GLB_DATA->unkF6A8[i].unk10 = *(s32 *)src;
        src += 4;
    }
}

/* from ovl/title/work/t009/func_0051B090.c */
/* Copies table 6 of the global data file (70 records of 0x22 bytes). */
void func_0051B090(void *data)
{
    GlbRec116D8 *src;
    s32 i;

    src = (GlbRec116D8 *)func_0051C1F8(data, 6);
    for (i = 0; i < 70; i++) {
        GLB_DATA->unk116D8[i] = *src++;
    }
}

/* from ovl/title/work/t009/func_0051B120.c */
/* Copies table 7 of the global data file (111 records of 0x23 bytes). */
void func_0051B120(void *data)
{
    GlbRec12024 *src;
    s32 i;

    src = (GlbRec12024 *)func_0051C1F8(data, 7);
    for (i = 0; i < 111; i++) {
        GLB_DATA->unk12024[i] = *src++;
    }
}

/* from ovl/title/work/t009/func_0051B1B8.c */
/* Copies table 8 of the global data file (270 records of 0x14 bytes). */
void func_0051B1B8(void *data)
{
    GlbRec12FB0 *src;
    s32 i;

    src = (GlbRec12FB0 *)func_0051C1F8(data, 8);
    for (i = 0; i < 270; i++) {
        GLB_DATA->unk12FB0[i] = *src++;
    }
}

/* from ovl/title/work/t009/func_0051B228.c */
/* Unpacks table 9 of the global data file (270 named records of 0x70 bytes). */
void func_0051B228(void *data)
{
    u8 *src;
    s32 i;
    s32 j;

    src = func_0051C1F8(data, 9);
    for (i = 0; i < 270; i++) {
        strcpy((char *)&GLB_DATA->unk144C8[i].unk0, (char *)src);
        src += 0xE;
        GLB_DATA->unk144C8[i].unkE = *src;
        src += 2;
        GLB_DATA->unk144C8[i].unk10[0] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk144C8[i].unk10[1] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk144C8[i].unk10[2] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk144C8[i].unk10[3] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk144C8[i].unk10[4] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk144C8[i].unk10[5] = *(u16 *)src;
        src += 2;
        for (j = 0; j < 28; j++) {
            GLB_DATA->unk144C8[i].unk1C[j] = *(u16 *)src;
            src += 2;
        }
        for (j = 0; j < 14; j++) {
            GLB_DATA->unk144C8[i].unk54[j] = *(u16 *)src;
            src += 2;
        }
    }
}

/* from ovl/title/work/t009/func_0051B3B8.c */
/* Unpacks table 10 of the global data file (270 named records of 0x64 bytes). */
void func_0051B3B8(void *data)
{
    u8 *src;
    s32 i;
    s32 j;

    src = func_0051C1F8(data, 10);
    for (i = 0; i < 270; i++) {
        strcpy((char *)&GLB_DATA->unk1BAE8[i].unk0, (char *)src);
        src += 0x12;
        GLB_DATA->unk1BAE8[i].unk12 = *src;
        src += 1;
        GLB_DATA->unk1BAE8[i].unk13 = *src;
        src += 1;
        GLB_DATA->unk1BAE8[i].unk14 = *(s32 *)src;
        src += 4;
        GLB_DATA->unk1BAE8[i].unk18[0] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1BAE8[i].unk18[1] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1BAE8[i].unk18[2] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1BAE8[i].unk18[3] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1BAE8[i].unk20 = *(u16 *)src;
        src += 2;
        for (j = 0; j < 6; j++) {
            GLB_DATA->unk1BAE8[i].unk22[j].type = *(u16 *)src;
            src += 2;
            GLB_DATA->unk1BAE8[i].unk22[j].part = *(u16 *)src;
            src += 2;
        }
        GLB_DATA->unk1BAE8[i].unk3A[0] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1BAE8[i].unk3A[1] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1BAE8[i].unk3A[2] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1BAE8[i].unk3A[3] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1BAE8[i].unk3A[4] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1BAE8[i].unk3A[5] = *(u16 *)src;
        src += 2;
        for (j = 0; j < 4; j++) {
            GLB_DATA->unk1BAE8[i].unk3A[j + 6] = *(u16 *)src;
            src += 2;
        }
        GLB_DATA->unk1BAE8[i].unk4E[0] = *src;
        src += 1;
        GLB_DATA->unk1BAE8[i].unk4E[1] = *src;
        src += 1;
        GLB_DATA->unk1BAE8[i].unk4E[2] = *src;
        src += 1;
        GLB_DATA->unk1BAE8[i].unk4E[3] = *src;
        src += 1;
        GLB_DATA->unk1BAE8[i].unk4E[4] = *src;
        src += 1;
        GLB_DATA->unk1BAE8[i].unk4E[5] = *src;
        src += 1;
        GLB_DATA->unk1BAE8[i].unk4E[6] = *src;
        src += 1;
        GLB_DATA->unk1BAE8[i].unk4E[7] = *src;
        src += 1;
        GLB_DATA->unk1BAE8[i].unk4E[8] = *src;
        src += 1;
        GLB_DATA->unk1BAE8[i].unk4E[9] = *src;
        src += 1;
        GLB_DATA->unk1BAE8[i].unk4E[10] = *src;
        src += 4;
        GLB_DATA->unk1BAE8[i].unk5C = *(s32 *)src;
        src += 4;
        GLB_DATA->unk1BAE8[i].unk60 = *(s32 *)src;
        src += 4;
    }
}

/* from ovl/title/work/t009/func_0051B650.c */
/* Recalculates the unit status of all 11 character records. */
void func_0051B650(void)
{
    s32 i;

    for (i = 0; i < 11; i++) {
        GLB_SetCharaUnitStatus((GlbCharaUnit *)&GLB_DATA->unk1DA8[i]);
    }
}

/* from ovl/title/work/t009/func_0051B6A0.c */
/* Adds count to the stock of an item, registering it in the first free slot of the item list when it is new. */
void func_0051B6A0(u16 item, s16 count)
{
    s32 i;
    u16 slot;

    for (i = 0; i < 983; i++) {
        if (GLB_DATA->unk4[i] == item) {
            slot = GLB_DATA->unk4[i];
            break;
        }
        if (GLB_DATA->unk4[i] == 0xFFFF) {
            GLB_DATA->unk4[i] = item;
            slot = GLB_DATA->unk4[i];
            break;
        }
    }
    GLB_DATA->unk7B2[slot] += count;
}

/* from ovl/title/work/t010/func_0051B730.c */
/* Puts a unit body item (kind 2, parts type 0) into the first free stock unit slot, named after the item up to "本体". */
void func_0051B730(u16 itemNo)
{
    GlbStockUnit *stock;
    s32 found;
    s32 i;

    if (GLB_STOCK->item[itemNo].kind != 2) {
        return;
    }
    if (GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unk0 != 0) {
        return;
    }
    found = -1;
    for (i = 0; i < 45; i++) {
        if (GLB_STOCK->stock[i].itemNo == 0xFFFF) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        PS2_SysError2("STOCK_UNIT AKI NASHI");
    }
    stock = &GLB_STOCK->stock[i];
    for (i = 0; i < 18; i++) {
        if (strncmp(&GLB_STOCK->item[itemNo].name[i], "\x96\x7B\x91\xCC", 4) == 0) {
            stock->name[i] = 0;
            break;
        }
        stock->name[i] = GLB_STOCK->item[itemNo].name[i];
    }
    stock->unk12 = 0;
    stock->unk13 = 0;
    stock->unk14 = 0;
    stock->unk15 = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unk4;
    stock->unk16 = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unk2;
    stock->unk18 = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unk6;
    stock->unk1A = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unk8;
    stock->unk1C = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unkA;
    stock->unk1E = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unkC;
    stock->itemNo = itemNo;
    stock->unk22[0] = 0xFFFF;
    stock->unk22[1] = 0xFFFF;
    stock->unk22[2] = 0xFFFF;
    stock->unk22[3] = 0xFFFF;
    stock->unk22[4] = 0xFFFF;
    stock->unk22[5] = 0xFFFF;
    stock->unk22[6] = 0xFFFF;
    stock->unk22[7] = 0xFFFF;
    stock->unk32 = 0xFFFF;
    stock->unk34[0] = 0;
    stock->unk34[1] = 0;
    stock->unk34[2] = 0;
    stock->unk34[3] = 0;
    stock->unk34[4] = 0;
    stock->unk34[5] = 0;
    stock->unk40 = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unk10;
    stock->unk44 = 0;
}

/* from ovl/title/work/t010/func_0051B9D0.c */
/* Works out the mount position of all six sub equipment slots of every character unit and enemy unit. */
void func_0051B9D0(void)
{
    s32 i;
    s32 slot;

    for (i = 0; i < 11; i++) {
        for (slot = 0; slot < 6; slot++) {
            GLB_SetCharaUnitSobiIchi((GlbCharaUnit *)0x01FDEDA8 + i, slot);
        }
    }
    for (i = 0; i < 270; i++) {
        for (slot = 0; slot < 6; slot++) {
            func_0051BAA8((GlbEnemyUnit *)0x01FF8AE8 + i, slot);
        }
    }
}

/* from ovl/title/work/t010/func_0051BAA8.c */
/* Decides the mount position (sobi ichi) of the equipment in one slot of an enemy unit. */
void func_0051BAA8(GlbEnemyUnit *unit, s32 slot)
{
    u16 ichi;
    u16 equipNo;
    u16 partNo;
    s32 i;

    if (unit->sobi[slot].itemNo == 0xFFFF) {
        unit->sobi[slot].ichi = 0xFFFF;
        return;
    }
    equipNo = (&GLB_GetFixedData()->item[0])[unit->sobi[slot].itemNo].infoNo;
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
            if (unit->parts[4] != 0xFFFF) {
                if (GLB_GetFixedData()->parts[unit->parts[4]].unkE == unit->sobi[slot].itemNo) {
                    ichi = 4;
                    if (GLB_GetFixedData()->parts[unit->parts[3]].unkE == unit->sobi[slot].itemNo) {
                        for (i = 0; i < 6; i++) {
                            if (unit->sobi[i].itemNo != 0xFFFF && unit->sobi[i].ichi == 4) {
                                ichi = 3;
                                break;
                            }
                        }
                    }
                } else if (GLB_GetFixedData()->parts[unit->parts[3]].unkE == unit->sobi[slot].itemNo) {
                    ichi = 3;
                }
            } else {
                ichi = 4;
                for (i = 0; i < 6; i++) {
                    if (unit->sobi[i].itemNo != 0xFFFF && unit->sobi[i].ichi == 4) {
                        ichi = 3;
                        break;
                    }
                }
            }
        }
        break;
    }
    unit->sobi[slot].ichi = ichi;
}

/* from ovl/title/work/t010/func_0051BD78.c */
/* Sets up the extra equipment of all eleven character units of the fixed game data. */
void func_0051BD78(void)
{
    s32 i;

    for (i = 0; i < 11; i++) {
        GLB_SetCharaUnitExSobi((LdmsUnitModel *)0x01FDEDA8 + i);
    }
}

/* from ovl/title/work/t011/func_0051BDC8.c */
/* Gives every item its sort category (unk1E) from its kind and the sub-type of the record it refers to. */
void func_0051BDC8(void)
{
    s32 i;

    for (i = 0; i < 983; i++) {
        switch (GLB_DATA->unk22FC[i].unk1F) {
        case 0:
            switch (GLB_DATA->unkBC94[GLB_DATA->unk22FC[i].unk20].unk1) {
            case 0:
            case 1:
            case 2:
                GLB_DATA->unk22FC[i].unk1E = 0;
                break;
            case 3:
                GLB_DATA->unk22FC[i].unk1E = 1;
                break;
            case 4:
            case 5:
                GLB_DATA->unk22FC[i].unk1E = 2;
                break;
            case 6:
            case 7:
                GLB_DATA->unk22FC[i].unk1E = 13;
                break;
            }
            break;
        case 1:
            switch (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[i].unk20].unkE) {
            case 0:
                switch (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[i].unk20].unkF) {
                case 1:
                    GLB_DATA->unk22FC[i].unk1E = 3;
                    break;
                case 2:
                    GLB_DATA->unk22FC[i].unk1E = 4;
                    break;
                case 3:
                    GLB_DATA->unk22FC[i].unk1E = 5;
                    break;
                default:
                    GLB_DATA->unk22FC[i].unk1E = 11;
                    break;
                }
                break;
            case 1:
                GLB_DATA->unk22FC[i].unk1E = 6;
                break;
            case 2:
                GLB_DATA->unk22FC[i].unk1E = 7;
                break;
            case 3:
                switch (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[i].unk20].unkF) {
                case 0x11:
                case 0x12:
                case 0x13:
                case 0x14:
                    GLB_DATA->unk22FC[i].unk1E = 8;
                    break;
                case 0x1C:
                case 0x1E:
                    GLB_DATA->unk22FC[i].unk1E = 10;
                    break;
                }
                break;
            case 4:
                GLB_DATA->unk22FC[i].unk1E = 9;
                break;
            case 5:
                switch (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[i].unk20].unkF) {
                case 4:
                    GLB_DATA->unk22FC[i].unk1E = 11;
                    break;
                case 0x1F:
                case 0x20:
                case 0x21:
                case 0x22:
                    GLB_DATA->unk22FC[i].unk1E = 8;
                    break;
                default:
                    GLB_DATA->unk22FC[i].unk1E = 0;
                    break;
                }
                break;
            }
            break;
        case 2:
            switch (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[i].unk20].unk0) {
            case 0:
                GLB_DATA->unk22FC[i].unk1E = 14;
                break;
            case 1:
                GLB_DATA->unk22FC[i].unk1E = 15;
                break;
            case 2:
                GLB_DATA->unk22FC[i].unk1E = 17;
                break;
            case 3:
                GLB_DATA->unk22FC[i].unk1E = 16;
                break;
            case 4:
                GLB_DATA->unk22FC[i].unk1E = 19;
                break;
            case 5:
                GLB_DATA->unk22FC[i].unk1E = 18;
                break;
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                GLB_DATA->unk22FC[i].unk1E = 20;
                break;
            }
            break;
        }
    }
    GLB_DATA->unk22FC[553].unk1E = 4;
    GLB_DATA->unk22FC[560].unk1E = 4;
}

/* from ovl/title/work/t011/func_0051C1D8.c */
/* Resets the map target data. */
void func_0051C1D8(void)
{
    InitMapTarget();
}

/* from ovl/title/work/t011/func_0051C1F8.c */
/* Returns the address of a section of a global data file from its offset table (offset rounded down to 4 bytes). */
u8 *func_0051C1F8(void *data, s32 index)
{
    return (u8 *)data + (((u32 *)data)[(u8)index + 3] >> 2 << 2);
}

/* from ovl/title/work/t011/SUBGAMEN_ItemSortWinInit.c */
/* Clears the item sort window task pointer. */
void SUBGAMEN_ItemSortWinInit(void)
{
    D_005439D8 = NULL;
}

/* from ovl/title/work/t011/SUBGAMEN_ItemSortWinOpen.c */
/* Opens the item sort window: re-opens the existing task or registers a new one and resets its work. */
void SUBGAMEN_ItemSortWinOpen(void)
{
    ItemSortWinWork *work;

    if (D_005439D8 != NULL) {
        work = (ItemSortWinWork *)D_005439D8->state;
        work->state = 2;
        work->result = -1;
        return;
    }
    D_005439D8 = SYS_RgstTask(func_0051C4C8, sizeof(ItemSortWinWork), 0x9E);
    if (D_005439D8 == NULL) {
        PS2_SysError2("SUBGAMEN_ITEMSORTWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (ItemSortWinWork *)D_005439D8->state;
    work->state = 0;
    work->closing = 0;
    work->cursorAnim = 0;
    work->pad.unk6 = 0;
    work->pad.unk4 = 0;
    work->pad.cursor = 0;
    work->pad.unk8 = 0;
    work->fade = 4;
    work->result = -1;
    work->pad.unk0 = 9;
    work->pad.unk2 = 9;
    work->camera = 3;
}

/* from ovl/title/work/t011/SUBGAMEN_ItemSortWinSuspendON.c */
/* Suspends the item sort window (sets the flag at 0x10, named closing in the shared struct). */
void SUBGAMEN_ItemSortWinSuspendON(void)
{
    ((ItemSortWinWork *)D_005439D8->state)->closing = 1;
}

/* from ovl/title/work/t011/SUBGAMEN_ItemSortWinSuspendOFF.c */
/* Resumes the item sort window and clears its result. */
void SUBGAMEN_ItemSortWinSuspendOFF(void)
{
    ItemSortWinWork *work = (ItemSortWinWork *)D_005439D8->state;

    work->state = 1;
    work->closing = 0;
    work->result = -1;
}

/* from ovl/title/work/t011/SUBGAMEN_ItemSortWinClose.c */
/* Starts closing the item sort window. */
void SUBGAMEN_ItemSortWinClose(void)
{
    ((ItemSortWinWork *)D_005439D8->state)->state = 4;
}

/* from ovl/title/work/t011/SUBGAMEN_ItemSortWinGetInfo.c */
/* Returns the result of the item sort window and the selected entry (pad.unk6 + pad.cursor). */
void SUBGAMEN_ItemSortWinGetInfo(s32 *info)
{
    ItemSortWinWork *work = (ItemSortWinWork *)D_005439D8->state;

    info[0] = work->result;
    info[1] = work->pad.unk6 + work->pad.cursor;
}

/* from ovl/title/work/t011/SUBGAMEN_ItemSortWinIsEnd.c */
/* Returns 1 when the item sort window task no longer exists. */
s32 SUBGAMEN_ItemSortWinIsEnd(void)
{
    return D_005439D8 == NULL;
}

/* from ovl/title/work/t012/SUBGAMEN_ItemSortWinReset.c */
/* Deletes the item sort window task (releasing its drawing resources if it got as far as creating them). */
void SUBGAMEN_ItemSortWinReset(void)
{
    if (D_005439D8 != NULL) {
        if (((ItemSortWinWork *)D_005439D8->state)->state != 0) {
            func_0051CFE8();
        }
        SYS_DelTask(D_005439D8);
        D_005439D8 = NULL;
    }
}

/* from ovl/title/work/t012/func_0051C3B8.c */
/* Creates the frame and the inner panel of the item sort window. */
void func_0051C3B8(void)
{
    WinDrawInitParam init;
    ItemSortWinWork *work;

    work = (ItemSortWinWork *)D_005439D8->state;
    D_00543998.unk0 = work->camera;
    D_00543998.unk4 = 0x53A;
    D_00543998.unk8 = 0xE;
    D_00543998.unkC = 0x3E;
    D_00543998.unk10 = 0xED;
    D_00543998.unk14 = 0xE9;
    D_00543998.unk1C = 0xFF;
    D_00543998.unk18 = 0xFF;
    D_00543998.unk20 = 0x9E;
    D_00543998.unk24 = 0;
    D_00543998.unk28 = 0;
    D_00543998.unk2C = 9;
    D_00543998.unk30 = 9;
    D_00543998.unk34 = 0;
    D_00543998.unk38 = D_00543930;
    D_00543998.unk3C = D_00543978;
    WIN_NormalDrawInit(&D_00543998);
    init.unk0 = work->camera;
    init.unk4 = 0x53F;
    init.unk8 = 0xED;
    init.unkC = 0xE9;
    init.unk10 = 1;
    init.unk14 = D_0052ED08;
    init.unk18 = 0;
    init.unk1C = 0;
    init.unk20 = (s32)D_0052ECE8;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/title/work/t012/func_0051C4C8.c */
/* Task of the item sort window: handles the menu input, fades the window in/out and draws the nine sort modes. */
void func_0051C4C8(Task *task)
{
    WinCursorParam cursor;
    WinDrawParam param;
    ItemSortWinWork *work;
    s32 ret;
    s32 alpha;
    s32 prevCamera;
    s32 i;
    s32 y;

    work = (ItemSortWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_0051C3B8();
        work->state = 1;
        break;
    case 1:
        ret = WIN_PadNyuryoku1(&work->pad);
        if (ret == 2) {
            work->result = 2;
            work->state = 2;
            SNDDRV_StartSound(0xFE);
        } else if (ret == 1) {
            work->result = 1;
            work->state = 2;
            SUBGAMEN_ItemSortWinSort(work->pad.cursor);
            SNDDRV_StartSound(0xFD);
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_ItemSortWinReset();
        return;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
        work->cursorAnim = 0x20;
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
        work->cursorAnim = (work->cursorAnim + 1) % 64;
    }
    alpha = work->fade * 127 / 4 + 0x80;
    D_00543998.unk18 = alpha;
    WIN_NormalDraw(&D_00543998);
    param.unk0 = 0x53F;
    param.unk4 = 1;
    param.unk8 = 0xE;
    param.unkC = 0x3E;
    param.unk10 = 0xED;
    param.unk14 = 0xE9;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = 0x9E;
    param.unk24 = 0;
    param.unk28 = (s32)D_0052ECE8;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_0052ED08;
    WIN_Draw(&param);
    cursor.prim = 0x53F;
    cursor.x = 0xE;
    cursor.y = 0x3E;
    cursor.w = 0xED;
    cursor.h = 0xE9;
    cursor.alpha = alpha;
    cursor.cursor = work->pad.cursor;
    cursor.lineHeight = 0x18;
    cursor.anim = work->cursorAnim;
    cursor.unk24 = D_0052ECE8;
    WIN_DrawCursor1(&cursor);
    FSF_SetDispArea(0xE, 0x3E, 0xED, 0xE9, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0xA0);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    prevCamera = FSF_ChangeCamera(work->camera);
    y = 0xD;
    for (i = 0; i < 9; i++) {
        FSF_MoveFocus(1, 19.0f, y);
        FSF_Print("%s", D_0052ED10[i]);
        y += 0x18;
    }
    FSF_ChangeCamera(prevCamera);
}

/* from ovl/title/work/t012/SUBGAMEN_ItemSortWinSort.c */
/* Sorts the item list of the save data: modes 7/8 by name, modes 0-6 put that item group first. */
void SUBGAMEN_ItemSortWinSort(s32 mode)
{
    u16 list[0x3D7];
    u16 bucket[7][0x3D7];
    s32 count[7];
    s32 num;
    s32 i;
    s32 j;
    s32 group;
    s32 out;

    /* compact the list: drop the empty (0xFFFF) entries */
    out = 0;
    for (i = 0; i < 0x3D7; i++) {
        if (ITEMSORT_FIXED->list[i] != 0xFFFF) {
            list[out++] = ITEMSORT_FIXED->list[i];
        }
    }
    num = out;
    if (mode == 7) {
        sortItem_Aiueo(list, 0, num - 1);
        func_0051CFB0(list, 0, num);
    } else if (mode == 8) {
        sortItem_Aiueo(list, 0, num - 1);
        func_0051CD20(list, 0, num - 1);
        func_0051CFB0(list, 0, num);
    } else {
        func_0051CE80(list, 0, num - 1);
        for (i = 0; i < 7; i++) {
            count[i] = 0;
        }
        /* distribute the items over the seven groups (the unused "out = 0" is needed for the match) */
        for (i = 0, out = 0; i < num; i++) {
            switch (ITEMSORT_FIXED->item[list[i]].kind) {
            case 0:
                if (ITEMSORT_PARTS_TYPE(list[i]) < 3) {
                    group = 0;
                } else if (ITEMSORT_PARTS_TYPE(list[i]) == 3) {
                    group = 1;
                } else if (ITEMSORT_PARTS_TYPE(list[i]) == 4 || ITEMSORT_PARTS_TYPE(list[i]) == 5) {
                    group = 2;
                } else if (ITEMSORT_PARTS_TYPE(list[i]) == 6) {
                    group = 3;
                } else if (ITEMSORT_PARTS_TYPE(list[i]) == 7) {
                    group = 3;
                }
                break;
            case 1:
                group = 4;
                break;
            case 2:
                group = 6;
                if (ITEMSORT_FIXED->weapon[ITEMSORT_FIXED->item[list[i]].no].type >= 6) {
                    group = 5;
                }
                break;
            }
            bucket[group][count[group]] = list[i];
            count[group]++;
        }
        /* write the chosen group first, then the others in order */
        out = 0;
        for (i = 0; i < count[mode]; i++) {
            ITEMSORT_FIXED->list[out++] = bucket[mode][i];
        }
        for (i = 0; i < 7; i++) {
            if (i != mode) {
                for (j = 0; j < count[i]; j++) {
                    ITEMSORT_FIXED->list[out++] = bucket[i][j];
                }
            }
        }
    }
    for (i = num; i < 0x3D7; i++) {
        ITEMSORT_FIXED->list[i] = 0xFFFF;
    }
}

/* from ovl/title/work/t012/sortItem_Aiueo.c */
/* Quicksorts list[left..right] (item numbers) by item name. */
void sortItem_Aiueo(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_0051CBB0(list, left, right);
        sortItem_Aiueo(list, left, mid - 1);
        sortItem_Aiueo(list, mid + 1, right);
    }
}

/* from ovl/title/work/t012/func_0051CBB0.c */
/* Quicksort partition by item name (pivot = list[right]); returns the final index of the pivot. */
s32 func_0051CBB0(u16 *list, s32 left, s32 right)
{
    s32 i;
    s32 j;
    u16 tmp;

    i = left - 1;
    j = right;
    for (;;) {
        while (strcmp(ITEMSORT_ITEM[list[++i]].name, ITEMSORT_ITEM[list[right]].name) < 0) {
        }
        while (--j > i && strcmp(ITEMSORT_ITEM[list[j]].name, ITEMSORT_ITEM[list[right]].name) > 0) {
        }
        if (i >= j) {
            break;
        }
        tmp = list[i];
        list[i] = list[j];
        list[j] = tmp;
    }
    tmp = list[i];
    list[i] = list[right];
    list[right] = tmp;
    return i;
}

/* from ovl/title/work/t012/func_0051CD20.c */
/* Quicksorts list[left..right] (item numbers) with the second ordering (partition: func_0051CD98). */
void func_0051CD20(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_0051CD98(list, left, right);
        func_0051CD20(list, left, mid - 1);
        func_0051CD20(list, mid + 1, right);
    }
}

/* from ovl/title/work/t013/func_0051CD98.c */
/* Quicksort partition of an item id list, descending by each item's count in the item box; returns the pivot's final index. */
s32 func_0051CD98(u16 *list, s32 lo, s32 hi)
{
    s32 i = lo - 1;
    s32 j = hi;
    u16 tmp;

    for (;;) {
        while (GLB_ITEM_BOX->count[list[hi]] < GLB_ITEM_BOX->count[list[++i]]) {
        }
        while (i < --j && GLB_ITEM_BOX->count[list[j]] < GLB_ITEM_BOX->count[list[hi]]) {
        }
        if (i >= j) {
            break;
        }
        tmp = list[i];
        list[i] = list[j];
        list[j] = tmp;
    }
    tmp = list[i];
    list[i] = list[hi];
    list[hi] = tmp;
    return i;
}

/* from ovl/title/work/t013/func_0051CE80.c */
/* Quicksorts list[lo..hi] in ascending order. */
void func_0051CE80(u16 *list, s32 lo, s32 hi)
{
    s32 mid;

    if (lo < hi) {
        mid = func_0051CEF8(list, lo, hi);
        func_0051CE80(list, lo, mid - 1);
        func_0051CE80(list, mid + 1, hi);
    }
}

/* from ovl/title/work/t013/func_0051CEF8.c */
/* Quicksort partition of a u16 list in ascending order; returns the pivot's final index. */
s32 func_0051CEF8(u16 *list, s32 lo, s32 hi)
{
    s32 i = lo - 1;
    s32 j = hi;
    u16 tmp;

    for (;;) {
        while (list[++i] < list[hi]) {
        }
        while (i < --j && list[j] > list[hi]) {
        }
        if (i >= j) {
            break;
        }
        tmp = list[i];
        list[i] = list[j];
        list[j] = tmp;
    }
    tmp = list[i];
    list[i] = list[hi];
    list[hi] = tmp;
    return i;
}

/* from ovl/title/work/t013/func_0051CFB0.c */
/* Copies count ids into the item box id list starting at index. */
void func_0051CFB0(u16 *src, s32 index, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++) {
        GLB_ITEM_BOX->id[index + i] = src[i];
    }
}

/* from ovl/title/work/t013/func_0051CFE8.c */
/* Unlinks the 2D draw primitives 0x53A-0x53F. */
void func_0051CFE8(void)
{
    s32 id;

    for (id = 0x53A; id < 0x540; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}

/* from ovl/title/work/t013/SUBGAMEN_KakuninWinInit.c */
/* Clears the confirmation window's task pointer. */
void SUBGAMEN_KakuninWinInit(void)
{
    D_0052ED80 = NULL;
}

/* from ovl/title/work/t013/SUBGAMEN_KakuninWinOpen.c */
/* Opens the confirmation window: registers its task and copies the message and choices. */
void SUBGAMEN_KakuninWinOpen(KakuninWinParam *param)
{
    s32 widths[4] = { 0, 0, 0x70, 0x70 };
    KakuninWinWork *work;
    s32 i;

    if (D_0052ED80 != NULL) {
        SUBGAMEN_KakuninWinReset();
    }
    D_0052ED80 = SYS_RgstTask(func_0051D3A8, 0x48, 0xFA);
    work = (KakuninWinWork *)D_0052ED80->state;
    work->result = -1;
    work->state = 0;
    work->type = param->type;
    work->unk28 = param->unk0;
    work->choiceCount = param->choiceCount;
    work->width = widths[param->choiceCount];
    if (param->msg16 != NULL) {
        u16 *src = param->msg16;

        for (i = 0; i < 8 && src != NULL && *src != 0xFFFF; i++, src++) {
            work->msg[i] = *src;
        }
        work->msg[i] = 0xFFFF;
    }
    if (param->msg32 != NULL) {
        s32 *src = param->msg32;

        for (i = 0; i < 8 && src != NULL && *src != 0xFFFF; i++, src++) {
            work->msg[i] = *src;
        }
        work->msg[i] = 0xFFFF;
    }
    work->unk44 = 3;
    for (i = 0; i < work->choiceCount; i++) {
        work->choice[i] = param->choice[i];
    }
    func_0051D290();
}

/* from ovl/title/work/t013/SUBGAMEN_KakuninWinClose.c */
/* Starts closing the confirmation window. */
void SUBGAMEN_KakuninWinClose(void)
{
    ((KakuninWinWork *)D_0052ED80->state)->state = 4;
}

/* from ovl/title/work/t013/SUBGAMEN_KakuninWinGetInfo.c */
/* Returns the confirmation window's result and type. */
void SUBGAMEN_KakuninWinGetInfo(KakuninWinInfo *info)
{
    KakuninWinWork *work = (KakuninWinWork *)D_0052ED80->state;

    info->result = work->result;
    info->type = work->type;
}

/* from ovl/title/work/t013/SUBGAMEN_KakuninWinIsEnd.c */
/* Returns 1 when the confirmation window's task is gone. */
s32 SUBGAMEN_KakuninWinIsEnd(void)
{
    return D_0052ED80 == NULL;
}

/* from ovl/title/work/t014/SUBGAMEN_KakuninWinReset.c */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void SUBGAMEN_KakuninWinReset(void)
{
    if (D_0052ED80 != NULL) {
        func_0051D968();
        SYS_DelTask(D_0052ED80);
        D_0052ED80 = NULL;
    }
}

/* from ovl/title/work/t014/func_0051D290.c */
/* Sets up the confirmation window's frame and its cursor panel. */
void func_0051D290(void)
{
    WinDrawInitParam init;
    KakuninWinWork *work = (KakuninWinWork *)D_0052ED80->state;

    D_00543A48.unk0 = work->unk44;
    D_00543A48.unk4 = 0x267;
    D_00543A48.unk8 = 0x70;
    D_00543A48.unkC = 0x59;
    D_00543A48.unk10 = 0x120;
    D_00543A48.unk14 = 0xC3;
    D_00543A48.unk1C = 0xFF;
    D_00543A48.unk18 = 0xFF;
    D_00543A48.unk20 = 0xB2;
    D_00543A48.unk24 = 0;
    D_00543A48.unk28 = 0;
    D_00543A48.unk2C = 9;
    D_00543A48.unk30 = 9;
    D_00543A48.unk34 = 0;
    D_00543A48.unk38 = D_005439E0;
    D_00543A48.unk3C = D_00543A28;
    WIN_NormalDrawInit(&D_00543A48);
    D_0052ED38[9] = work->width;
    init.unk0 = work->unk44;
    init.unk4 = 0x26C;
    init.unk8 = 0x120;
    init.unkC = 0xC3;
    init.unk10 = 1;
    init.unk14 = D_0052ED58;
    init.unk18 = 0;
    init.unk1C = NULL;
    init.unk20 = (s32)D_0052ED38;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/title/work/t014/func_0051D3A8.c */
/* Confirmation window task: moves the cursor, handles decide/cancel and draws the message (with inserted names) and the choices. */
void func_0051D3A8(Task *task)
{
    WinCursorParam cursorParam;
    WinDrawParam drawParam;
    char text[0x200];
    s32 tagLen;
    s32 oldCamera;
    KakuninWinWork *work = (KakuninWinWork *)task->state;
    char *src;
    s32 argNo;
    s32 pos;
    s32 found;
    s32 i;
    s32 nameLen;

    switch (work->state) {
    case 0:
        work->state = 1;
        break;
    case 1:
        if (work->choiceCount >= 2) {
            if (sys_padRepeat[0] & 0x1000) {
                if (work->type != 0 || (sys_padTrig[0] & 0x1000)) {
                    work->type = (work->type + work->choiceCount - 1) % work->choiceCount;
                    SNDDRV_StartSound(0xFC);
                }
            } else if (sys_padRepeat[0] & 0x4000) {
                if (work->type != work->choiceCount - 1 || (sys_padTrig[0] & 0x4000)) {
                    work->type = (work->type + 1) % work->choiceCount;
                    SNDDRV_StartSound(0xFC);
                }
            }
            if (sys_padTrig[0] & 0x20) {
                work->state = work->result = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                work->result = 1;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            }
        } else {
            if (sys_padTrig[0] & 0x20) {
                work->state = work->result = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                work->result = 1;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            }
        }
        break;
    case 2:
        break;
    }
    WIN_NormalDraw(&D_00543A48);
    if (work->choiceCount >= 2) {
        drawParam.unk0 = 0x26C;
        drawParam.unk4 = 1;
        drawParam.unk8 = 0x70;
        drawParam.unkC = 0x59;
        drawParam.unk10 = 0x120;
        drawParam.unk14 = 0xC3;
        drawParam.unk18 = 0xFF;
        drawParam.unk1C = 0xFF;
        drawParam.unk20 = 0xB2;
        drawParam.unk24 = NULL;
        drawParam.unk28 = (s32)D_0052ED38;
        drawParam.unk2C = 0;
        drawParam.unk30 = 0;
        drawParam.unk34 = 0;
        drawParam.unk38 = D_0052ED58;
        WIN_Draw(&drawParam);
        cursorParam.prim = 0x26C;
        cursorParam.x = 0x70;
        cursorParam.y = 0x59;
        cursorParam.w = 0x120;
        cursorParam.h = 0xC3;
        cursorParam.alpha = 0xFF;
        cursorParam.cursor = work->type;
        cursorParam.lineHeight = 0x18;
        cursorParam.anim = 0x20;
        cursorParam.unk24 = (u8 *)D_0052ED38;
        WIN_DrawCursor1(&cursorParam);
    }
    if (work->state == 4) {
        SUBGAMEN_KakuninWinReset();
        return;
    }
    FSF_SetDispArea(0x70, 0x59, 0x120, 0xC3, 0xF);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0xB4);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    oldCamera = FSF_ChangeCamera(work->unk44);
    pos = 0;
    src = (char *)work->unk28;
    argNo = 0;
    while (*src != 0) {
        found = 0;
        for (i = 0; i < 8; i++) {
            tagLen = strlen(D_0052ED60[i]);
            if (strncmp(src, D_0052ED60[i], tagLen) == 0) {
                found = 1;
                break;
            }
        }
        if (found) {
            if (i == 6) {
                if (work->msg[argNo] >= 0) {
                    nameLen = strlen((char *)(0x01FDEDA8 + work->msg[argNo] * 0x7C));
                    strncpy(text + pos, (char *)(0x01FDEDA8 + work->msg[argNo] * 0x7C), nameLen);
                } else {
                    nameLen = strlen((char *)(0x01FDDB90 + -work->msg[argNo] * 0x48));
                    strncpy(text + pos, (char *)(0x01FDDB90 + -work->msg[argNo] * 0x48), nameLen);
                }
            } else if (i == 7) {
                nameLen = strlen((char *)(0x01FDE880 + work->msg[argNo] * 0x78));
                strncpy(text + pos, (char *)(0x01FDE880 + work->msg[argNo] * 0x78), nameLen);
            } else {
                nameLen = strlen((char *)(0x01FDF2FC + work->msg[argNo] * 0x28));
                strncpy(text + pos, (char *)(0x01FDF2FC + work->msg[argNo] * 0x28), nameLen);
            }
            pos += nameLen;
            argNo++;
            src += tagLen;
        } else {
            text[pos++] = *src++;
        }
    }
    text[pos] = 0;
    FSF_MoveFocus(1, 15.0f, 19.0f);
    FSF_Print("%s", text);
    FSF_ChangeCamera(oldCamera);
    FSF_SetDispArea(0x70, 0x59, 0x120, 0xC3, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0xB4);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    oldCamera = FSF_ChangeCamera(work->unk44);
    for (i = 0; i < work->choiceCount; i++) {
        FSF_MoveFocus(1, 15.0f, work->width + 2 + i * 0x18);
        FSF_Print("%s", (char *)work->choice[i]);
    }
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/title/work/t014/func_0051D968.c */
/* Unlinks the confirmation window's 2D draw primitives (0x267-0x26C). */
void func_0051D968(void)
{
    s32 prim;

    for (prim = 0x267; prim < 0x26D; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}

/* from ovl/title/work/t014/MCK_StartMcCheck.c */
/* Starts the memory card check task. */
void MCK_StartMcCheck(void)
{
    McCheckWork *work;

    D_00543B10 = SYS_RgstTask(func_0051DA28, 0x14, 0xFF);
    work = (McCheckWork *)D_00543B10->state;
    work->state = 0;
    work->isEnd = 0;
    work->unkC = 0;
}

/* from ovl/title/work/t014/MCK_McCheckIsEnd.c */
/* Returns 1 (and deletes the task) once the memory card check has finished. */
s32 MCK_McCheckIsEnd(void)
{
    McCheckWork *work = (McCheckWork *)D_00543B10->state;

    if (work->isEnd == 1) {
        SYS_DelTask(D_00543B10);
        D_00543B10 = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/title/work/t014/func_0051DA28.c */
/* Memory card check task: checks the card in two steps and shows the result windows. */
void func_0051DA28(Task *task)
{
    McCheckWork *work = (McCheckWork *)task->state;
    s32 result;

    switch (work->state) {
    case 0:
        MCW_OpenMcWindow(0);
        work->nextState = 1;
        work->state = 5;
        break;
    case 1:
        result = func_0051DBF0(0, 0);
        if (result == 1) {
            MCW_CloseMcWindow();
            work->nextState = 7;
            work->state = 6;
        } else if (result == 2) {
            work->state = 2;
            work->unkC = 0;
        } else if (result == 3) {
            work->unkC = 1;
            work->state = 2;
        }
        break;
    case 2:
        result = func_0051DBF0(1, 0);
        if (result == 1) {
            MCW_CloseMcWindow();
            work->nextState = 7;
            work->state = 6;
        } else if (result == 2) {
            MCW_CloseMcWindow();
            if (work->unkC == 1) {
                work->message = 0x12;
            } else {
                work->message = 0x11;
            }
            work->nextState = 3;
            work->state = 6;
        } else if (result == 3) {
            MCW_CloseMcWindow();
            work->message = 0x12;
            work->nextState = result;
            work->state = 6;
        }
        break;
    case 3:
        MCW_OpenMcWindow(work->message);
        work->state = 4;
        break;
    case 4:
        result = MCW_GetMcWindowKey();
        if (result == 1) {
            MCW_CloseMcWindow();
            work->nextState = 0;
            work->state = 6;
        } else if (result == 0) {
            MCW_CloseMcWindow();
            work->nextState = 7;
            work->state = 6;
        }
        break;
    case 5:
        if (MCW_OpenMcWindowIsEnd() == 1) {
            work->state = work->nextState;
        }
        break;
    case 6:
        if (MCW_CloseMcWindowIsEnd() == 1) {
            work->state = work->nextState;
        }
        break;
    case 7:
        work->isEnd = 1;
        work->state = 8;
        break;
    case 8:
        break;
    }
}

/* from ovl/title/work/t015/func_0051DBF0.c */
/* Memory card check state machine: 0 = busy, 1 = save data can be made, 2 = no card, 3 = not enough free space. */
s32 func_0051DBF0(s32 port, s32 slot)
{
    s32 ret;

    switch (D_0052EE38) {
    case 0:
        MC_SetPort(port);
        MC_SetSlot(slot);
        D_0052EE38 = 1;
        break;
    case 1:
        if (MC_GetInfo(&D_00543AC4, &D_00543AC8, &D_00543ACC) == 1) {
            if (D_00543AC4 != 2) {
                D_0052EE38 = 0;
                return 2;
            }
            if (D_00543ACC == 0) {
                D_0052EE38 = 0;
                return 1;
            }
            strcpy(D_00543AD0, "/BASLUS-21270G*");
            D_0052EE38 = 2;
        }
        break;
    case 2:
        ret = MC_GetDir(D_00543AD0, 0x10, D_00543B40);
        if (ret == -1 || ret == -2) {
            D_0052EE38 = 0;
            return 2;
        }
        if (ret == -3) {
            printf("FREE = %d\n", D_00543AC8);
            printf("SECTOR_SIZE %d\n", 0x5E);
            if ((u32)D_00543AC8 < 0x5E) {
                D_0052EE38 = 0;
                return 3;
            }
            D_0052EE38 = 0;
            return 1;
        }
        if (ret > 0) {
            D_0052EE38 = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* from ovl/title/work/t015/INPUTNAME_Init.c */
/* Clears the name input task pointer. */
void INPUTNAME_Init(void)
{
    D_00543F40 = NULL;
}

/* from ovl/title/work/t015/INPUTNAME_Open.c */
/* Starts the name input task: mode 0 names the hero, otherwise a character (id >= 0) or mobile suit (id < 0). */
void INPUTNAME_Open(s32 mode, s32 id)
{
    InputNameWork *work;
    s32 i;
    u16 nameMsg;

    D_00543F40 = SYS_RgstTask(func_0051E168, 0x40, 0xFE);
    if (D_00543F40 == NULL) {
        PS2_SysError2("INPUTNAME_OPEN::RGST TASK FAILED\n");
    }
    work = (InputNameWork *)D_00543F40->state;
    work->result = -1;
    work->state = 0;
    work->mode = mode;
    if (mode == 0) {
        strcpy((char *)work->name, "            ");
        strcpy((char *)work->name, "Tristan");
        work->titleMsg = D_0052EE58[0] + id;
    } else {
        strcpy((char *)work->name, "                ");
        i = 0;
        if (id >= 0) {
            for (; INPUTNAME_GLB->chara[id].name[i] != 0; i++) {
                work->name[i] = INPUTNAME_GLB->chara[id].name[i];
            }
        } else {
            for (; INPUTNAME_GLB->ms[-id - 1].name[i] != 0; i++) {
                work->name[i] = INPUTNAME_GLB->ms[-id - 1].name[i];
            }
        }
        if (id >= 0) {
            nameMsg = GAME_FIXED_DATA->unit[id].modelId;
        } else {
            nameMsg = GAME_FIXED_DATA->ms[~id].modelId;
        }
        work->titleMsg = D_0052EE58[mode] + nameMsg;
    }
    work->texture[0] = -1;
    work->texture[1] = -1;
    work->readId = -1;
    work->suspend = 0;
    work->unk16 = 4;
    work->primBase = 0x3FB;
    work->unk3C = 3;
    work->unk38 = 0x80;
}

/* from ovl/title/work/t015/INPUTNAME_SuspendON.c */
/* Suspends the name input screen. */
void INPUTNAME_SuspendON(void)
{
    ((InputNameWork *)D_00543F40->state)->suspend = 1;
}

/* from ovl/title/work/t015/INPUTNAME_SuspendOFF.c */
/* Resumes the name input screen and clears its result. */
void INPUTNAME_SuspendOFF(void)
{
    InputNameWork *work = (InputNameWork *)D_00543F40->state;

    work->result = -1;
    work->suspend = 0;
    work->state = 6;
}

/* from ovl/title/work/t015/INPUTNAME_Close.c */
/* Asks the name input screen to close. */
void INPUTNAME_Close(void)
{
    ((InputNameWork *)D_00543F40->state)->state = 8;
}

/* from ovl/title/work/t015/INPUTNAME_IsEnd.c */
/* Returns 1 when the name input task is gone. */
s32 INPUTNAME_IsEnd(void)
{
    return D_00543F40 == NULL;
}

/* from ovl/title/work/t015/INPUTNAME_GetInfo.c */
/* Stores the result of the name input screen. */
void INPUTNAME_GetInfo(s32 *result)
{
    InputNameWork *work = (InputNameWork *)D_00543F40->state;

    *result = work->result;
}

/* from ovl/title/work/t015/INPUTNAME_GetName.c */
/* Copies the entered name to the caller's buffer. */
void INPUTNAME_GetName(char *dst)
{
    InputNameWork *work = (InputNameWork *)D_00543F40->state;

    strcpy(dst, (char *)work->name);
}

/* from ovl/title/work/t015/INPUTNAME_Reset.c */
/* Removes the name input task with its draw prims, textures and pending disc read. */
void INPUTNAME_Reset(void)
{
    InputNameWork *work;
    s32 i;

    if (D_00543F40 != NULL) {
        work = (InputNameWork *)D_00543F40->state;
        if (work->state == 5 || work->state == 8) {
            FADE_Reset();
        }
        if (work->state >= 5) {
            for (i = 0; i < 90; i++) {
                B3D_UnLink2DDrawPrim(work->primBase + i);
            }
        }
        if (work->texture[0] != -1) {
            B3D_DelTexture(work->texture[0]);
        }
        if (work->texture[1] != -1) {
            B3D_DelTexture(work->texture[1]);
        }
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
        }
        SYS_DelTask(D_00543F40);
        D_00543F40 = NULL;
    }
}

/* from ovl/title/work/t016/func_0051E168.c */
/* Task of the name input screen: loads its textures, handles the character table input and draws the screen. */
void func_0051E168(Task *task)
{
    char buf[16];
    WinDrawInitParam init;
    WinDrawParam param;
    InputNameWork *work;
    WinQuadPrim *quad;
    B3d2DDrawPrim *prim;
    s32 handle;
    s32 old;
    s32 i;
    s32 found;
    s32 x;
    s32 prevCamera;
    s32 alpha;
    s32 row;
    s32 y;
    s32 idx;

    work = (InputNameWork *)task->state;
    switch (work->state) {
    case 0:
        work->suspend = 0;
        work->cursorAnim = 0;
        work->tab = 0;
        work->cursor = 0;
        work->col = 0;
        work->row = 0;
        work->unk16 = 4;
        work->state = 1;
        FADEIN_Start(6);
        FADE_SetFlag(0);
    case 1:
        work->readId = _DISC_RegistReadFile(0x1C2, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(0x1C2));
            FIFO_LockMemory(handle);
            work->texture[0] = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, win_texHTop + 0x4F);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            work->state = 3;
        }
        break;
    case 3:
        work->readId = _DISC_RegistReadFile(work->titleMsg, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 4;
        }
        break;
    case 4:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(work->titleMsg));
            FIFO_LockMemory(handle);
            if (work->mode == 0) {
                work->texture[1] = B3D_SetImageTexture(WINCMN_GetMergeFileAdr(FIFO_GetAddress(handle), 0), 1, 0, -1, win_texHTop + 0x50);
            } else {
                work->texture[1] = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, win_texHTop + 0x50);
            }
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            init.unk0 = work->unk3C;
            init.unk4 = work->primBase;
            init.unk8 = 0x200;
            init.unkC = 0x1C0;
            init.unk10 = 0x5A;
            init.unk14 = D_0052F7F0;
            init.unk18 = (s32)D_0052EE60;
            init.unk1C = D_0052EE80;
            init.unk20 = (s32)D_0052F030;
            init.unk24 = (s32)D_0052F7B0[work->mode];
            init.unk28 = (s32)D_0052F7D0;
            WIN_DrawInit(&init);
            B3D_Get2DDrawPrim(work->primBase + 0x59)->unk28 = work->texture[1];
            ((WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase))->unk98 = work->texture[0];
            work->state = 5;
            FADE_SetFlag(1);
        }
        break;
    case 5:
        if (FADEIN_IsEnd() == 1) {
            FADE_Reset();
            work->state = 6;
        }
        break;
    case 6:
        if (sys_padRepeat[0] & 0x1000) {
            old = work->row;
            if (work->col == D_0052EE40[work->tab]) {
                work->row = (old + 4) % 5;
            } else {
                work->row = (old - 1 + D_0052EE48[work->tab]) % D_0052EE48[work->tab];
            }
            if (!(sys_padTrig[0] & 0x1000)) {
                if (old < work->row) {
                    work->row = old;
                }
            }
            if (old != work->row) {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            old = work->row;
            if (work->col == D_0052EE40[work->tab]) {
                work->row = (old + 1) % 5;
            } else {
                work->row = (old + 1) % D_0052EE48[work->tab];
            }
            if (!(sys_padTrig[0] & 0x4000)) {
                if (work->row < old) {
                    work->row = old;
                }
            }
            if (old != work->row) {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x8000) {
            old = work->col;
            work->col = (old + D_0052EE40[work->tab]) % (D_0052EE40[work->tab] + 1);
            if (!(sys_padTrig[0] & 0x8000)) {
                if (old < work->col) {
                    work->col = old;
                }
            }
            if (old != work->col) {
                SNDDRV_StartSound(0xFC);
            }
            if (work->col != D_0052EE40[work->tab]) {
                if (work->row >= D_0052EE48[work->tab]) {
                    work->row = D_0052EE48[work->tab] - 1;
                }
            } else if (work->row >= 5) {
                work->row = 4;
            }
        } else if (sys_padRepeat[0] & 0x2000) {
            old = work->col;
            work->col = (old + 1) % (D_0052EE40[work->tab] + 1);
            if (!(sys_padTrig[0] & 0x2000)) {
                if (work->col < old) {
                    work->col = old;
                }
            }
            if (old != work->col) {
                SNDDRV_StartSound(0xFC);
            }
            if (work->col != D_0052EE40[work->tab]) {
                if (work->row >= D_0052EE48[work->tab]) {
                    work->row = D_0052EE48[work->tab] - 1;
                }
            } else if (work->row >= 5) {
                work->row = 4;
            }
        } else if (sys_padTrig[0] & 4) {
            if (work->cursor > 0) {
                work->cursor--;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padTrig[0] & 8) {
            if (work->cursor < D_0052EE50[work->mode] - 1) {
                work->cursor++;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padTrig[0] & 2) {
            work->tab = (work->tab + 1) % 3;
            SNDDRV_StartSound(0xFC);
            if (work->col != D_0052EE40[work->tab]) {
                if (work->row >= D_0052EE48[work->tab]) {
                    work->row = D_0052EE48[work->tab] - 1;
                }
            }
        } else if (sys_padTrig[0] & 1) {
            work->tab = (work->tab + 2) % 3;
            SNDDRV_StartSound(0xFC);
            if (work->col != D_0052EE40[work->tab]) {
                if (work->row >= D_0052EE48[work->tab]) {
                    work->row = D_0052EE48[work->tab] - 1;
                }
            }
        } else if (sys_padTrig[0] & 0x800) {
            if (strncmp((char *)work->name, "                  ", D_0052EE50[work->mode]) != 0) {
                work->result = 10;
                work->state = 7;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (sys_padTrig[0] & 0x80) {
            found = 0;
            for (i = work->cursor; i < D_0052EE50[work->mode]; i++) {
                if (strncmp((char *)&work->name[i], " ", 1) != 0) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                for (i = work->cursor; i < D_0052EE50[work->mode] - 1; i++) {
                    strncpy((char *)&work->name[i], (char *)&work->name[i + 1], 1);
                }
                strncpy((char *)&work->name[D_0052EE50[work->mode] - 1], " ", 1);
            } else {
                if (work->cursor > 0) {
                    work->cursor--;
                }
                strncpy((char *)&work->name[work->cursor], " ", 1);
            }
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x20) {
            work->result = 2;
            work->state = 7;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            if (work->col == D_0052EE40[work->tab]) {
                if (work->row == 3) {
                    found = 0;
                    for (i = work->cursor; i < D_0052EE50[work->mode]; i++) {
                        if (strncmp((char *)&work->name[i * 2], " ", 1) != 0) {
                            found = 1;
                            break;
                        }
                    }
                    if (found) {
                        for (i = work->cursor; i < D_0052EE50[work->mode] - 1; i++) {
                            strncpy((char *)&work->name[i], (char *)&work->name[i + 1], 1);
                        }
                        strncpy((char *)&work->name[D_0052EE50[work->mode] - 1], " ", 1);
                    } else {
                        if (work->cursor > 0) {
                            work->cursor--;
                        }
                        strncpy((char *)&work->name[work->cursor], " ", 1);
                    }
                    SNDDRV_StartSound(0xFD);
                } else if (work->row == 4) {
                    if (strncmp((char *)work->name, "                  ", D_0052EE50[work->mode]) != 0) {
                        work->result = 10;
                        work->state = 7;
                        SNDDRV_StartSound(0xFD);
                    } else {
                        SNDDRV_StartSound(0xFF);
                    }
                } else {
                    work->tab = work->row;
                    SNDDRV_StartSound(0xFD);
                    if (work->col != D_0052EE40[work->tab]) {
                        if (work->row >= D_0052EE48[work->tab]) {
                            work->row = D_0052EE48[work->tab] - 1;
                        }
                    }
                }
            } else {
                SNDDRV_StartSound(0xFD);
                idx = work->row * D_0052EE40[work->tab] + work->col;
                if (work->tab == 0) {
                    strncpy((char *)&work->name[work->cursor], &D_0052F8D8[idx], 1);
                } else if (work->tab == 1) {
                    strncpy((char *)&work->name[work->cursor], &D_0052F990[idx], 1);
                } else {
                    strncpy((char *)&work->name[work->cursor], &D_0052FA48[idx], 1);
                }
                if (work->cursor < D_0052EE50[work->mode] - 1) {
                    work->cursor++;
                }
            }
        }
        break;
    case 7:
        break;
    case 8:
        work->state = 9;
        break;
    case 9:
        break;
    }
    if (work->state < 5) {
        return;
    }
    if (work->state == 9) {
        INPUTNAME_Reset();
        return;
    }
    alpha = work->unk16 * 127 / 4 + 0x80;
    if (work->suspend) {
        if (work->unk16 > 0) {
            work->unk16--;
        }
        work->cursorAnim = 0x20;
    } else {
        if (work->unk16 < 4) {
            work->unk16++;
        }
        work->cursorAnim = (work->cursorAnim + 1) % 64;
    }
    param.unk0 = work->primBase;
    param.unk4 = 0x5A;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = work->unk38;
    param.unk24 = D_0052EE80;
    param.unk28 = (s32)D_0052F030;
    param.unk2C = (s32)D_0052F7B0[work->mode];
    param.unk30 = (s32)D_0052F7D0;
    param.unk34 = (s32)D_0052EE60;
    param.unk38 = D_0052F7F0;
    WIN_Draw(&param);
    if (work->mode == 0) {
        prim = B3D_Get2DDrawPrim(work->primBase + 0x53);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(work->primBase + 0x54);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(work->primBase + 0x55);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(work->primBase + 0x56);
        prim->unk8 &= ~1;
    }
    quad = (WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase + 0x3E);
    if (work->col != D_0052EE40[work->tab]) {
        y = work->row * 0x1C + 0x1C;
        x = work->col * 0x18 + work->col / 5 * 8;
        quad->x[0] += x;
        quad->y[0] += y;
        quad->y[1] = quad->y[0];
        quad->y[2] = quad->y[0] + 22.0f;
        quad->y[3] = quad->y[2];
        quad->x[1] = quad->x[0] + 22.0f;
        quad->x[2] = quad->x[1];
        quad->x[3] = quad->x[0];
    } else {
        y = work->row * 0x20 + 0x20;
        quad->x[0] += 391.0f;
        quad->y[0] += y;
        quad->x[1] = quad->x[0] + 72.0f;
        quad->x[2] = quad->x[1];
        quad->x[3] = quad->x[0];
        quad->y[1] = quad->y[0];
        quad->y[2] = quad->y[0] + 24.0f;
        quad->y[3] = quad->y[2];
    }
    WIN_CursorAnim(work->primBase + 0x57, D_0052F792, work->cursorAnim, alpha);
    quad = (WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase + 0x57);
    x = work->cursor * 12;
    quad->x[0] += x;
    quad->x[1] += x;
    quad->x[2] = quad->x[1];
    quad->x[3] = quad->x[0];
    B3D_Get2DDrawPrim(work->primBase + 0x58)->unk32 = -(x + -0x47);
    quad = (WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase + 0x3D);
    y = work->tab * 0x20 + 0x20;
    quad->y[0] += y;
    quad->y[2] += y;
    quad->y[1] = quad->y[0];
    quad->y[3] = quad->y[2];
    FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0);
    FSF_SetFont(0);
    FSF_SetCanning(-1);
    FSF_SetPriority((u16)work->unk38 + 6);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    prevCamera = FSF_ChangeCamera(work->unk3C);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_MOVE_FOCUS(418.0f, 175.0f, 1);
    FSF_Print("Upr Case");
    FSF_MOVE_FOCUS(418.0f, 207.0f, 1);
    FSF_Print("Lwr Case");
    FSF_MOVE_FOCUS(418.0f, 239.0f, 1);
    FSF_Print("#/Symbol");
    FSF_MOVE_FOCUS(418.0f, 271.0f, 1);
    FSF_Print("Delete");
    if (strncmp((char *)work->name, "            ", D_0052EE50[work->mode]) == 0) {
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase + 0x3C);
        quad->color[0].r >>= 1;
        quad->color[1].r >>= 1;
        quad->color[2].r >>= 1;
        quad->color[3].r >>= 1;
        quad->color[0].g >>= 1;
        quad->color[1].g >>= 1;
        quad->color[2].g >>= 1;
        quad->color[3].g >>= 1;
        quad->color[0].b >>= 1;
        quad->color[1].b >>= 1;
        quad->color[2].b >>= 1;
        quad->color[3].b >>= 1;
        FSF_SetFontColor(alpha / 2, alpha / 2, alpha / 2, 0xFF);
    }
    FSF_MOVE_FOCUS(418.0f, 303.0f, 1);
    FSF_Print("Enter");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    buf[1] = 0;
    for (i = 0; i < D_0052EE50[work->mode]; i++) {
        strncpy(buf, (char *)&work->name[i], 1);
        FSF_MOVE_FOCUS(i * 12 + 0xB9, 87.0f, 1);
        FSF_Print("%s", buf);
    }
    if (work->tab == 0) {
        for (row = 0; row < 3; row++) {
            for (i = 0; i < 5; i++) {
                FSF_MOVE_FOCUS(i * 0x18 + 0x1B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_0052F850[i + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x9B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_0052F850[i + 5 + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x11B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_0052F850[i + 10 + row * 15]);
            }
        }
    } else if (work->tab == 1) {
        for (row = 0; row < 3; row++) {
            for (i = 0; i < 5; i++) {
                FSF_MOVE_FOCUS(i * 0x18 + 0x1B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_0052F908[i + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x9B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_0052F908[i + 5 + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x11B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_0052F908[i + 10 + row * 15]);
            }
        }
    } else {
        for (row = 0; row < 3; row++) {
            for (i = 0; i < 5; i++) {
                FSF_MOVE_FOCUS(i * 0x18 + 0x1B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_0052F9C0[i + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x9B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_0052F9C0[i + 5 + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x11B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_0052F9C0[i + 10 + row * 15]);
            }
        }
    }
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_MOVE_FOCUS(32.0f, 386.0f, 1);
    FSF_SetFontColor(alpha * 0x40 / 0xFF, alpha * 0x40 / 0xFF, alpha * 0xE0 / 0xFF, 0xFF);
    FSF_Print("\x81\x7E");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print(" button:Input");
    FSF_MOVE_FOCUS(32.0f, 410.0f, 1);
    FSF_SetFontColor(alpha * 0xC2 / 0xFF, alpha * 0x83 / 0xFF, alpha * 0xCB / 0xFF, 0xFF);
    FSF_Print("\x81\xA0");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print(" button:Delete");
    FSF_MOVE_FOCUS(159.0f, 386.0f, 1);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print("L1/R1 button:Move Cursor");
    FSF_MOVE_FOCUS(159.0f, 410.0f, 1);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print("L2/R2 button:Change types");
    FSF_MOVE_FOCUS(370.0f, 410.0f, 1);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print("START button:Done");
    FSF_ChangeCamera(prevCamera);
}

/* from ovl/title/work/t017/BIT_ADDSUM.c */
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

/* from ovl/title/work/t017/BIT_CHKSUM.c */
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

/* from ovl/title/work/t017/SL_StartGameDataLoad.c */
/* Registers the game-data load task and clears its work and the load globals. */
void SL_StartGameDataLoad(void)
{
    SlLoadWork *work;

    D_005450C8 = SYS_RgstTask(func_00523300, sizeof(SlLoadWork), 0xFF);
    work = (SlLoadWork *)D_005450C8->state;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_005450D8 = 0;
    D_005450DC = 0;
    D_00545D88 = 0;
    SYS_SetValResetKyokaFlag(0);
}

/* from ovl/title/work/t017/SL_GetGameDataLoadStat.c */
/* Returns the status of the game-data load task. */
s32 SL_GetGameDataLoadStat(void)
{
    return ((SlLoadWork *)D_005450C8->state)->stat;
}

/* from ovl/title/work/t017/SL_GameDataLoadPadOn.c */
/* Lets the game-data load task accept pad input. */
void SL_GameDataLoadPadOn(void)
{
    ((SlLoadWork *)D_005450C8->state)->padOn = 1;
}

/* from ovl/title/work/t017/SL_EndGameDataLoad.c */
/* Deletes the game-data load task and allows soft reset again. */
void SL_EndGameDataLoad(void)
{
    SYS_DelTask(D_005450C8);
    D_005450C8 = NULL;
    SYS_SetValResetKyokaFlag(1);
}

/* from ovl/title/work/t017/SL_StartSaveKakunin.c */
/* Registers the save confirmation task, forbids soft reset and stops the play-time counter. */
void SL_StartSaveKakunin(void)
{
    SlKakuninWork *work;

    D_005450C4 = SYS_RgstTask(func_00523C60, sizeof(SlKakuninWork), 0xFF);
    work = (SlKakuninWork *)D_005450C4->state;
    work->unkC = 1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_00545D88 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}

/* from ovl/title/work/t017/SL_SaveKakuninPadOn.c */
/* Lets the save confirmation task accept pad input. */
void SL_SaveKakuninPadOn(void)
{
    ((SlKakuninWork *)D_005450C4->state)->padOn = 1;
}

/* from ovl/title/work/t017/SL_GetSaveKakuninStat.c */
/* Returns the status of the save confirmation task. */
s32 SL_GetSaveKakuninStat(void)
{
    return ((SlKakuninWork *)D_005450C4->state)->stat;
}

/* from ovl/title/work/t017/SL_EndSaveKakunin.c */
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
    SYS_DelTask(D_005450C4);
    D_005450C4 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}

/* from ovl/title/work/t018/SL_StartGameDataSave.c */
/* Starts the save-game screen task and stops the play-time counter while it runs. */
void SL_StartGameDataSave(s16 arg0, s16 arg1)
{
    SlSaveWork *work;
    Task *task;

    task = SYS_RgstTask(func_005242B8, sizeof(SlSaveWork), 0xFF);
    work = (SlSaveWork *)task->state;
    D_005450C8 = task;
    work->unk22 = arg1;
    work->unk20 = arg0;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->unk0 = 0;
    D_005450D8 = 0;
    D_005450DC = 0;
    D_00545D88 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}

/* from ovl/title/work/t018/SL_GetGameDataSaveStat.c */
/* Returns the save screen's current status. */
s32 SL_GetGameDataSaveStat(void)
{
    return ((SlSaveWork *)D_005450C8->state)->stat;
}

/* from ovl/title/work/t018/SL_GameDataSavePadOn.c */
/* Enables pad input for the save screen. */
void SL_GameDataSavePadOn(void)
{
    ((SlSaveWork *)D_005450C8->state)->padOn = 1;
}

/* from ovl/title/work/t018/SL_EndGameDataSave.c */
/* Deletes the save screen task and restarts the play-time counter. */
void SL_EndGameDataSave(void)
{
    SYS_DelTask(D_005450C8);
    D_005450C8 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}

/* from ovl/title/work/t018/SL_SlotSosaDispOn.c */
/* Turns on the slot operation guide display. */
void SL_SlotSosaDispOn(void)
{
    D_00545D88 = 1;
}

/* from ovl/title/work/t018/func_0051FF20.c */
/* Starts the black full-screen fade panel (prim 0x71C): fadeOut != 0 starts opaque and fades out, 0 fades in. */
void func_0051FF20(s8 fadeOut)
{
    Task *task;
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    task = SYS_RgstTask(func_00520030, sizeof(SlFadeWork), 0xFF);
    work = (SlFadeWork *)task->state;
    D_005450D4 = task;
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

/* from ovl/title/work/t018/func_00520030.c */
/* Fade panel task: ramps the panel alpha by 50 per frame until fully transparent or opaque, then flags done. */
void func_00520030(Task *task)
{
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    work = (SlFadeWork *)task->state;
    prim = B3D_Get2DDrawPrim(0x71C);
    if (work->mode != 0) {
        if (work->mode != 1) {
            return;
        }
        work->alpha += 50;
        if (work->alpha >= 0xFF) {
            work->alpha = 0xFF;
            work->mode = 2;
            work->done = 1;
        }
    } else {
        work->alpha -= 50;
        if (work->alpha <= 0) {
            work->mode = 2;
            work->done = 1;
            work->alpha = 0;
        }
    }
    prim->color.a = work->alpha;
}

/* from ovl/title/work/t018/func_005200C8.c */
/* If the fade has finished, removes the fade panel and its task and returns 1; otherwise returns 0. */
s32 func_005200C8(void)
{
    if (((SlFadeWork *)D_005450D4->state)->done != 1) {
        return 0;
    }
    B3D_UnLink2DDrawPrim(0x71C);
    SYS_DelTask(D_005450D4);
    D_005450D4 = NULL;
    return 1;
}

/* from ovl/title/work/t018/func_00520118.c */
/* Loads the save screen's three textures from file fileNo and sets up the background quad and the bar/line prims. */
void func_00520118(u16 fileNo)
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
    B3D_SetImageTexture(func_005232E0(data, 0), 1, 0, -1, 0x40);
    B3D_SetImageTexture(func_005232E0(data, 1), 1, 0, -1, 0x41);
    B3D_SetImageTexture(func_005232E0(data, 2), 1, 0, -1, 0x42);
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

/* from ovl/title/work/t018/func_005204C8.c */
/* Removes the save screen background prims (0x6CA-0x6CE) and deletes its three textures. */
void func_005204C8(void)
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

/* from ovl/title/work/t019/func_00520540.c */
/* Marks all 16 save file entries as unused (slot 0xFF). */
void func_00520540(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        D_005453E0[i].slot = 0xFF;
    }
}

/* from ovl/title/work/t019/func_00520578.c */
/* Marks all 16 save headers as not loaded (0xFE). */
void func_00520578(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        D_00545100[i].unk0 = 0xFE;
    }
}

/* from ovl/title/work/t019/func_005205B0.c */
/* Save file list state machine: finds the save directories on the memory card, checks the files of each
   one and reads its header. Returns 0 while busy, 1 when done and -1 when there is no card. */
s32 func_005205B0(void)
{
    s32 ret;
    s32 i;
    s32 blocks;
    s32 count;
    s32 slot;
    char *name;

    switch (D_0052FEF8) {
    case 0:
        func_00520540();
        func_00520578();
        D_005458F0 = 0;
        strcpy(D_005458B0, "/BASLUS-21270G*");
        D_0052FEF8 = 1;
        break;
    case 1:
        ret = MC_GetDir(D_005458B0, 0x10, D_00543F80);
        if (ret > 0) {
            D_005458F0 = ret;
            for (i = 0; i < D_005458F0; i++) {
                strcpy(D_005453E0[i].path, "/");
                strcat(D_005453E0[i].path, D_00543F80[i].name);
                D_005453E0[i].year = D_00543F80[i].modified.year;
                D_005453E0[i].month = D_00543F80[i].modified.month;
                D_005453E0[i].day = D_00543F80[i].modified.day;
                D_005453E0[i].hour = D_00543F80[i].modified.hour;
                D_005453E0[i].min = D_00543F80[i].modified.min;
                D_005453E0[i].sec = D_00543F80[i].modified.sec;
                D_005453E0[i].slot = slot; /* not set yet here in the original either; case 2 fills it in */
            }
            D_005447C0 = 0;
            D_0052FEF8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_0052FEF8 = 0;
            return 1;
        } else if (ret == -2 || ret == -1) {
            D_0052FEF8 = 0;
            return -1;
        }
        break;
    case 2:
        strcpy((char *)D_00544780, D_005453E0[D_005447C0].path);
        strcat((char *)D_00544780, "/*");
        slot = (D_00544780[0x10] - '0') * 10 + (D_00544780[0x11] - '0');
        D_0052FEF8 = 3;
        D_005453E0[D_005447C0].slot = slot;
        break;
    case 3:
        ret = MC_GetDir((char *)D_00544780, 6, D_00544380);
        if (ret > 0) {
            blocks = 0;
            for (i = 0; i < ret; i++) {
                blocks += (D_00544380[i].size + 0x3FF) >> 10;
            }
            blocks += (ret - 1) / 2;
            blocks += 2;
            if (blocks != 0x5E) {
                D_00545100[D_005447C0].unk0 = 0xFF;
                D_005447C0++;
                if (D_005447C0 >= D_005458F0) {
                    D_0052FEF8 = 0;
                    return 1;
                }
                D_0052FEF8 = 2;
            } else {
                count = 0;
                for (i = 0; i < ret; i++) {
                    name = D_00544380[i].name;
                    if (strncmp(name, "BASLUS-21270G", 13) == 0 && D_00544380[i].size == 0xF200) {
                        count++;
                    }
                    if (strncmp(name, "icon.sys", 8) == 0 && D_00544380[i].size == 0x3C4) {
                        count++;
                    }
                    if (strncmp(name, "pad.bin", 7) == 0 && D_00544380[i].size == 0x400) {
                        count++;
                    }
                    if (strncmp(name, "user.ico", 8) == 0 && D_00544380[i].size == 0x6A96) {
                        count++;
                    }
                }
                if (count == 4 && ret == 6) {
                    strcpy((char *)D_00544780, D_005453E0[D_005447C0].path);
                    strcat((char *)D_00544780, "/");
                    strcat((char *)D_00544780, "pad.bin");
                    D_0052FEF8 = 4;
                } else {
                    D_00545100[D_005447C0].unk0 = 0xFF;
                    D_005447C0++;
                    if (D_005447C0 >= D_005458F0) {
                        D_0052FEF8 = 0;
                        return 1;
                    }
                    D_0052FEF8 = 2;
                }
            }
        } else if (ret == -4 || ret == -3) {
            D_00545100[D_005447C0].unk0 = 0xFF;
            D_005447C0++;
            if (D_005447C0 >= D_005458F0) {
                D_0052FEF8 = 0;
                return 1;
            }
            D_0052FEF8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_0052FEF8 = 0;
            D_005458F0 = 0;
            return -1;
        }
        break;
    case 4:
        ret = MC_Read((char *)D_00544780, (u8 *)&D_00545100[D_005447C0], sizeof(SlFileHead));
        if (ret == 1) {
            D_005447C0++;
            if (D_005447C0 >= D_005458F0) {
                D_0052FEF8 = 0;
                return 1;
            }
            D_0052FEF8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_00545100[D_005447C0].unk0 = 0xFF;
            D_005447C0++;
            if (D_005447C0 >= D_005458F0) {
                D_0052FEF8 = 0;
                return 1;
            }
            D_0052FEF8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_0052FEF8 = 0;
            D_005458F0 = 0;
            return -1;
        }
        break;
    }
    return 0;
}

/* from ovl/title/work/t019/func_00520AF8.c */
/* Sorts the save file entries and their headers by save slot number; unused slots become empty. */
void func_00520AF8(void)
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
            if (D_005453E0[j].slot == i) {
                entries[i] = D_005453E0[j];
                headers[i] = D_00545100[j];
            }
        }
    }
    for (i = 0; i < 16; i++) {
        D_005453E0[i] = entries[i];
        D_00545100[i] = headers[i];
    }
}

/* from ovl/title/work/t019/func_00520E30.c */
/* Registers the memory card slot selection task and sets up its work. */
void func_00520E30(void)
{
    SlPortSelWork *work;

    D_005450CC = SYS_RgstTask(func_00520EE0, sizeof(SlPortSelWork), 0xFF);
    work = (SlPortSelWork *)D_005450CC->state;
    work->cursor = D_005450D8;
    work->state = 0;
    work->result = 0;
    work->done = 0;
    work->slot = D_005450DC;
}

/* from ovl/title/work/t019/func_00520E88.c */
/* When the memory card slot selection task is done, returns its result in *result, deletes the task and returns 1. */
s32 func_00520E88(s32 *result)
{
    SlPortSelWork *work;

    work = (SlPortSelWork *)D_005450CC->state;
    if (work->done == 1) {
        *result = work->result;
        SYS_DelTask(D_005450CC);
        D_005450CC = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/title/work/t020/func_00520EE0.c */
/* Task of the memory card slot selection: two windows and a cursor quad, up/down moves, circle picks the port, cross cancels. */
void func_00520EE0(Task *task)
{
    SlPortSelWork *work = (SlPortSelWork *)task->state;
    B3d2DQuadPrim *prim;
    s32 i;

    switch (work->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            D_005458F8[i].unk0 = 3;
            D_005458F8[i].unk4 = i * 5 + 0x6CF;
            D_005458F8[i].unkC = i * 0x40 + 0x50;
            D_005458F8[i].unk8 = 0x28;
            D_005458F8[i].unk10 = 0xCE;
            D_005458F8[i].unk14 = 0x28;
            D_005458F8[i].unk18 = 0xFF;
            D_005458F8[i].unk1C = 0xFF;
            D_005458F8[i].unk20 = 1;
            D_005458F8[i].unk38 = D_00545978[i];
            D_005458F8[i].unk3C = D_00545A08[i];
            WIN_NormalDrawInit(&D_005458F8[i]);
            WIN_NormalDraw(&D_005458F8[i]);
        }
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6D9);
        prim->unk8 = 0x4F85;
        prim->unkD = 2;
        prim->unkE = 0xA;
        prim->unkC = 3;
        prim->unkF = 3;
        for (i = 0; i < 4; i++) {
            prim->colors[i].r = D_0052FEA8[i].r;
            prim->colors[i].g = D_0052FEA8[i].g;
            prim->colors[i].b = D_0052FEA8[i].b;
            prim->colors[i].a = D_0052FEA8[i].a;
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
            D_005450D8 = work->cursor;
            D_005450DC = work->slot;
            MC_SetPort(D_005450D8);
            MC_SetSlot(D_005450DC);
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
        if ((s8)D_00545D88 == 1) {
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

/* from ovl/title/work/t020/func_005213C8.c */
/* Starts the save-file list task and puts the cursor on the newest file (or, when saving, on the file last used). */
void func_005213C8(s32 mode)
{
    SlFileListWork *work;
    s32 file;
    s32 i;

    D_005450D0 = SYS_RgstTask(func_00521CC8, sizeof(SlFileListWork), 0xFF);
    work = (SlFileListWork *)D_005450D0->state;
    work->unk18 = 0xFF;
    work->state = 0;
    work->unk4 = 0;
    work->unk8 = 0;
    work->result = -1;
    work->mode = mode;
    if (mode == 0) {
        file = func_00525C50();
    } else {
        file = func_00525C50();
        if ((s8)SL_LAST_SAVE->slot != -1) {
            for (i = 0; i < 16; i++) {
                if (D_005453E0[i].slot == (s8)SL_LAST_SAVE->slot) {
                    SlFileHead *head = &D_00545100[i];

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
        if (file + 1 < D_005458F1) {
            work->top++;
            work->cursor--;
        }
    } else {
        work->top = 0;
        work->cursor = file;
        if (file == 4 && file + 1 < D_005458F1) {
            work->top++;
            work->cursor--;
        }
    }
}

/* from ovl/title/work/t020/func_00521588.c */
/* Closes the save-file list: ends its five windows, unlinks its draw prims and deletes the task. */
void func_00521588(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        WIN_NormalDrawEnd(&D_00545A48[i]);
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
    SYS_DelTask(D_005450D0);
    D_005450D0 = NULL;
}

/* from ovl/title/work/t020/func_00521670.c */
/* Deletes the save-file list task once it has finished; returns 1 when it did. */
s32 func_00521670(void)
{
    if (((SlFileListWork *)D_005450D0->state)->state == 4) {
        SYS_DelTask(D_005450D0);
        D_005450D0 = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/title/work/t020/func_005216B8.c */
/* Returns the result of the save-file list (-1 while nothing was chosen). */
s32 func_005216B8(void)
{
    return ((SlFileListWork *)D_005450D0->state)->result;
}

/* from ovl/title/work/t020/func_005216D0.c */
/* Returns the index of the file under the cursor of the save-file list. */
s32 func_005216D0(void)
{
    SlFileListWork *work = (SlFileListWork *)D_005450D0->state;

    return work->top + work->cursor;
}

/* from ovl/title/work/t021/func_005216F0.c */
/* Makes the save-file list active again: clears its result and redraws its windows and prims at full brightness. */
void func_005216F0(void)
{
    SlFileListWork *work = (SlFileListWork *)D_005450D0->state;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    s32 j;
    s32 k;

    work->state = 1;
    work->result = -1;
    work->unk18 = 0xFF;
    for (i = 0; i < 5 && i < D_005458F1; i++) {
        D_00545A48[i].unk18 = work->unk18;
        WIN_NormalDraw(&D_00545A48[i]);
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
                quad->colors[k].r = D_0052FEB8[j][k].r * work->unk18 / 255;
                quad->colors[k].g = D_0052FEB8[j][k].g * work->unk18 / 255;
                quad->colors[k].b = D_0052FEB8[j][k].b * work->unk18 / 255;
            }
        }
    }
    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x70C);
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = D_0052FEA8[i].r * work->unk18 / 255;
        quad->colors[i].g = D_0052FEA8[i].g * work->unk18 / 255;
        quad->colors[i].b = D_0052FEA8[i].b * work->unk18 / 255;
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

/* from ovl/title/work/t021/func_005219E0.c */
/* Makes the save-file list inactive: redraws its windows and prims at half brightness. */
void func_005219E0(void)
{
    SlFileListWork *work = (SlFileListWork *)D_005450D0->state;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    s32 j;
    s32 k;

    work->state = 2;
    work->unk18 = 0x80;
    for (i = 0; i < 5 && i < D_005458F1; i++) {
        D_00545A48[i].unk18 = work->unk18;
        WIN_NormalDraw(&D_00545A48[i]);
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
                quad->colors[k].r = D_0052FEB8[j][k].r * work->unk18 / 255;
                quad->colors[k].g = D_0052FEB8[j][k].g * work->unk18 / 255;
                quad->colors[k].b = D_0052FEB8[j][k].b * work->unk18 / 255;
            }
        }
    }
    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x70C);
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = D_0052FEA8[i].r * work->unk18 / 255;
        quad->colors[i].g = D_0052FEA8[i].g * work->unk18 / 255;
        quad->colors[i].b = D_0052FEA8[i].b * work->unk18 / 255;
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

/* from ovl/title/work/t022/func_00521CC8.c */
/* Prints the visible rows of the save-file list: number, state or name, unit, play time and place. */
#define SL_FILE_LIST_DRAW_ROWS() \
    for (i = 0; i < 5; i++) { \
        prim = B3D_Get2DDrawPrim(i + 0x70D); \
        prim->unk8 &= ~1; \
        prim = B3D_Get2DDrawPrim(i * 2 + 0x712); \
        prim->unk8 &= ~1; \
        prim = B3D_Get2DDrawPrim(i * 2 + 0x713); \
        prim->unk8 &= ~1; \
        if (i >= D_005458F1) { \
            break; \
        } \
        if ((work->top + i + 1) / 10 != 0) { \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 27.0f, i * 0x40 + 0x54); \
            FSF_Print("\x82\x50"); \
        } \
        FSF_SetFont(0); \
        FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
        FSF_FlagOn(0x8000); \
        FSF_SetPriority(5); \
        FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
        FSF_MoveFocus(1, 47.0f, i * 0x40 + 0x54); \
        FSF_Print("%d", (work->top + i + 1) % 10); \
        FSF_FlagOff(0x8000); \
        head = &D_00545100[work->top + i]; \
        if (head->unk0 == 0xFF) { \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 196.0f, i * 0x40 + 0x60); \
            FSF_Print("Corrupt data"); \
        } else if (head->unk0 == 0xFE) { \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_MoveFocus(1, 196.0f, i * 0x40 + 0x60); \
            if (work->mode == 0) { \
                FSF_SetFontColor(work->unk18 / 2, work->unk18 / 2, work->unk18 / 2, 0xFF); \
                FSF_Print("Unused file"); \
            } else { \
                FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
                FSF_Print("New data"); \
            } \
        } else { \
            prim = B3D_Get2DDrawPrim(i + 0x70D); \
            prim->unk8 |= 1; \
            if (head->unk0 / 10 != 0) { \
                prim = B3D_Get2DDrawPrim(i * 2 + 0x712); \
                prim->unk8 |= 1; \
                prim->unk2A = head->unk0 / 10 % 6 * 10; \
                if (head->unk0 / 10 < 6) { \
                    prim->unk2C = 0; \
                } else { \
                    prim->unk2C = 0x11; \
                } \
            } \
            prim = B3D_Get2DDrawPrim(i * 2 + 0x713); \
            prim->unk8 |= 1; \
            prim->unk2A = head->unk0 % 10 % 6 * 10; \
            if (head->unk0 % 10 < 6) { \
                prim->unk2C = 0; \
            } else { \
                prim->unk2C = 0x11; \
            } \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 120.0f, i * 0x40 + 0x54); \
            FSF_Print("%s", head->unk1); \
            FSF_SetFont(1); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 121.0f, i * 0x40 + 0x6D); \
            FSF_Print("\x82\x6C\x82\x72\x81\x46%s", head->unkF); \
            FSF_SetFont(1); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18 * 9 / 255, work->unk18 * 200 / 255, work->unk18 * 102 / 255, 0xFF); \
            FSF_MoveFocus(1, 378.0f, i * 0x40 + 0x6D); \
            FSF_Print("TIME %2d:%02d", head->unk21, head->unk22); \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 264.0f, i * 0x40 + 0x54); \
            if (head->unk24 == 1) { \
                FSF_Print("%s", D_003B77E8[head->unk26]); \
            } else if (head->unk24 == 2) { \
                FSF_Print("%s", D_003B7B90[head->unk26]); \
            } \
        } \
    }

/* Task of the save-file list: builds its windows and prims, moves the cursor and scrolls, and prints the rows. */
void func_00521CC8(Task *task)
{
    SlFileListWork *work = (SlFileListWork *)task->state;
    B3d2DDrawPrim *prim;
    B3d2DQuadPrim *quad;
    SlFileHead *head;
    s32 i;
    s32 j;
    s32 k;
    f32 right;

    switch (work->state) {
    case 0:
        /* one window per row */
        for (i = 0; i < 5; i++) {
            D_00545A48[i].unk0 = 3;
            D_00545A48[i].unk4 = i * 5 + 0x6DA;
            D_00545A48[i].unk8 = 0x18;
            D_00545A48[i].unkC = i * 0x40 + 0x50;
            D_00545A48[i].unk10 = 0x1C0;
            D_00545A48[i].unk14 = 0x30;
            D_00545A48[i].unk18 = 0xFF;
            D_00545A48[i].unk1C = 0xFF;
            D_00545A48[i].unk20 = 3;
            D_00545A48[i].unk38 = D_00545B88[i];
            D_00545A48[i].unk3C = D_00545CF0[i];
            WIN_NormalDrawInit(&D_00545A48[i]);
            WIN_NormalDraw(&D_00545A48[i]);
        }
        for (i = 0; i < 5; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x6F3);
            prim->unk8 = 0xF80;
            prim->unkC = 3;
            prim->unkD = 1;
            prim->unkE = 1;
            prim->unkF = 3;
            prim->color.r = 5;
            prim->color.g = 5;
            prim->color.b = 5;
            prim->color.a = 0x80;
            prim->unk28 = -1;
            prim->unk2A = 0;
            prim->unk2C = 0;
            prim->unk2E = 0x200;
            prim->unk30 = 0x2E;
            prim->unk32 = 0;
            prim->unk34 = 0;
            prim->unk38 = 1.0f;
            prim->unk3C = 0;
            prim->x = 0.0f;
            prim->y = i * 0x40 + 0x58;
            prim->unk48 = 0.0f;
            B3D_Link2DDrawPrim(i + 0x6F3);
        }
        /* four gradient panels per row */
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 4; j++) {
                quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 4 + 0x6F8 + j);
                quad->unk8 = 0x4F84;
                quad->unkC = 3;
                quad->unkD = 1;
                quad->unkE = 2;
                quad->unkF = 3;
                for (k = 0; k < 4; k++) {
                    quad->colors[k].r = D_0052FEB8[j][k].r;
                    quad->colors[k].g = D_0052FEB8[j][k].g;
                    quad->colors[k].b = D_0052FEB8[j][k].b;
                    quad->colors[k].a = D_0052FEB8[j][k].a;
                }
                quad->x[0] = D_0052FE68[j].x;
                right = quad->x[0] + D_0052FE68[j].w;
                quad->x[3] = quad->x[0];
                quad->x[1] = right;
                quad->x[2] = right;
                quad->y[1] = quad->y[0] = i * 0x40 + 0x4A + D_0052FE68[j].y;
                quad->y[3] = quad->y[2] = quad->y[0] + D_0052FE68[j].h;
                quad->q[0] = 0.0f;
                quad->q[1] = 0.0f;
                quad->q[2] = 0.0f;
                quad->q[3] = 0.0f;
                quad->unk98 = -1;
                B3D_Link2DDrawPrim(i * 4 + 0x6F8 + j);
            }
        }
        /* cursor bar */
        quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x70C);
        quad->unk8 = 0x4F85;
        quad->unkC = 3;
        quad->unkD = 2;
        quad->unkE = 0xA;
        quad->unkF = 3;
        for (i = 0; i < 4; i++) {
            quad->colors[i].r = D_0052FEA8[i].r;
            quad->colors[i].g = D_0052FEA8[i].g;
            quad->colors[i].b = D_0052FEA8[i].b;
            quad->colors[i].a = D_0052FEA8[i].a;
        }
        quad->x[3] = quad->x[0] = 26.0f;
        quad->x[2] = quad->x[1] = 470.0f;
        quad->y[1] = quad->y[0] = work->cursor * 0x40 + 0x52;
        quad->y[3] = quad->y[2] = quad->y[0] + 44.0f;
        quad->q[0] = 0.0f;
        quad->q[1] = 0.0f;
        quad->q[2] = 0.0f;
        quad->q[3] = 0.0f;
        quad->unk98 = -1;
        B3D_Link2DDrawPrim(0x70C);
        for (i = 0; i < 5; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x70D);
            prim->unk8 = 0xF80;
            prim->unkC = 3;
            prim->unkD = 1;
            prim->unkE = 5;
            prim->unkF = 3;
            prim->color.r = 0xFF;
            prim->color.g = 0xFF;
            prim->color.b = 0xFF;
            prim->color.a = 0xFF;
            prim->unk28 = 0x42;
            prim->unk2A = 0;
            prim->unk2C = 0;
            prim->unk2E = 0x14;
            prim->unk30 = 0x11;
            prim->unk32 = 0;
            prim->unk34 = 0;
            prim->unk38 = 1.0f;
            prim->unk3C = 0;
            prim->x = 69.0f;
            prim->y = i * 0x40 + 0x54;
            prim->unk48 = 0.0f;
            B3D_Link2DDrawPrim(i + 0x70D);
        }
        for (i = 0; i < 10; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x712);
            prim->unk8 = 0xF80;
            prim->unkC = 3;
            prim->unkD = 1;
            prim->unkE = 5;
            prim->unkF = 3;
            prim->color.r = 0xFF;
            prim->color.g = 0xFF;
            prim->color.b = 0xFF;
            prim->color.a = 0xFF;
            prim->unk28 = 0x41;
            prim->unk2A = 0;
            prim->unk2C = 0;
            prim->unk2E = 0xA;
            prim->unk30 = 0x11;
            prim->unk32 = 0;
            prim->unk34 = 0;
            prim->unk38 = 1.0f;
            prim->unk3C = 0;
            prim->x = i % 2 * 10 + 0x59;
            prim->y = i / 2 * 0x40 + 0x54;
            prim->unk48 = 0.0f;
            B3D_Link2DDrawPrim(i + 0x712);
        }
        /* hide the rows that have no file */
        if (D_005458F1 < 5) {
            for (i = D_005458F1; i < 5; i++) {
                WIN_NormalDispON_OFF(&D_00545A48[i], 0);
            }
        }
        for (i = 0; i < 5 && i < D_005458F1; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x6F3);
            prim->unk8 |= 1;
            for (j = 0; j < 4; j++) {
                quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 4 + 0x6F8 + j);
                quad->unk8 |= 1;
            }
        }
        work->state = 1;
        break;
    case 1:
        if (sys_padRepeat[0] & 0x1000) {
            /* up */
            work->cursor--;
            if (work->top > 0) {
                if (work->cursor <= 0) {
                    work->cursor = 1;
                    work->top--;
                }
                SNDDRV_StartSound(0xFC);
            } else if (work->cursor < 0) {
                if (sys_padTrig[0] & 0x1000) {
                    if (D_005458F1 >= 5) {
                        work->cursor = 4;
                        work->top = D_005458F1 - 5;
                    } else {
                        work->cursor = D_005458F1 - 1;
                    }
                    if (work->cursor != 0) {
                        SNDDRV_StartSound(0xFC);
                    }
                } else {
                    work->cursor = 0;
                    work->top = 0;
                }
            } else {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            /* down */
            work->cursor++;
            if (work->top < D_005458F1 - 5) {
                if (work->cursor >= 4) {
                    work->cursor = 3;
                    work->top++;
                }
                SNDDRV_StartSound(0xFC);
            } else if (work->cursor >= 5) {
                if (sys_padTrig[0] & 0x4000) {
                    work->cursor = 0;
                    work->top = 0;
                } else {
                    work->cursor = 4;
                    work->top = D_005458F1 - 5;
                }
                if (work->cursor != 4) {
                    SNDDRV_StartSound(0xFC);
                }
            } else if (work->cursor >= D_005458F1) {
                if (sys_padTrig[0] & 0x4000) {
                    work->cursor = 0;
                    work->top = 0;
                } else {
                    work->cursor = D_005458F1 - 1;
                }
                if (work->cursor != D_005458F1 - 1) {
                    SNDDRV_StartSound(0xFC);
                }
            } else {
                SNDDRV_StartSound(0xFC);
            }
        }
        if (sys_padTrig[0] & 0x20) {
            work->result = 1;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            work->result = 0;
        } else {
            work->result = -1;
        }
        SL_FILE_LIST_DRAW_ROWS();
        quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x70C);
        quad->y[1] = quad->y[0] = work->cursor * 0x40 + 0x52;
        quad->y[3] = quad->y[2] = quad->y[0] + 44.0f;
        break;
    case 2:
        SL_FILE_LIST_DRAW_ROWS();
        break;
    case 3:
        work->state = 4;
        break;
    }
}

/* from ovl/title/work/t023/func_005232E0.c */
/* Returns the address of entry index of a packed file: the offset table starts at +0xC, offsets are rounded down to 4. */
void *func_005232E0(void *data, u8 index)
{
    return (u8 *)data + ((u32 *)data)[index + 3] / 4 * 4;
}

/* from ovl/title/work/t023/func_00523300.c */
/* Game-data load screen task: loads the screen, asks for confirmation, checks the memory card, lists the files, reads the chosen one and closes. */
void func_00523300(Task *task)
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
            func_00520118(0x6489);
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_0051FF20(1);
            INFOW_Open(-1, NULL);
            work->state = 2;
        }
        break;
    case 2:
        if (func_005200C8() == 1) {
            work->state = 3;
        }
        break;
    case 3:
        if (work->padOn == 1) {
            work->state = 4;
        }
        break;
    case 4:
        func_00520E30();
        INFOW_ChangeMessage(0x56, NULL);
        work->state = 5;
        break;
    case 5:
        if (func_00520E88(&result) == 1) {
            if (result == 1) {
                INFOW_ChangeMessage(-1, NULL);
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
        ret = MC_GetInfo(&D_005450E0, &D_005450E4, &D_005450E8);
        if (ret == 1) {
            if (D_005450E0 == 2) {
                if (D_005450E8 == 1) {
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
        if (MC_GetInfo(&D_005450E0, NULL, NULL) == 1 && D_005450E0 == 2) {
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
        ret = func_005205B0();
        if (ret == 1) {
            if (D_005458F0 == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 2;
                work->nextState = 0xB;
                work->state = 0x14;
            } else {
                func_00520AF8();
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
        D_005458F1 = 0x10;
        func_005213C8(0);
        INFOW_ChangeMessage(0x57, NULL);
        work->state = 0xD;
        break;
    case 13:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_005216B8();

            if (sel == 0) {
                file = func_005216D0();
                if (D_00545100[file].unk0 == 0xFF) {
                    SNDDRV_StartSound(0xFD);
                    func_005219E0();
                    MCW_OpenMcWindow(0xF);
                    work->nextState = 0xE;
                    work->state = 0x13;
                } else if (D_00545100[file].unk0 != 0xFE) {
                    SNDDRV_StartSound(0xFD);
                    func_005219E0();
                    D_00545D87 = file;
                    strcpy(D_005447C8, D_005453E0[file].path);
                    strcat(D_005447C8, D_005453E0[file].path);
                    MC_InitSLSize();
                    MCW_OpenMcWindow(3);
                    work->nextState = 0xF;
                    work->state = 0x13;
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            } else if (sel == 1) {
                func_00521588();
                INFOW_ChangeMessage(-1, NULL);
                work->state = 4;
            }
        } else if (ret == -1) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x12;
        } else if (ret == -2) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_OpenMcWindow(1);
            work->nextState = 8;
            work->state = 0x13;
        }
        break;
    case 14:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            if (MCW_GetMcWindowKey() != -1) {
                func_005216F0();
                MCW_CloseMcWindow();
                work->nextState = 0xD;
                work->retryState = 0x14;
                work->state = 0x15;
            }
        } else if (ret == -1) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        } else if (ret == -2) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        }
        break;
    case 15:
        handle = FIFO_GetHandle(0xD837);
        ret = MC_Read(D_005447C8, FIFO_GetAddress(handle), 0xF200);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            func_00525B60();
            SL_LAST_SAVE->slot = D_005453E0[D_00545D87].slot;
            head = &D_00545100[D_00545D87];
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
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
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
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x16;
            work->state = 0x14;
        }
        break;
    case 17:
        if (MCW_GetMcWindowKey() != -1) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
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
        func_0051FF20(0);
        INFOW_Close();
        work->state = 0x17;
        break;
    case 23:
        if (func_005200C8() == 1 && INFOW_IsEnd() == 1) {
            func_005204C8();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 1;
            work->state = 0x1A;
        }
        break;
    case 24:
        func_0051FF20(0);
        INFOW_Close();
        work->state = 0x19;
        break;
    case 25:
        if (func_005200C8() == 1 && INFOW_IsEnd() == 1) {
            func_005204C8();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 2;
            work->state = 0x1A;
        }
        break;
    }
}

/* from ovl/title/work/t024/func_00523C60.c */
/* Task of the "save your progress?" confirmation: builds its bars, lines and cursor, moves the cursor and reports Yes/No. */
void func_00523C60(Task *task)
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

/* from ovl/title/work/t025/func_005242B8.c */
/* Game-data save screen task: loads the screen, asks for confirmation, checks/formats the memory card, lists the files, writes the chosen one and closes. */
void func_005242B8(Task *task)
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
            func_00520118(0x6489);
            FIFO_LockMemory(FIFO_GetHandle(DISC_GetFifoId(0x648A)));
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_00525A10();
            func_0051FF20(1);
            INFOW_Open(-1, NULL);
            work->unk0 = 3;
        }
        break;
    case 3:
        if (func_005200C8() == 1) {
            work->unk0 = 4;
        }
        break;
    case 4:
        if (work->padOn == 1) {
            work->unk0 = 5;
        }
        break;
    case 5:
        func_00520E30();
        INFOW_ChangeMessage(0x32, NULL);
        work->unk0 = 6;
        break;
    case 6:
        if (func_00520E88(&result) == 1) {
            if (result == 1) {
                INFOW_ChangeMessage(-1, NULL);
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
        ret = MC_GetInfo(&D_005450E0, &D_005450E4, &D_005450E8);
        if (ret == 1) {
            if (D_005450E0 == 2) {
                if (D_005450E8 == 1) {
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
        if (MC_GetInfo(&D_005450E0, NULL, NULL) == 1 && D_005450E0 == 2) {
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
        ret = func_005205B0();
        if (ret == 1) {
            func_00520AF8();
            MCW_CloseMcWindow();
            work->nextState = 0x10;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            work->unk0 = 8;
        }
        break;
    case 14:
        if (MC_GetInfo(&D_005450E0, &D_005450E4, &D_005450E8) == 1) {
            work->unk0 = 0xF;
        }
        break;
    case 15:
        ret = func_005205B0();
        if (ret == 1) {
            func_00520AF8();
            work->unk0 = 0x10;
        } else if (ret == -1) {
            work->unk0 = 0xE;
        }
        break;
    case 16:
        D_005458F1 = 0x10;
        func_005213C8(1);
        INFOW_ChangeMessage(0x33, NULL);
        work->unk0 = 0x12;
        break;
    case 17:
        func_005216F0();
        work->unk0 = 0x12;
        break;
    case 18:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_005216B8();

            if (sel == 0) {
                SNDDRV_StartSound(0xFD);
                MC_InitSLSize();
                file = func_005216D0();
                D_00545D87 = file;
                if (D_00545100[file].unk0 == 0xFE) {
                    if (D_005450E4 >= 0x5EU) {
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
                func_005219E0();
            } else if (sel == 1) {
                func_00521588();
                INFOW_ChangeMessage(-1, NULL);
                work->unk0 = 5;
            }
        } else if (ret == -1) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_OpenMcWindow(0);
            work->nextState = 8;
            work->unk0 = 0x1C;
        } else if (ret == -2) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_OpenMcWindow(1);
            work->nextState = 9;
            work->unk0 = 0x1C;
        }
        break;
    case 19:
        if (MCW_GetMcWindowKey() != -1) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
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
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 21:
        ret = func_00524DE8(0, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            D_00545D87 = D_00545D86;
            SL_LAST_SAVE->slot = D_005453E0[D_00545D87].slot;
            head = &D_00545100[D_00545D87];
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
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 9;
            work->unk0 = 0x1D;
        }
        break;
    case 22:
        if (MCW_GetMcWindowKey() != -1) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x1F;
            work->unk0 = 0x1D;
        }
        break;
    case 23:
    case 24:
        if (MCW_GetMcWindowKey() != -1) {
            func_00521588();
            MCW_CloseMcWindow();
            INFOW_ChangeMessage(-1, NULL);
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
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 26:
        ret = func_00524DE8(1, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            SL_LAST_SAVE->slot = D_005453E0[D_00545D87].slot;
            head = &D_00545100[D_00545D87];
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
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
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
        func_0051FF20(0);
        INFOW_Close();
        work->unk0 = 0x20;
        break;
    case 32:
        ret = func_005200C8();
        if (ret == 1) {
            s32 end = INFOW_IsEnd();

            if (end == ret) {
                func_005204C8();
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
        func_0051FF20(0);
        INFOW_Close();
        work->unk0 = 0x22;
        break;
    case 34:
        if (func_005200C8() == 1 && INFOW_IsEnd() == 1) {
            func_005204C8();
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

/* from ovl/title/work/t026/func_00524DE8.c */
/* Game-data save state machine: builds the save directory name, removes an old save, makes the directory and
   writes icon.sys, user.ico, the game data and the file header. Returns 0 while busy, 1 when done, -1 on an
   error and -2 when there is no card. */
s32 func_00524DE8(s32 overwrite, s16 arg1, s16 arg2)
{
    s32 bgColor[4][4] = {
        { 0x80, 0, 0, 0 },
        { 0, 0x80, 0, 0 },
        { 0, 0, 0x80, 0 },
        { 0x80, 0x80, 0x80, 0 },
    };
    f32 lightDir[3][4] = {
        { 0.5f, 0.5f, 0.5f, 0.0f },
        { 0.0f, -0.4f, -0.1f, 0.0f },
        { -0.5f, -0.5f, 0.5f, 0.0f },
    };
    f32 lightColor[3][4] = {
        { 0.48f, 0.48f, 0.03f, 0.0f },
        { 0.5f, 0.33f, 0.2f, 0.0f },
        { 0.14f, 0.14f, 0.38f, 0.0f },
    };
    f32 ambient[4] = { 0.5f, 0.5f, 0.5f, 0.0f };
    char *digits[10] = {
        "\x82\x4F", "\x82\x50", "\x82\x51", "\x82\x52", "\x82\x53",
        "\x82\x54", "\x82\x55", "\x82\x56", "\x82\x57", "\x82\x58",
    };
    sceCdCLOCK clock;
    char number[16];
    s32 ret;
    s32 handle;
    s32 file;
    u8 *data;

    switch (D_0052FEFC) {
    case 0:
        if (overwrite == 0) {
            D_00545D86 = D_00544CC0 = func_005216D0();
            sprintf(number, "%04d", D_00544CC0);
            strcpy(D_005458B0, "/");
            strcat(D_005458B0, "BASLUS-21270G");
            strcat(D_005458B0, number);
            D_0052FEFC = 7;
        } else {
            file = func_005216D0();
            D_00544CC0 = D_005453E0[(u8)file].slot;
            sprintf(number, "%04d", D_00544CC0);
            strcpy(D_005458B0, "/");
            strcat(D_005458B0, "BASLUS-21270G");
            strcat(D_005458B0, number);
            strcpy(D_00544C80, D_005458B0);
            strcat(D_00544C80, "/*");
            D_0052FEFC = 1;
        }
        break;
    case 1:
        ret = MC_GetDir(D_00544C80, 6, D_00544880);
        if (ret > 0) {
            D_0052FEFC = 8;
        } else if (ret == -3) {
            D_0052FEFC = 7;
        } else if (ret == -4) {
            strcpy(D_00544C80, D_005458B0);
            strcat(D_00544C80, "/");
            strcat(D_00544C80, "icon.sys");
            D_0052FEFC = 2;
        } else if (ret == -1) {
            D_0052FEFC = 0;
            return -1;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        }
        break;
    case 2:
        ret = MC_Delete(D_00544C80);
        if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        }
        if (ret != 0) {
            strcpy(D_00544C80, D_005458B0);
            strcat(D_00544C80, "/");
            strcat(D_00544C80, "user.ico");
            D_0052FEFC = 3;
        }
        break;
    case 3:
        ret = MC_Delete(D_00544C80);
        if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        }
        if (ret != 0) {
            strcpy(D_00544C80, D_005458B0);
            strcat(D_00544C80, D_005458B0);
            D_0052FEFC = 4;
        }
        break;
    case 4:
        ret = MC_Delete(D_00544C80);
        if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        }
        if (ret != 0) {
            strcpy(D_00544C80, D_005458B0);
            strcat(D_00544C80, "/");
            strcat(D_00544C80, "pad.bin");
            D_0052FEFC = 5;
        }
        break;
    case 5:
        ret = MC_Delete(D_00544C80);
        if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        }
        if (ret != 0) {
            D_0052FEFC = 6;
        }
        break;
    case 6:
        ret = MC_Delete(D_005458B0);
        if (ret == 1) {
            D_0052FEFC = 7;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        } else if (ret != 0) {
            D_0052FEFC = 0;
            return -1;
        }
        break;
    case 7:
        ret = MC_MkDir(D_005458B0);
        if (ret == 1) {
            D_0052FEFC = 8;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        } else if (ret != 0) {
            D_0052FEFC = 0;
            return -1;
        }
        break;
    case 8:
        memset(&D_00544D00, 0, 0x3C4);
        strcpy(D_00544D00.Head, "PS2D");
        strcpy(D_00544D00.TitleName, "\x82\x6C\x82\x72\x81\x40\x82\x72\x82\x60\x82\x66\x82\x60");
        strcat(D_00544D00.TitleName, "\x82\x65\x82\x68\x82\x6B\x82\x64\x81\x40\x81\x6D");
        strcat(D_00544D00.TitleName, digits[(D_00544CC0 + 1) / 10]);
        strcat(D_00544D00.TitleName, digits[(D_00544CC0 + 1) % 10]);
        strcat(D_00544D00.TitleName, "\x81\x6E\x81\x40");
        if ((u8)(GAME_SYS_WORK->playHour / 10) != 0) {
            strcat(D_00544D00.TitleName, digits[GAME_SYS_WORK->playHour / 10]);
        }
        strcat(D_00544D00.TitleName, digits[GAME_SYS_WORK->playHour % 10]);
        strcat(D_00544D00.TitleName, "\x81\x46");
        strcat(D_00544D00.TitleName, digits[GAME_SYS_WORK->playMinute / 10]);
        strcat(D_00544D00.TitleName, digits[GAME_SYS_WORK->playMinute % 10]);
        D_00544D00.OffsLF = 0xE;
        D_00544D00.TransRate = 0x60;
        memcpy(D_00544D00.BgColor, bgColor, sizeof(bgColor));
        memcpy(D_00544D00.LightDir, lightDir, sizeof(lightDir));
        memcpy(D_00544D00.LightColor, lightColor, sizeof(lightColor));
        memcpy(D_00544D00.Ambient, ambient, sizeof(ambient));
        strcpy(D_00544D00.FnameView, "user.ico");
        strcpy(D_00544D00.FnameCopy, "user.ico");
        strcpy(D_00544D00.FnameDel, "user.ico");
        strcpy(D_00544C80, D_005458B0);
        strcat(D_00544C80, "/");
        strcat(D_00544C80, "icon.sys");
        D_0052FEFC = 9;
        break;
    case 9:
        ret = MC_GetDir(D_00544C80, 1, D_00544840);
        if (ret == 1) {
            D_0052FEFC = 0xA;
        } else if (ret == -4 || ret == -3) {
            D_0052FEFC = 0xB;
        } else if (ret == -1) {
            D_0052FEFC = 0;
            return -1;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        }
        break;
    case 10:
        ret = MC_Delete(D_00544C80);
        if (ret == 1) {
            D_0052FEFC = 0xB;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        } else if (ret != 0) {
            D_0052FEFC = 0;
            return -1;
        }
        break;
    case 11:
        ret = MC_Write(D_00544C80, (u8 *)&D_00544D00, 0x3C4);
        if (ret == 1) {
            strcpy(D_00544C80, D_005458B0);
            strcat(D_00544C80, "/");
            strcat(D_00544C80, "user.ico");
            D_0052FEFC = 0xC;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        } else if (ret != 0) {
            D_0052FEFC = 0;
            return -1;
        }
        break;
    case 12:
        ret = MC_GetDir(D_00544C80, 1, D_00544840);
        if (ret == 1) {
            D_0052FEFC = 0xD;
        } else if (ret == -4 || ret == -3) {
            D_0052FEFC = 0xE;
        } else if (ret == -1) {
            D_0052FEFC = 0;
            return -1;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        }
        break;
    case 13:
        ret = MC_Delete(D_00544C80);
        if (ret == 1) {
            D_0052FEFC = 0xE;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        } else if (ret != 0) {
            D_0052FEFC = 0;
            return -1;
        }
        break;
    case 14:
        handle = FIFO_GetHandle(DISC_GetFifoId(0x648A));
        ret = MC_Write(D_00544C80, data = FIFO_GetAddress(handle), 0x6A96);
        if (ret == 1) {
            strcpy(D_00544C80, D_005458B0);
            strcat(D_00544C80, D_005458B0);
            D_0052FEFC = 0xF;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        } else if (ret != 0) {
            D_0052FEFC = 0;
            return -1;
        }
        break;
    case 15:
        ret = MC_GetDir(D_00544C80, 1, D_00544840);
        if (ret == 1) {
            D_0052FEFC = 0x10;
        } else if (ret == -4 || ret == -3) {
            D_0052FEFC = 0x11;
        } else if (ret == -1) {
            D_0052FEFC = 0;
            return -1;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        }
        break;
    case 16:
        ret = MC_Delete(D_00544C80);
        if (ret == 1) {
            D_0052FEFC = 0x11;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        } else if (ret != 0) {
            D_0052FEFC = 0;
            return -1;
        }
        break;
    case 17:
        handle = FIFO_GetHandle(0xD837);
        ret = MC_Write(D_00544C80, data = FIFO_GetAddress(handle), 0xF200);
        if (ret == 1) {
            D_00545880.unk0 = *(u8 *)0x01FDE88E;
            strcpy(D_00545880.unk1, (char *)0x01FDE880);
            strcpy(D_00545880.unkF, (char *)0x01FDEDA8);
            D_00545880.unk21 = GAME_SYS_WORK->playHour;
            D_00545880.unk22 = GAME_SYS_WORK->playMinute;
            D_00545880.unk23 = GAME_SYS_WORK->playSecond;
            D_00545880.unk26 = arg2;
            D_00545880.unk24 = arg1;
            sceCdReadClock(&clock);
            D_00545880.unk28 = clock.year;
            D_00545880.unk29 = clock.month;
            D_00545880.unk2A = clock.day;
            D_00545880.unk2B = clock.hour;
            D_00545880.unk2C = clock.minute;
            D_00545880.unk2D = clock.second;
            strcpy(D_00544C80, D_005458B0);
            strcat(D_00544C80, "/");
            strcat(D_00544C80, "pad.bin");
            D_0052FEFC = 0x12;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        } else if (ret != 0) {
            D_0052FEFC = 0;
            return -1;
        }
        break;
    case 18:
        ret = MC_GetDir(D_00544C80, 1, D_00544840);
        if (ret == 1) {
            D_0052FEFC = 0x13;
        } else if (ret == -4 || ret == -3) {
            D_0052FEFC = 0x14;
        } else if (ret == -1) {
            D_0052FEFC = 0;
            return -1;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        }
        break;
    case 19:
        ret = MC_Delete(D_00544C80);
        if (ret == 1) {
            D_0052FEFC = 0x14;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        } else if (ret != 0) {
            D_0052FEFC = 0;
            return -1;
        }
        break;
    case 20:
        ret = MC_Write(D_00544C80, (u8 *)&D_00545880, 0x400);
        if (ret == 1) {
            D_0052FEFC = 0;
            return 1;
        } else if (ret == -2) {
            D_0052FEFC = 0;
            return -2;
        } else if (ret != 0) {
            D_0052FEFC = 0;
            return -1;
        }
        break;
    }
    return 0;
}

/* from ovl/title/work/t027/func_00525A10.c */
/* Builds the save file image: compresses the global data, then scrambles it with a key made from the clock; returns the image. */
u8 *func_00525A10(void)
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
    CE_CmpData(D_0052FA78, (u8 *)0x01FDD000, packed);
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

/* from ovl/title/work/t027/func_00525B60.c */
/* Unpacks the loaded save file image: unscrambles it, expands it into the global data and fixes up a few fields. */
void func_00525B60(void)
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
    CE_ExtData(D_0052FA78, packed, (u8 *)0x01FDD000);
    SL_LAST_SAVE->unk25AE = SL_LAST_SAVE->unk25AD;
    SL_LAST_SAVE->unk2870 = -1;
    SL_LAST_SAVE->unk2D22 = 1;
    FIFO_UnLockMemory(FIFO_GetHandle(0xD836));
    FIFO_UnLockMemory(FIFO_GetHandle(0xD838));
}

/* from ovl/title/work/t027/func_00525C50.c */
/* Returns the index of the valid save file with the newest time stamp. */
s32 func_00525C50(void)
{
    s32 newest;
    s32 i;

    newest = 0;
    for (i = 1; i < 16; i++) {
        if (D_005453E0[i].slot == 0xFF) {
            continue;
        }
        if (D_00545100[i].unk0 == 0xFF) {
            continue;
        }
        if (D_005453E0[newest].year < D_005453E0[i].year) {
            newest = i;
        } else if (D_005453E0[newest].year == D_005453E0[i].year) {
            if (D_005453E0[newest].month < D_005453E0[i].month) {
                newest = i;
            } else if (D_005453E0[newest].month == D_005453E0[i].month) {
                if (D_005453E0[newest].day < D_005453E0[i].day) {
                    newest = i;
                } else if (D_005453E0[newest].day == D_005453E0[i].day) {
                    if (D_005453E0[newest].hour < D_005453E0[i].hour) {
                        newest = i;
                    } else if (D_005453E0[newest].hour == D_005453E0[i].hour) {
                        if (D_005453E0[newest].min < D_005453E0[i].min) {
                            newest = i;
                        } else if (D_005453E0[newest].min == D_005453E0[i].min) {
                            if (D_005453E0[newest].sec < D_005453E0[i].sec) {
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

/* from ovl/title/work/t027/MCW_OpenMcWindow.c */
/* Opens the memory card message window for the given message. */
void MCW_OpenMcWindow(s32 message)
{
    McWinWork *work;

    D_00545E00 = SYS_RgstTask(func_00525F18, 0x20, 0xFF);
    work = (McWinWork *)D_00545E00->state;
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

/* from ovl/title/work/t027/MCW_OpenMcWindowIsEnd.c */
/* Returns 1 once the memory card window has finished opening. */
s32 MCW_OpenMcWindowIsEnd(void)
{
    McWinWork *work = (McWinWork *)D_00545E00->state;

    return work->unk1D == 1;
}

/* from ovl/title/work/t027/MCW_CloseMcWindow.c */
/* Starts closing the memory card window. */
void MCW_CloseMcWindow(void)
{
    McWinWork *work = (McWinWork *)D_00545E00->state;

    work->state = 2;
    work->unk1D = 2;
}

/* from ovl/title/work/t027/MCW_CloseMcWindowIsEnd.c */
/* Returns 1 (and deletes the window task) once the memory card window has closed. */
s32 MCW_CloseMcWindowIsEnd(void)
{
    McWinWork *work = (McWinWork *)D_00545E00->state;

    if (work->state == 3) {
        SYS_DelTask(D_00545E00);
        D_00545E00 = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/title/work/t027/MCW_GetMcWindowKey.c */
/* Returns the key result of the memory card window (-1 while none). */
s32 MCW_GetMcWindowKey(void)
{
    McWinWork *work = (McWinWork *)D_00545E00->state;

    return work->key;
}

/* from ovl/title/work/t028/func_00525F18.c */
/* Task of the memory card message window: builds the frame, the Yes/No cursor and the progress bar, prints the
   message, handles the confirm / Yes-No input or advances the progress bar, and removes the prims on close. */
void func_00525F18(Task *task)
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
        D_00545E08.unk0 = 3;
        D_00545E08.unk4 = 0x6BF;
        D_00545E08.unk8 = 0x50;
        D_00545E08.unkC = work->unk10;
        D_00545E08.unk10 = 0x160;
        D_00545E08.unk14 = work->unk14;
        D_00545E08.unk18 = 0xFF;
        D_00545E08.unk1C = 0xFF;
        D_00545E08.unk20 = 0xD;
        D_00545E08.unk38 = D_00545E48;
        D_00545E08.unk3C = D_00545E90;
        WIN_NormalDrawInit(&D_00545E08);
        WIN_NormalDraw(&D_00545E08);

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

/* from ovl/title/work/t029/WINCMN_GetMergeFileAdr.c */
/* Returns the address of entry `index` inside a merged file. */
void *WINCMN_GetMergeFileAdr(void *file, s32 index)
{
    return (u8 *)file + func_005269E8(file, index);
}

/* from ovl/title/work/t029/func_005269E8.c */
/* Returns the offset of entry `index` from a merged file's header table. */
s32 func_005269E8(void *file, s32 index)
{
    return ((s32 *)file)[index + 3];
}

/* from ovl/title/work/t029/WINCMN_GetCharaName.c */
/* Copies the name of a character into `dst`. */
void WINCMN_GetCharaName(u8 charaNo, char *dst)
{
    u8 *chara;

    func_0(charaNo, &chara);
    strcpy(dst, (char *)(0x01FDE880 + chara[0] * 0x78));
}

/* from ovl/title/work/t029/WINCMN_GetZeneiNum.c */
/* Counts the occupied front-row (zenei) party slots. */
s32 WINCMN_GetZeneiNum(void)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < 3; i++) {
        u8 *slot = (u8 *)0x01FDDB89 + i;

        if (*slot != 0xFF) {
            count++;
        }
    }
    return count;
}

/* from ovl/title/work/t029/WINCMN_GetKoeiNum.c */
/* Counts the occupied back-row (koei) party slots. */
s32 WINCMN_GetKoeiNum(void)
{
    s32 count = 0;
    s32 i;
    u8 *party = (u8 *)0x01FDDB8C;

    for (i = 0; i < 3; party++, i++) {
        if (*party != 0xFF) {
            count++;
        }
    }
    return count;
}

/* from ovl/title/work/t029/WINCMN_GetTekiNum.c */
/* Counts the occupied enemy slots. */
s32 WINCMN_GetTekiNum(void)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (((WincmnTekiEntry *)0x01FEFF60)[i].id != 0xFFFF) {
            count++;
        }
    }
    return count;
}

/* from ovl/title/work/t029/WINCMN_GetKetasu.c */
/* Returns the number of decimal digits of a value. */
s32 WINCMN_GetKetasu(s32 value)
{
    s32 digits = 1;

    for (;;) {
        value /= 10;
        if (value == 0) {
            break;
        }
        digits++;
    }
    return digits;
}

/* from ovl/title/work/t029/WINCMN_DelTexture.c */
/* Deletes every window texture and clears the face character list. */
void WINCMN_DelTexture(void)
{
    s32 i;
    for (i = 0; i < 0x4F; i++) {
        if (win_texHList[i] != -1) {
            B3D_DelTexture(win_texHList[i]);
            win_texHList[i] = -1;
        }
    }
    for (i = 0; i < 6; i++) {
        face_charaNo[i] = 0xFF;
    }
}

/* from ovl/title/work/t029/WINCMN_GetCharaStatus.c */
/* Fills `list` (4 entries, -1 terminated) with the status ailments of a character. */
void WINCMN_GetCharaStatus(u8 charaNo, s8 *list)
{
    s32 count;
    s32 i;

    count = func_0(charaNo, list);
    for (i = count; i < 4; i++) {
        list[i] = -1;
    }
    if (func_0(charaNo, 6) == 1) {
        return;
    }
    if (func_0(charaNo, 8) != 1) {
        if (func_0(charaNo, 7) == 1) {
            list[count] = 8;
            count++;
        }
    }
    if (func_0(charaNo, 9) == 1) {
        list[count] = 9;
    }
}

/* from ovl/title/work/t029/WINCMN_GetMSStatus.c */
/* Fills `list` (6 entries, -1 terminated) with the status ailments of a mobile suit. */
void WINCMN_GetMSStatus(u8 msNo, s8 *list)
{
    s32 count;
    s32 i;

    count = func_0(msNo, list);
    for (i = count; i < 6; i++) {
        list[i] = -1;
    }
    if (func_0(msNo, 1) != 1) {
        if (func_0(msNo, 1) == 1) {
            list[count] = 1;
            count++;
        }
    }
    if (func_0(msNo, 3) != 1) {
        if (func_0(msNo, 3) == 1) {
            list[count] = 3;
            count++;
        }
    }
    if (func_0(msNo, 5) != 1) {
        if (func_0(msNo, 5) == 1) {
            list[count] = 5;
        }
    }
}

/* from ovl/title/work/t030/WINCMN_GetTechnicSortList.c */
/* Sorts a list of technique numbers into ascending order. */
void WINCMN_GetTechnicSortList(u16 *list, s32 num)
{
    if (num >= 2) {
        func_00526E88(list, 0, num - 1);
    }
}

/* from ovl/title/work/t030/WINCMN_GetBstSortList.c */
/* Sorts a list of character numbers by sort key, then by number among equal keys. */
void WINCMN_GetBstSortList(u16 *list, s32 num)
{
    s32 i;
    u16 a;
    u16 b;

    if (num >= 2) {
        func_00526FB8(list, 0, num - 1);
        for (i = 0; i <= num - 2; i++) {
            a = list[i];
            b = list[i + 1];
            if (CHARA_SORT_KEY(a) == CHARA_SORT_KEY(b) && b < a) {
                list[i] = b;
                list[i + 1] = a;
            }
        }
    }
}

/* from ovl/title/work/t030/func_00526E88.c */
/* Quicksort of list[lo..hi] by value. */
void func_00526E88(u16 *list, s32 lo, s32 hi)
{
    s32 mid;

    if (lo < hi) {
        mid = func_00526F00(list, lo, hi);
        func_00526E88(list, lo, mid - 1);
        func_00526E88(list, mid + 1, hi);
    }
}

/* from ovl/title/work/t030/func_00526F00.c */
/* Quicksort partition step by value: pivot is list[hi], returns its final index. */
s32 func_00526F00(u16 *list, s32 lo, s32 hi)
{
    s32 i = lo - 1;
    s32 j = hi;
    u16 tmp;

    for (;;) {
        do {
            i++;
        } while (list[i] < list[hi]);
        do {
            j--;
        } while (i < j && list[j] > list[hi]);
        if (i >= j) {
            break;
        }
        tmp = list[i];
        list[i] = list[j];
        list[j] = tmp;
    }
    tmp = list[i];
    list[i] = list[hi];
    list[hi] = tmp;
    return i;
}

/* from ovl/title/work/t030/func_00526FB8.c */
/* Quicksort of list[lo..hi] by the sort key of each character. */
void func_00526FB8(u16 *list, s32 lo, s32 hi)
{
    s32 mid;

    if (lo < hi) {
        mid = func_00527030(list, lo, hi);
        func_00526FB8(list, lo, mid - 1);
        func_00526FB8(list, mid + 1, hi);
    }
}

/* from ovl/title/work/t030/func_00527030.c */
/* Quicksort partition step by character sort key: pivot is list[hi], returns its final index. */
s32 func_00527030(u16 *list, s32 lo, s32 hi)
{
    s32 i = lo - 1;
    s32 j = hi;
    u16 tmp;

    for (;;) {
        do {
            i++;
        } while (CHARA_SORT_KEY(list[i]) < CHARA_SORT_KEY(list[hi]));
        j--;
        if (i < j) {
            while (CHARA_SORT_KEY(list[hi]) < CHARA_SORT_KEY(list[j])) {
                j--;
                if (i >= j) {
                    break;
                }
            }
        }
        if (i >= j) {
            break;
        }
        tmp = list[i];
        list[i] = list[j];
        list[j] = tmp;
    }
    tmp = list[i];
    list[i] = list[hi];
    list[hi] = tmp;
    return i;
}

/* from ovl/title/work/t030/WINCMN_drawLinkF4.c */
/* Sets up 2D draw primitive `id` as a flat untextured rectangle at an offset and links it. */
void WINCMN_drawLinkF4(WincmnLinkF4 *param, s32 id, s32 offsetX, s32 offsetY)
{
    B3d2DDrawPrim *prim = B3D_Get2DDrawPrim(id);

    prim->unk8 = param->unkE;
    prim->unkC = win_camH;
    prim->unk28 = -1;
    prim->unk32 = -(param->x + offsetX);
    prim->unk34 = -(param->y + offsetY);
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = param->w;
    prim->unk30 = param->h;
    prim->unk3C = 0;
    prim->color.r = param->color.r;
    prim->color.g = param->color.g;
    prim->color.b = param->color.b;
    prim->color.a = param->color.a;
    prim->unkD = param->unk10;
    prim->unkF = param->unk11;
    B3D_Link2DDrawPrim(id);
}

/* from ovl/title/work/t030/WINCMN_drawLinkG4.c */
/* Sets up 2D draw primitive `id` as a gouraud untextured quad and links it. */
void WINCMN_drawLinkG4(WincmnLinkG4 *param, s32 id)
{
    WinQuadPrim *prim = (WinQuadPrim *)B3D_Get2DDrawPrim(id);

    prim->unk8 = param->unk1A;
    prim->unkC = win_camH;
    prim->unk98 = -1;
    prim->color[0].r = param->color[0].r;
    prim->color[1].r = param->color[3].r;
    prim->color[2].r = param->color[2].r;
    prim->color[3].r = param->color[1].r;
    prim->color[0].g = param->color[0].g;
    prim->color[1].g = param->color[3].g;
    prim->color[2].g = param->color[2].g;
    prim->color[3].g = param->color[1].g;
    prim->color[0].b = param->color[0].b;
    prim->color[1].b = param->color[3].b;
    prim->color[2].b = param->color[2].b;
    prim->color[3].b = param->color[1].b;
    prim->color[0].a = param->color[0].a;
    prim->color[1].a = param->color[3].a;
    prim->color[2].a = param->color[2].a;
    prim->color[3].a = param->color[1].a;
    prim->unkD = param->unk1C;
    prim->unkF = param->unk1D;
    B3D_Link2DDrawPrim(id);
}

/* from ovl/title/work/t030/WINCMN_drawLinkFT4.c */
/* Sets up 2D draw primitive `id` as a flat textured rectangle at an offset and links it. */
void WINCMN_drawLinkFT4(WincmnTexRect *tex, WincmnLinkFT4 *param, s32 id, s32 offsetX, s32 offsetY)
{
    B3d2DDrawPrim *prim = B3D_Get2DDrawPrim(id);

    prim->unk8 = param->unkC | 8;
    prim->unkC = win_camH;
    prim->unk28 = D_005167F0[tex->texNo].texture;
    prim->unk2A = tex->u;
    prim->unk2C = tex->v;
    prim->unk2E = tex->w;
    prim->unk30 = tex->h;
    prim->unk32 = -(param->x + offsetX);
    prim->unk34 = -(param->y + offsetY);
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->color.r = param->color.r;
    prim->color.g = param->color.g;
    prim->color.b = param->color.b;
    prim->color.a = param->color.a;
    prim->unkD = param->unkE;
    prim->unkF = param->unkF;
    B3D_Link2DDrawPrim(id);
}

/* from ovl/title/work/t030/WINCMN_drawLinkGT4.c */
/* Sets up 2D draw primitive `id` as a gouraud textured quad and links it. */
void WINCMN_drawLinkGT4(WincmnTexRect *tex, WincmnLinkGT4 *param, s32 id)
{
    WinQuadPrim *prim = (WinQuadPrim *)B3D_Get2DDrawPrim(id);

    prim->unk8 = param->unk18;
    prim->unkC = win_camH;
    prim->unk98 = D_005167F0[tex->texNo].texture;
    prim->u[0] = tex->u;
    prim->v[0] = tex->v;
    prim->u[1] = tex->u + tex->w;
    prim->v[1] = tex->v;
    prim->u[2] = prim->u[1];
    prim->v[2] = tex->v + tex->h;
    prim->u[3] = prim->u[0];
    prim->v[3] = prim->v[2];
    prim->color[0].r = param->color[0].r;
    prim->color[1].r = param->color[3].r;
    prim->color[2].r = param->color[2].r;
    prim->color[3].r = param->color[1].r;
    prim->color[0].g = param->color[0].g;
    prim->color[1].g = param->color[3].g;
    prim->color[2].g = param->color[2].g;
    prim->color[3].g = param->color[1].g;
    prim->color[0].b = param->color[0].b;
    prim->color[1].b = param->color[3].b;
    prim->color[2].b = param->color[2].b;
    prim->color[3].b = param->color[1].b;
    prim->color[0].a = param->color[0].a;
    prim->color[1].a = param->color[3].a;
    prim->color[2].a = param->color[2].a;
    prim->color[3].a = param->color[1].a;
    prim->unkD = param->unk1A;
    prim->unkF = param->unk1B;
    B3D_Link2DDrawPrim(id);
}

/* from ovl/title/work/t031/WINCMN_DrawF4.c */
/* Sets up a flat-coloured window sprite prim: tinted colour, position and priority. */
void WINCMN_DrawF4(WincmnF4Param *param)
{
    B3d2DDrawPrim *prim = B3D_Get2DDrawPrim(param->primId);

    prim->unk8 |= 1;
    prim->unk38 = param->unk1C;
    prim->color.r = param->data->color.r * param->bright / 255;
    prim->color.g = param->data->color.g * param->bright / 255;
    prim->color.b = param->data->color.b * param->bright / 255;
    prim->color.a = param->data->color.a * param->alpha / 255;
    prim->x = param->x;
    prim->y = param->y;
    prim->unk48 = 65535.0f;
    prim->unkE = (u8)param->prio - param->data->prio;
}

/* from ovl/title/work/t031/WINCMN_DrawG4.c */
/* Sets up a gouraud-shaded window quad prim: tinted corner colours, scaled rectangle and priority. */
void WINCMN_DrawG4(WincmnG4Param *param)
{
    WincmnG4Data *data = param->data;
    B3d2DDrawQuad *quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(param->primId);

    f32 left;
    f32 top;

    ((B3d2DDrawPrim *)quad)->unk8 |= 1;
    quad->colors[0].r = data->colors[0].r * param->bright / 255;
    quad->colors[1].r = data->colors[3].r * param->bright / 255;
    quad->colors[2].r = data->colors[2].r * param->bright / 255;
    quad->colors[3].r = data->colors[1].r * param->bright / 255;
    quad->colors[0].g = data->colors[0].g * param->bright / 255;
    quad->colors[1].g = data->colors[3].g * param->bright / 255;
    quad->colors[2].g = data->colors[2].g * param->bright / 255;
    quad->colors[3].g = data->colors[1].g * param->bright / 255;
    quad->colors[0].b = data->colors[0].b * param->bright / 255;
    quad->colors[1].b = data->colors[3].b * param->bright / 255;
    quad->colors[2].b = data->colors[2].b * param->bright / 255;
    quad->colors[3].b = data->colors[1].b * param->bright / 255;
    quad->colors[0].a = data->colors[0].a * param->alpha / 255;
    quad->colors[1].a = data->colors[3].a * param->alpha / 255;
    quad->colors[2].a = data->colors[2].a * param->alpha / 255;
    quad->colors[3].a = data->colors[1].a * param->alpha / 255;
    quad->x[0] = left = (param->offX + data->x) * param->scale + param->x;
    quad->y[0] = top = (param->offY + data->y) * param->scale + param->y;
    quad->z[0] = 65535.0f;
    quad->x[2] = quad->x[1] = left + data->w * param->scale;
    quad->y[1] = top;
    quad->z[1] = 65535.0f;
    quad->y[3] = quad->y[2] = top + data->h * param->scale;
    quad->x[3] = left;
    quad->z[3] = quad->z[2] = 65535.0f;
    ((B3d2DDrawPrim *)quad)->unkE = (u8)param->prio - data->prio;
}

/* from ovl/title/work/t031/WINCMN_DrawFT4.c */
/* Sets up a flat-coloured textured window sprite prim: tinted colour, position and priority. */
void WINCMN_DrawFT4(WincmnFT4Param *param)
{
    B3d2DDrawPrim *prim = B3D_Get2DDrawPrim(param->primId);

    prim->unk8 |= 1;
    prim->unk38 = param->unk1C;
    prim->color.r = param->data->color.r * param->bright / 255;
    prim->color.g = param->data->color.g * param->bright / 255;
    prim->color.b = param->data->color.b * param->bright / 255;
    prim->color.a = param->data->color.a * param->alpha / 255;
    prim->x = param->x;
    prim->y = param->y;
    prim->unk48 = 65535.0f;
    prim->unkE = (u8)param->prio - param->data->prio;
}

/* from ovl/title/work/t031/WINCMN_DrawGT4.c */
/* Sets up a textured gouraud window quad prim: tinted corner colours, texture-sized rectangle (upside down when the prim is flipped) and priority. */
void WINCMN_DrawGT4(WincmnGT4Param *param)
{
    WincmnGT4Data *data = param->data;
    B3d2DDrawQuad *quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(param->primId);

    ((B3d2DDrawPrim *)quad)->unk8 |= 1;
    quad->colors[0].r = data->colors[0].r * param->bright / 255;
    quad->colors[1].r = data->colors[3].r * param->bright / 255;
    quad->colors[2].r = data->colors[2].r * param->bright / 255;
    quad->colors[3].r = data->colors[1].r * param->bright / 255;
    quad->colors[0].g = data->colors[0].g * param->bright / 255;
    quad->colors[1].g = data->colors[3].g * param->bright / 255;
    quad->colors[2].g = data->colors[2].g * param->bright / 255;
    quad->colors[3].g = data->colors[1].g * param->bright / 255;
    quad->colors[0].b = data->colors[0].b * param->bright / 255;
    quad->colors[1].b = data->colors[3].b * param->bright / 255;
    quad->colors[2].b = data->colors[2].b * param->bright / 255;
    quad->colors[3].b = data->colors[1].b * param->bright / 255;
    quad->colors[0].a = data->colors[0].a * param->alpha / 255;
    quad->colors[1].a = data->colors[3].a * param->alpha / 255;
    quad->colors[2].a = data->colors[2].a * param->alpha / 255;
    quad->colors[3].a = data->colors[1].a * param->alpha / 255;
    if (((B3d2DDrawPrim *)quad)->unk8 & 0x20) {
        f32 left;
        f32 top;

        quad->x[0] = left = (param->offX + data->x) * param->scale + param->x;
        quad->y[0] = top = (param->offY + data->y) * param->scale + param->y + param->tex->h * param->scale;
        quad->z[0] = 65535.0f;
        quad->x[2] = quad->x[1] = left + param->tex->w * param->scale;
        quad->y[1] = top;
        quad->z[1] = 65535.0f;
        quad->y[3] = quad->y[2] = (param->offY + data->y) * param->scale + param->y;
        quad->x[3] = left;
        quad->z[3] = quad->z[2] = 65535.0f;
        ((B3d2DDrawPrim *)quad)->unkE = (u8)param->prio - data->prio;
    } else {
        f32 left;
        f32 top;

        quad->x[0] = left = (param->offX + data->x) * param->scale + param->x;
        quad->y[0] = top = (param->offY + data->y) * param->scale + param->y;
        quad->z[0] = 65535.0f;
        quad->x[2] = quad->x[1] = left + param->tex->w * param->scale;
        quad->y[1] = top;
        quad->z[1] = 65535.0f;
        quad->y[3] = quad->y[2] = top + param->tex->h * param->scale;
        quad->x[3] = left;
        quad->z[3] = quad->z[2] = 65535.0f;
        ((B3d2DDrawPrim *)quad)->unkE = (u8)param->prio - data->prio;
    }
}

/* from ovl/title/work/t032/WINCMN_SetUVWH_NO.c */
/* Shows a number in a row of digit prims, lowest digit first; the unused prims are hidden. */
void WINCMN_SetUVWH_NO(WinNoUvwh *table, s32 prim, s32 value, s32 digits)
{
    B3d2DDrawPrim *p;
    WinNoUvwh *uv;
    s32 ketasu;
    s32 i;
    s32 digit;
    s32 rest;

    ketasu = WINCMN_GetKetasu(value);
    for (i = 0, rest = value; i < ketasu; i++, rest /= 10) {
        digit = rest % 10;
        p = B3D_Get2DDrawPrim(prim + i);
        uv = &table[digit];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
    }
    for (i = ketasu; i < digits; i++) {
        p = B3D_Get2DDrawPrim(prim + i);
        p->unk8 &= ~1;
    }
}

/* from ovl/title/work/t032/WINCMN_SetUVWH_NO_LeftShift.c */
/* Shows a number in a row of digit prims, right-aligned in the field; the leading prims are hidden. */
void WINCMN_SetUVWH_NO_LeftShift(WinNoUvwh *table, s32 prim, s32 value, s32 digits)
{
    B3d2DDrawPrim *p;
    WinNoUvwh *uv;
    s32 ketasu;
    s32 i;
    s32 digit;
    s32 rest;

    ketasu = WINCMN_GetKetasu(value);
    for (i = 0, rest = value; i < ketasu; i++, rest /= 10) {
        digit = rest % 10;
        p = B3D_Get2DDrawPrim(prim + (digits - ketasu) + i);
        uv = &table[digit];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
    }
    for (i = 0; i < digits - ketasu; i++) {
        p = B3D_Get2DDrawPrim(prim + i);
        p->unk8 &= ~1;
    }
}

/* from ovl/title/work/t032/WINCMN_CursorPosShusei1.c */
/* Clamps a list's scroll top and cursor line after the item count changed (one item per line). */
void WINCMN_CursorPosShusei1(s32 *top, s32 *cursor, s32 lines, s32 count)
{
    s32 pos = *top + *cursor;

    if (count == lines) {
        *top = 0;
        if (lines - 1 < pos) {
            *cursor = lines - 1;
        }
    } else if (count < *top + lines) {
        *top = count - lines;
        if (pos - *top < lines) {
            *cursor = pos - *top;
        } else {
            *cursor = lines - 1;
        }
    }
}

/* from ovl/title/work/t032/WINCMN_CursorPosShusei2.c */
/* Clamps a list's scroll top and cursor after the item count changed (two items per line). */
void WINCMN_CursorPosShusei2(s32 *top, s32 *cursor, s32 lines, s32 count)
{
    s32 pos = *top + *cursor;

    if (count == lines) {
        *top = 0;
        if (count * 2 - 1 < pos) {
            *cursor = count * 2 - 1;
        }
    } else if (count * 2 < *top + lines * 2) {
        *top = (count - lines) * 2;
        if (pos - *top < lines * 2) {
            *cursor = pos - *top;
        } else {
            *cursor = lines * 2 - 1;
        }
    }
}

/* from ovl/title/work/t032/WINCMN_SetMSStatus.c */
/* Reorders the 6 mobile suit slots: entries still present in the new list keep their order, new ones are appended. */
void WINCMN_SetMSStatus(s8 *slots, s8 *list)
{
    s8 result[6];
    s8 rest[6];
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        result[i] = -1;
        rest[i] = -1;
    }
    for (i = 0; i < 6; i++) {
        if (list[i] == -1) {
            break;
        }
        rest[i] = list[i];
    }
    count = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++) {
            if (rest[j] != -1 && rest[j] == slots[i]) {
                result[count++] = slots[i];
                rest[j] = -1;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (rest[i] != -1) {
            result[count++] = rest[i];
        }
    }
    for (i = 0; i < 6; i++) {
        slots[i] = result[i];
    }
}

/* from ovl/title/work/t032/WINCMN_SetCharaStatus.c */
/* Reorders the 4 character slots: entries still present in the new list keep their order, new ones are appended. */
void WINCMN_SetCharaStatus(s8 *slots, s8 *list)
{
    s8 result[4];
    s8 rest[4];
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        result[i] = -1;
        rest[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        if (list[i] == -1) {
            break;
        }
        rest[i] = list[i];
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (rest[j] != -1 && rest[j] == slots[i]) {
                result[count++] = slots[i];
                rest[j] = -1;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (rest[i] != -1) {
            result[count++] = rest[i];
        }
    }
    for (i = 0; i < 4; i++) {
        slots[i] = result[i];
    }
}

/* from ovl/title/work/t032/WIN_TitleScrollDrawInit.c */
/* Creates the prims of a window with a title bar and a scroll bar. */
void WIN_TitleScrollDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_005290C0(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_00529270(param->unk3C + 0x1E, param->unk10, param->unk14);
    func_00529448(param->unk38 + 0x48, param->unk24, param->unk28, param->unk2C, param->unk30, param->unk10);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 11;
    init.unk14 = D_00531348;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/title/work/t032/WIN_TitleDrawInit.c */
/* Creates the prims of a window with a title bar. */
void WIN_TitleDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_005290C0(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_00529270(param->unk3C + 0x1E, param->unk10, param->unk14);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 8;
    init.unk14 = D_00531358;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/title/work/t032/WIN_ScrollDrawInit.c */
/* Creates the prims of a window with a scroll bar. */
void WIN_ScrollDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_005290C0(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_00529448(param->unk38 + 0x48, param->unk24, param->unk28, param->unk2C, param->unk30, param->unk10);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 8;
    init.unk14 = D_00531368;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/title/work/t032/WIN_NormalDrawInit.c */
/* Creates the prims of a plain window frame. */
void WIN_NormalDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_005290C0(param->unk38, param->unk3C, param->unk10, param->unk14);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 5;
    init.unk14 = D_00531360;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/title/work/t033/WIN_TitleScrollDraw.c */
/* Updates the eleven prims of a title window with scroll bar and places (or hides) the scroll bar knob. */
void WIN_TitleScrollDraw(WinNormalParam *param)
{
    WincmnF4Param f4;
    WincmnG4Param g4;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 g4Count;
    s32 f4Count;
    B3d2DDrawPrim *prim;
    s32 knobHeight;

    typeNo = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    id = param->unk4;
    f4.bright = g4.bright = param->unk18;
    f4.unk1C = g4.scale = 1.0f;
    f4.alpha = g4.alpha = param->unk1C;
    f4.x = g4.x = param->unk8 + param->unk10 / 2;
    f4.y = g4.y = param->unkC + param->unk14 / 2;
    f4.prio = g4.prio = param->unk20;
    g4.offX = -param->unk10 / 2;
    g4.offY = -param->unk14 / 2;
    for (; i < 11; typeNo++, i++, id++) {
        switch (D_00531348[typeNo]) {
        case 0:
            f4.primId = id;
            f4.data = (WincmnF4Data *)param->unk38 + f4Count;
            WINCMN_DrawF4(&f4);
            f4Count++;
            break;
        case 1:
            g4.primId = id;
            g4.data = (WincmnG4Data *)param->unk3C + g4Count;
            WINCMN_DrawG4(&g4);
            g4Count++;
            break;
        }
    }
    if (param->unk30 == param->unk2C) {
        prim = B3D_Get2DDrawPrim(param->unk4 + 5);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(param->unk4 + 6);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(param->unk4 + 7);
        prim->unk8 &= ~1;
    } else {
        prim = B3D_Get2DDrawPrim(param->unk4 + 7);
        knobHeight = (s16)((WincmnLinkF4 *)param->unk38)[6].h + 8;
        prim->unk34 = -((u16)((WincmnLinkF4 *)param->unk38)[6].y + -param->unk14 / 2 + (param->unk28 - knobHeight) * param->unk34 / (param->unk30 - param->unk2C));
    }
}

/* from ovl/title/work/t033/WIN_TitleDraw.c */
/* Updates the eight prims of a title window: position (centre of the window), brightness, alpha and priority. */
void WIN_TitleDraw(WinNormalParam *param)
{
    WincmnF4Param f4;
    WincmnG4Param g4;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 g4Count;
    s32 f4Count;

    typeNo = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    id = param->unk4;
    f4.bright = g4.bright = param->unk18;
    f4.unk1C = g4.scale = 1.0f;
    f4.alpha = g4.alpha = param->unk1C;
    f4.x = g4.x = param->unk8 + param->unk10 / 2;
    f4.y = g4.y = param->unkC + param->unk14 / 2;
    f4.prio = g4.prio = param->unk20;
    g4.offX = -param->unk10 / 2;
    g4.offY = -param->unk14 / 2;
    for (; i < 8; typeNo++, i++, id++) {
        switch (D_00531358[typeNo]) {
        case 0:
            f4.primId = id;
            f4.data = (WincmnF4Data *)param->unk38 + f4Count;
            WINCMN_DrawF4(&f4);
            f4Count++;
            break;
        case 1:
            g4.primId = id;
            g4.data = (WincmnG4Data *)param->unk3C + g4Count;
            WINCMN_DrawG4(&g4);
            g4Count++;
            break;
        }
    }
}

/* from ovl/title/work/t033/WIN_ScrollDraw.c */
/* Updates the eight prims of a window with scroll bar and places (or hides) the scroll bar knob. */
void WIN_ScrollDraw(WinNormalParam *param)
{
    WincmnF4Param f4;
    WincmnG4Param g4;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 g4Count;
    s32 f4Count;
    B3d2DDrawPrim *prim;
    s32 knobHeight;

    typeNo = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    id = param->unk4;
    f4.bright = g4.bright = param->unk18;
    f4.unk1C = g4.scale = 1.0f;
    f4.alpha = g4.alpha = param->unk1C;
    f4.x = g4.x = param->unk8 + param->unk10 / 2;
    f4.y = g4.y = param->unkC + param->unk14 / 2;
    f4.prio = g4.prio = param->unk20;
    g4.offX = -param->unk10 / 2;
    g4.offY = -param->unk14 / 2;
    for (; i < 8; typeNo++, i++, id++) {
        switch (D_00531368[typeNo]) {
        case 0:
            f4.primId = id;
            f4.data = (WincmnF4Data *)param->unk38 + f4Count;
            WINCMN_DrawF4(&f4);
            f4Count++;
            break;
        case 1:
            g4.primId = id;
            g4.data = (WincmnG4Data *)param->unk3C + g4Count;
            WINCMN_DrawG4(&g4);
            g4Count++;
            break;
        }
    }
    if (param->unk30 == param->unk2C) {
        prim = B3D_Get2DDrawPrim(param->unk4 + 5);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(param->unk4 + 6);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(param->unk4 + 7);
        prim->unk8 &= ~1;
    } else {
        prim = B3D_Get2DDrawPrim(param->unk4 + 7);
        knobHeight = (s16)((WincmnLinkF4 *)param->unk38)[6].h + 8;
        prim->unk34 = -((u16)((WincmnLinkF4 *)param->unk38)[6].y + -param->unk14 / 2 + (param->unk28 - knobHeight) * param->unk34 / (param->unk30 - param->unk2C));
    }
}

/* from ovl/title/work/t033/WIN_NormalDraw.c */
/* Updates the five prims of a plain window: position (centre of the window), brightness, alpha and priority. */
void WIN_NormalDraw(WinNormalParam *param)
{
    WincmnF4Param f4;
    WincmnG4Param g4;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 g4Count;
    s32 f4Count;

    typeNo = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    id = param->unk4;
    f4.bright = g4.bright = param->unk18;
    f4.unk1C = g4.scale = 1.0f;
    f4.alpha = g4.alpha = param->unk1C;
    f4.x = g4.x = param->unk8 + param->unk10 / 2;
    f4.y = g4.y = param->unkC + param->unk14 / 2;
    f4.prio = g4.prio = param->unk20;
    g4.offX = -param->unk10 / 2;
    g4.offY = -param->unk14 / 2;
    for (; i < 5; typeNo++, i++, id++) {
        switch (D_00531360[typeNo]) {
        case 0:
            f4.primId = id;
            f4.data = (WincmnF4Data *)param->unk38 + f4Count;
            WINCMN_DrawF4(&f4);
            f4Count++;
            break;
        case 1:
            g4.primId = id;
            g4.data = (WincmnG4Data *)param->unk3C + g4Count;
            WINCMN_DrawG4(&g4);
            g4Count++;
            break;
        }
    }
}

/* from ovl/title/work/t033/WIN_TitleScrollDispON_OFF.c */
/* Shows or hides the eleven draw prims of a title window with scroll bar. */
void WIN_TitleScrollDispON_OFF(WinNormalParam *param, s32 on)
{
    s32 id;
    s32 i;
    s32 typeNo;
    B3d2DDrawPrim *prim;

    typeNo = 0;
    i = 0;
    id = param->unk4;
    for (; i < 11; typeNo++, i++, id++) {
        switch (D_00531348[typeNo]) {
        case 0:
            prim = B3D_Get2DDrawPrim(id);
            if (on) {
                prim->unk8 |= 1;
            } else {
                prim->unk8 &= ~1;
            }
            break;
        case 1:
            prim = B3D_Get2DDrawPrim(id);
            if (on) {
                prim->unk8 |= 1;
            } else {
                prim->unk8 &= ~1;
            }
            break;
        }
    }
}

/* from ovl/title/work/t033/WIN_NormalDispON_OFF.c */
/* Shows or hides the five draw prims of a plain window. */
void WIN_NormalDispON_OFF(WinNormalParam *param, s32 on)
{
    s32 id;
    s32 i;
    s32 typeNo;
    B3d2DDrawPrim *prim;

    typeNo = 0;
    i = 0;
    id = param->unk4;
    for (; i < 5; typeNo++, i++, id++) {
        switch (D_00531360[typeNo]) {
        case 0:
            prim = B3D_Get2DDrawPrim(id);
            if (on) {
                prim->unk8 |= 1;
            } else {
                prim->unk8 &= ~1;
            }
            break;
        case 1:
            prim = B3D_Get2DDrawPrim(id);
            if (on) {
                prim->unk8 |= 1;
            } else {
                prim->unk8 &= ~1;
            }
            break;
        }
    }
}

/* from ovl/title/work/t033/WIN_NormalDrawEnd.c */
/* Unlinks the five draw prims of a normal window. */
void WIN_NormalDrawEnd(WinNormalParam *param)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        B3D_UnLink2DDrawPrim(param->unk4 + i);
    }
}

/* from ovl/title/work/t034/func_005290C0.c */
/* Fills the prim definitions of a plain window: gradient background and the four frame edges. */
void func_005290C0(WincmnLinkF4 *frame, WincmnLinkG4 *back, s32 width, s32 height)
{
    back->color[0].r = 0;
    back->color[0].g = 0x13;
    back->color[0].b = 0x2F;
    back->color[0].a = 0xCC;
    back->color[1].r = 0;
    back->color[1].g = 0x13;
    back->color[1].b = 0x2F;
    back->color[1].a = 0xCC;
    back->color[2].r = 0;
    back->color[2].g = 0x1B;
    back->color[2].b = 0x42;
    back->color[2].a = 0xCC;
    back->color[3].r = 0;
    back->color[3].g = 0x1B;
    back->color[3].b = 0x42;
    back->color[3].a = 0xCC;
    back->x = 0;
    back->y = 0;
    back->w = width;
    back->h = height;
    back->unk18 = 0;
    back->unk1A = 0x4904;
    back->unk1C = 1;
    back->unk1D = 3;

    frame->color.r = 0xC;
    frame->color.g = 0x21;
    frame->color.b = 0x59;
    frame->color.a = 0xE6;
    frame->x = 0;
    frame->y = 0;
    frame->w = 2;
    frame->h = height;
    frame->unkC = -1;
    frame->unkE = 0x900;
    frame->unk10 = 1;
    frame->unk11 = 3;
    frame++;

    frame->color.r = 0xC;
    frame->color.g = 0x21;
    frame->color.b = 0x59;
    frame->color.a = 0xE6;
    frame->x = width - 2;
    frame->y = 0;
    frame->w = 2;
    frame->h = height;
    frame->unkC = -1;
    frame->unkE = 0x900;
    frame->unk10 = 1;
    frame->unk11 = 3;
    frame++;

    frame->color.r = 0xC;
    frame->color.g = 0x21;
    frame->color.b = 0x59;
    frame->color.a = 0xE6;
    frame->x = 2;
    frame->y = 0;
    frame->w = width - 4;
    frame->h = 2;
    frame->unkC = -1;
    frame->unkE = 0x900;
    frame->unk10 = 1;
    frame->unk11 = 3;
    frame++;

    frame->color.r = 0xC;
    frame->color.g = 0x21;
    frame->color.b = 0x59;
    frame->color.a = 0xE6;
    frame->x = 2;
    frame->y = height - 2;
    frame->w = width - 4;
    frame->h = 2;
    frame->unkC = -1;
    frame->unkE = 0x900;
    frame->unk10 = 1;
    frame->unk11 = 3;
}

/* from ovl/title/work/t034/func_00529270.c */
/* Fills the prim definitions of a window title bar: the gradient bar and its upper and lower trim. */
void func_00529270(WincmnLinkG4 *bar, s32 width, s32 height)
{
    bar->color[0].r = 0x27;
    bar->color[0].g = 0x44;
    bar->color[0].b = 0xA3;
    bar->color[0].a = 0xFF;
    bar->color[1].r = 0x27;
    bar->color[1].g = 0x44;
    bar->color[1].b = 0xA3;
    bar->color[1].a = 0xFF;
    bar->color[2].r = 0x4A;
    bar->color[2].g = 0x94;
    bar->color[2].b = 0xC6;
    bar->color[2].a = 0xFF;
    bar->color[3].r = 0x4A;
    bar->color[3].g = 0x94;
    bar->color[3].b = 0xC6;
    bar->color[3].a = 0xFF;
    bar->x = 6;
    bar->y = 6;
    bar->w = width - 12;
    bar->h = 0x16;
    bar->unk18 = -1;
    bar->unk1A = 0x4904;
    bar->unk1C = 1;
    bar->unk1D = 3;
    bar++;

    bar->color[0].r = 5;
    bar->color[0].g = 0x3D;
    bar->color[0].b = 0x86;
    bar->color[0].a = 0xFF;
    bar->color[1].r = 5;
    bar->color[1].g = 0x3D;
    bar->color[1].b = 0x86;
    bar->color[1].a = 0xFF;
    bar->color[2].r = 6;
    bar->color[2].g = 0x73;
    bar->color[2].b = 0xC1;
    bar->color[2].a = 0xFF;
    bar->color[3].r = 6;
    bar->color[3].g = 0x73;
    bar->color[3].b = 0xC1;
    bar->color[3].a = 0xFF;
    bar->x = 6;
    bar->y = 8;
    bar->w = width - 12;
    bar->h = 0x12;
    bar->unk18 = -2;
    bar->unk1A = 0x4904;
    bar->unk1C = 1;
    bar->unk1D = 3;
    bar++;

    bar->color[0].r = 5;
    bar->color[0].g = 0x3D;
    bar->color[0].b = 0x86;
    bar->color[0].a = 0xFF;
    bar->color[1].r = 5;
    bar->color[1].g = 0x3D;
    bar->color[1].b = 0x86;
    bar->color[1].a = 0xFF;
    bar->color[2].r = 6;
    bar->color[2].g = 0x73;
    bar->color[2].b = 0xC1;
    bar->color[2].a = 0xFF;
    bar->color[3].r = 6;
    bar->color[3].g = 0x73;
    bar->color[3].b = 0xC1;
    bar->color[3].a = 0xFF;
    bar->x = 6;
    bar->y = height - 10;
    bar->w = width - 12;
    bar->h = 4;
    bar->unk18 = -2;
    bar->unk1A = 0x4904;
    bar->unk1C = 1;
    bar->unk1D = 3;
}

/* from ovl/title/work/t034/func_00529448.c */
/* Fills the prim definitions of a window scroll bar: frame, trough and the thumb sized by shown/total. */
void func_00529448(WincmnLinkF4 *part, s32 y, s32 height, s32 shown, s32 total, s32 width)
{
    part->color.r = 0x82;
    part->color.g = 0x8C;
    part->color.b = 0x91;
    part->color.a = 0xFF;
    part->x = width - 16;
    part->y = y;
    part->w = 12;
    part->h = height;
    part->unkC = -1;
    part->unkE = 0x100;
    part->unk10 = 1;
    part->unk11 = 3;
    part++;

    part->color.r = 5;
    part->color.g = 5;
    part->color.b = 5;
    part->color.a = 0xFF;
    part->x = width - 14;
    part->y = y + 2;
    part->w = 8;
    part->h = height - 4;
    part->unkC = -2;
    part->unkE = 0x900;
    part->unk10 = 1;
    part->unk11 = 3;
    part++;

    part->color.r = 0x82;
    part->color.g = 0x8C;
    part->color.b = 0x91;
    part->color.a = 0xFF;
    part->x = width - 12;
    part->y = y + 4;
    part->w = 4;
    part->h = (height - 8) * shown / total;
    part->unkC = -3;
    part->unkE = 0x900;
    part->unk10 = 1;
    part->unk11 = 3;
}

/* from ovl/title/work/t034/WIN_DrawInit.c */
/* Creates the 2D prims of a window from its part list (flat, gouraud, textured, gouraud textured), on the window's camera. */
void WIN_DrawInit(WinDrawInitParam *param)
{
    s32 oldCamera;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 gt4Count;
    s32 ft4Count;
    s32 g4Count;
    s32 f4Count;
    WincmnLinkFT4 *ft4;
    WincmnLinkGT4 *gt4;

    typeNo = 0;
    gt4Count = 0;
    ft4Count = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    oldCamera = win_camH;
    win_camH = param->unk0;
    id = param->unk4;
    for (; i < param->unk10; i++, typeNo++, id++) {
        switch (param->unk14[typeNo]) {
        case 0:
            WINCMN_drawLinkF4((WincmnLinkF4 *)param->unk1C + f4Count, id, -param->unk8 / 2, -param->unkC / 2);
            f4Count++;
            break;
        case 1:
            WINCMN_drawLinkG4((WincmnLinkG4 *)param->unk20 + g4Count, id);
            g4Count++;
            break;
        case 2:
            ft4 = (WincmnLinkFT4 *)param->unk24 + ft4Count;
            WINCMN_drawLinkFT4((WincmnTexRect *)param->unk18 + ft4->unk4, ft4, id, -param->unk8 / 2, -param->unkC / 2);
            ft4Count++;
            break;
        case 3:
            gt4 = (WincmnLinkGT4 *)param->unk28 + gt4Count;
            WINCMN_drawLinkGT4((WincmnTexRect *)param->unk18 + *(s16 *)&gt4->pad10[0], gt4, id);
            gt4Count++;
            break;
        }
    }
    win_camH = oldCamera;
}

/* from ovl/title/work/t034/WIN_Draw.c */
/* Updates the 2D prims of a window from its part list: position (centre of the window), brightness, alpha and priority. */
void WIN_Draw(WinDrawParam *param)
{
    WincmnF4Param f4;
    WincmnG4Param g4;
    WincmnFT4Param ft4;
    WincmnGT4Param gt4;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 gt4Count;
    s32 ft4Count;
    s32 g4Count;
    s32 f4Count;

    typeNo = 0;
    gt4Count = 0;
    ft4Count = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    f4.unk1C = ft4.unk1C = g4.scale = gt4.scale = 1.0f;
    f4.bright = ft4.bright = g4.bright = gt4.bright = param->unk18;
    f4.alpha = ft4.alpha = g4.alpha = gt4.alpha = param->unk1C;
    f4.prio = ft4.prio = g4.prio = gt4.prio = param->unk20;
    f4.x = ft4.x = g4.x = gt4.x = param->unk8 + param->unk10 / 2;
    f4.y = ft4.y = g4.y = gt4.y = param->unkC + param->unk14 / 2;
    g4.offX = gt4.offX = -param->unk10 / 2;
    g4.offY = gt4.offY = -param->unk14 / 2;
    id = param->unk0;
    for (; i < param->unk4; i++, typeNo++, id++) {
        switch (param->unk38[typeNo]) {
        case 0:
            f4.primId = id;
            f4.data = (WincmnF4Data *)param->unk24 + f4Count;
            WINCMN_DrawF4(&f4);
            f4Count++;
            break;
        case 1:
            g4.primId = id;
            g4.data = (WincmnG4Data *)param->unk28 + g4Count;
            WINCMN_DrawG4(&g4);
            g4Count++;
            break;
        case 2:
            ft4.primId = id;
            ft4.data = (WincmnFT4Data *)param->unk2C + ft4Count;
            WINCMN_DrawFT4(&ft4);
            ft4Count++;
            break;
        case 3:
            gt4.primId = id;
            gt4.data = (WincmnGT4Data *)param->unk30 + gt4Count;
            gt4.tex = (WincmnGT4Tex *)param->unk34 + gt4.data->texNo;
            WINCMN_DrawGT4(&gt4);
            gt4Count++;
            break;
        }
    }
}

/* from ovl/title/work/t035/WIN_PadNyuryoku1.c */
/* Pad input of a one-column scrolling menu: moves the cursor/scroll position (up/down, page keys), plays the move sound and returns the pressed button code (-1 = none). */
s32 WIN_PadNyuryoku1(WinPadWork *pad)
{
    s32 ret;
    s32 maxScroll;

    ret = -1;
    if (sys_padRepeat[0] & 0x1000) {
        if (pad->cursor == 1) {
            if (pad->unk6 == 0) {
                pad->cursor--;
            } else {
                pad->unk6--;
            }
        } else if (pad->cursor == 0) {
            if (pad->unk6 == 0) {
                if (sys_padTrig[0] & 0x1000) {
                    pad->cursor = pad->unk0 - 1;
                    pad->unk6 = pad->unk2 - pad->unk0;
                    if (pad->unk6 < 0) {
                        pad->unk6 = 0;
                    }
                }
            } else {
                pad->unk6--;
            }
        } else {
            pad->cursor--;
        }
    } else if (sys_padRepeat[0] & 0x4000) {
        if (pad->unk0 - 2 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll != pad->unk6) {
                pad->unk6++;
            } else {
                pad->cursor++;
            }
        } else if (pad->unk0 - 1 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll == pad->unk6) {
                if (sys_padTrig[0] & 0x4000) {
                    pad->cursor = 0;
                    pad->unk6 = 0;
                }
            } else {
                pad->unk6++;
            }
        } else {
            pad->cursor++;
        }
    } else if (sys_padTrig[0] & 1) {
        if (pad->unk2 >= pad->unk0) {
            if (pad->unk6 == 0) {
                pad->cursor = 0;
            } else {
                pad->unk6 -= pad->unk0;
                if (pad->unk6 < 0) {
                    pad->unk6 = 0;
                }
            }
        }
    } else if (sys_padTrig[0] & 2) {
        if (pad->unk2 >= pad->unk0) {
            if (pad->unk6 == pad->unk2 - pad->unk0) {
                pad->cursor = pad->unk0 - 1;
            } else {
                pad->unk6 += pad->unk0;
                if (pad->unk6 > pad->unk2 - pad->unk0) {
                    pad->unk6 = pad->unk2 - pad->unk0;
                }
            }
        }
    }
    if (sys_padTrig[0] & 0x20) {
        ret = 2;
    } else if (sys_padTrig[0] & 0x40) {
        ret = 1;
    } else if (sys_padTrig[0] & 0x10) {
        ret = 3;
    } else if (sys_padTrig[0] & 8) {
        ret = 6;
    } else if (sys_padTrig[0] & 4) {
        ret = 5;
    } else if (sys_padTrig[0] & 2) {
        ret = 8;
    } else if (sys_padTrig[0] & 1) {
        ret = 7;
    }
    if (pad->unk8 != pad->cursor || pad->unk4 != pad->unk6) {
        SNDDRV_StartSound(0xFC);
    }
    pad->unk8 = pad->cursor;
    pad->unk4 = pad->unk6;
    return ret;
}

/* from ovl/title/work/t035/WIN_PadNyuryoku2.c */
/* Pad input of a two-column scrolling menu: moves the cursor/scroll position (d-pad, page keys), plays the move sound and returns the pressed button code (-1 = none). */
s32 WIN_PadNyuryoku2(WinPadWork *pad)
{
    s32 ret;
    s32 maxScroll;
    s32 lastPage;

    ret = -1;
    if (sys_padRepeat[0] & 0x1000) {
        if (pad->cursor == 2 || pad->cursor == 3) {
            if (pad->unk6 == 0) {
                pad->cursor -= 2;
            } else {
                pad->unk6 -= 2;
            }
        } else if (pad->cursor < 2) {
            if (pad->unk6 == 0) {
                if (sys_padTrig[0] & 0x1000) {
                    pad->unk6 = (pad->unk2 - pad->unk0) * 2;
                    if (pad->unk6 < 0) {
                        pad->unk6 = 0;
                    }
                    pad->cursor = (pad->cursor + pad->unk0 * 2 - 2) % (pad->unk0 * 2);
                }
            } else {
                pad->unk6 -= 2;
            }
        } else {
            pad->cursor -= 2;
        }
    } else if (sys_padRepeat[0] & 0x4000) {
        if ((pad->unk0 - 2) * 2 == pad->cursor || (pad->unk0 - 2) * 2 + 1 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll * 2 == pad->unk6) {
                pad->cursor += 2;
            } else {
                pad->unk6 += 2;
            }
        } else if ((pad->unk0 - 1) * 2 == pad->cursor || (pad->unk0 - 1) * 2 + 1 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll * 2 == pad->unk6) {
                if (sys_padTrig[0] & 0x4000) {
                    pad->unk6 = 0;
                    pad->cursor &= 1;
                }
            } else {
                pad->unk6 += 2;
            }
        } else {
            pad->cursor += 2;
        }
    } else if (sys_padRepeat[0] & 0x8000) {
        if (pad->cursor == 0) {
            if (pad->unk6 == 0) {
                if (sys_padTrig[0] & 0x8000) {
                    pad->unk6 = (pad->unk2 - pad->unk0) * 2;
                    if (pad->unk6 < 0) {
                        pad->unk6 = 0;
                    }
                    pad->cursor = pad->unk0 * 2 - 1;
                }
            } else {
                pad->cursor = 1;
                pad->unk6 -= 2;
            }
        } else if (pad->cursor == 2) {
            if (pad->unk6 != 0) {
                pad->unk6 -= 2;
                pad->cursor++;
            } else {
                pad->cursor--;
            }
        } else {
            pad->cursor--;
        }
    } else if (sys_padRepeat[0] & 0x2000) {
        if (pad->unk0 * 2 - 1 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll * 2 == pad->unk6) {
                if (sys_padTrig[0] & 0x2000) {
                    pad->unk6 = 0;
                    pad->cursor = 0;
                }
            } else {
                pad->unk6 += 2;
                pad->cursor--;
            }
        } else if (pad->unk0 * 2 - 3 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll * 2 != pad->unk6) {
                pad->unk6 += 2;
                pad->cursor--;
            } else {
                pad->cursor++;
            }
        } else {
            pad->cursor++;
        }
    } else if (sys_padTrig[0] & 1) {
        if (pad->unk2 >= pad->unk0) {
            if (pad->unk6 == 0) {
                pad->cursor = 0;
            } else {
                pad->unk6 -= pad->unk0 * 2;
                if (pad->unk6 < 0) {
                    pad->unk6 = 0;
                }
            }
        }
    } else if (sys_padTrig[0] & 2) {
        if (pad->unk2 >= pad->unk0) {
            lastPage = (pad->unk2 - pad->unk0) * 2;
            if (pad->unk6 == lastPage) {
                pad->cursor = pad->unk0 * 2 - 1;
            } else {
                pad->unk6 += pad->unk0 * 2;
                if (pad->unk6 > lastPage) {
                    pad->unk6 = lastPage;
                }
            }
        }
    } else if (sys_padTrig[0] & 0x20) {
        ret = 2;
    } else if (sys_padTrig[0] & 0x40) {
        ret = 1;
    } else if (sys_padTrig[0] & 0x10) {
        ret = 3;
    } else if (sys_padTrig[0] & 8) {
        ret = 6;
    } else if (sys_padTrig[0] & 4) {
        ret = 5;
    } else if (sys_padTrig[0] & 2) {
        ret = 8;
    } else if (sys_padTrig[0] & 1) {
        ret = 7;
    }
    if (pad->unk8 != pad->cursor || pad->unk4 != pad->unk6) {
        SNDDRV_StartSound(0xFC);
    }
    pad->unk8 = pad->cursor;
    pad->unk4 = pad->unk6;
    return ret;
}

/* from ovl/title/work/t036/WIN_DrawCursor1.c */
/* Places the list cursor bar on the selected line and pulses its corner colours with the 64-frame cursor animation. */
void WIN_DrawCursor1(WinCursorParam *param)
{
    WinG4Def *def = (WinG4Def *)param->unk24;
    u8 alpha = param->alpha;
    s32 top = param->y + def->y + param->cursor * param->lineHeight;
    B3d2DDrawQuad *quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(param->prim);

    quad->y[1] = quad->y[0] = top;
    quad->y[3] = quad->y[2] = top + def->h;
    if (param->anim < 32) {
        quad->colors[0].r = def->colors[0].r * param->anim / 32 * alpha / 255;
        quad->colors[1].r = def->colors[3].r * param->anim / 32 * alpha / 255;
        quad->colors[2].r = def->colors[2].r * param->anim / 32 * alpha / 255;
        quad->colors[3].r = def->colors[1].r * param->anim / 32 * alpha / 255;
        quad->colors[0].g = def->colors[0].g * param->anim / 32 * alpha / 255;
        quad->colors[1].g = def->colors[3].g * param->anim / 32 * alpha / 255;
        quad->colors[2].g = def->colors[2].g * param->anim / 32 * alpha / 255;
        quad->colors[3].g = def->colors[1].g * param->anim / 32 * alpha / 255;
        quad->colors[0].b = def->colors[0].b * param->anim / 32 * alpha / 255;
        quad->colors[1].b = def->colors[3].b * param->anim / 32 * alpha / 255;
        quad->colors[2].b = def->colors[2].b * param->anim / 32 * alpha / 255;
        quad->colors[3].b = def->colors[1].b * param->anim / 32 * alpha / 255;
    } else {
        quad->colors[0].r = def->colors[0].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].r = def->colors[3].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].r = def->colors[2].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].r = def->colors[1].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[0].g = def->colors[0].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].g = def->colors[3].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].g = def->colors[2].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].g = def->colors[1].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[0].b = def->colors[0].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].b = def->colors[3].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].b = def->colors[2].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].b = def->colors[1].b * (64 - param->anim) / 32 * alpha / 255;
    }
}

/* from ovl/title/work/t037/WIN_DrawCursor2.c */
/* Places the cursor of a two-column list on the selected cell and pulses its corner colours with the 64-frame cursor animation. */
void WIN_DrawCursor2(WinCursorParam *param)
{
    WinG4Def *def = (WinG4Def *)param->unk24;
    s32 left = param->x + def->x + (param->cursor & 1) * (def->w + 8);
    s32 top = param->y + def->y + param->cursor / 2 * param->lineHeight;
    u8 alpha = param->alpha;
    B3d2DDrawQuad *quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(param->prim);

    quad->x[0] = left;
    quad->y[0] = top;
    quad->x[1] = left + def->w;
    quad->y[1] = top;
    quad->x[2] = quad->x[1];
    quad->y[2] = top + def->h;
    quad->x[3] = left;
    quad->y[3] = quad->y[2];
    if (param->anim < 32) {
        quad->colors[0].r = def->colors[0].r * param->anim / 32 * alpha / 255;
        quad->colors[1].r = def->colors[3].r * param->anim / 32 * alpha / 255;
        quad->colors[2].r = def->colors[2].r * param->anim / 32 * alpha / 255;
        quad->colors[3].r = def->colors[1].r * param->anim / 32 * alpha / 255;
        quad->colors[0].g = def->colors[0].g * param->anim / 32 * alpha / 255;
        quad->colors[1].g = def->colors[3].g * param->anim / 32 * alpha / 255;
        quad->colors[2].g = def->colors[2].g * param->anim / 32 * alpha / 255;
        quad->colors[3].g = def->colors[1].g * param->anim / 32 * alpha / 255;
        quad->colors[0].b = def->colors[0].b * param->anim / 32 * alpha / 255;
        quad->colors[1].b = def->colors[3].b * param->anim / 32 * alpha / 255;
        quad->colors[2].b = def->colors[2].b * param->anim / 32 * alpha / 255;
        quad->colors[3].b = def->colors[1].b * param->anim / 32 * alpha / 255;
    } else {
        quad->colors[0].r = def->colors[0].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].r = def->colors[3].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].r = def->colors[2].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].r = def->colors[1].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[0].g = def->colors[0].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].g = def->colors[3].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].g = def->colors[2].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].g = def->colors[1].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[0].b = def->colors[0].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].b = def->colors[3].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].b = def->colors[2].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].b = def->colors[1].b * (64 - param->anim) / 32 * alpha / 255;
    }
}

/* from ovl/title/work/t038/WIN_CursorAnim.c */
/* Fades the cursor quad's four corner colours in and out over a 64-frame cycle, scaled by alpha. */
void WIN_CursorAnim(s32 primId, B3dRGBA *colors, s32 frame, s32 alpha)
{
    WinQuadPrim *quad = (WinQuadPrim *)B3D_Get2DDrawPrim(primId);

    if (frame < 0x20) {
        quad->color[0].r = colors[0].r * frame / 32 * alpha / 255;
        quad->color[1].r = colors[3].r * frame / 32 * alpha / 255;
        quad->color[2].r = colors[2].r * frame / 32 * alpha / 255;
        quad->color[3].r = colors[1].r * frame / 32 * alpha / 255;
        quad->color[0].g = colors[0].g * frame / 32 * alpha / 255;
        quad->color[1].g = colors[3].g * frame / 32 * alpha / 255;
        quad->color[2].g = colors[2].g * frame / 32 * alpha / 255;
        quad->color[3].g = colors[1].g * frame / 32 * alpha / 255;
        quad->color[0].b = colors[0].b * frame / 32 * alpha / 255;
        quad->color[1].b = colors[3].b * frame / 32 * alpha / 255;
        quad->color[2].b = colors[2].b * frame / 32 * alpha / 255;
        quad->color[3].b = colors[1].b * frame / 32 * alpha / 255;
    } else {
        quad->color[0].r = colors[0].r * (0x40 - frame) / 32 * alpha / 255;
        quad->color[1].r = colors[3].r * (0x40 - frame) / 32 * alpha / 255;
        quad->color[2].r = colors[2].r * (0x40 - frame) / 32 * alpha / 255;
        quad->color[3].r = colors[1].r * (0x40 - frame) / 32 * alpha / 255;
        quad->color[0].g = colors[0].g * (0x40 - frame) / 32 * alpha / 255;
        quad->color[1].g = colors[3].g * (0x40 - frame) / 32 * alpha / 255;
        quad->color[2].g = colors[2].g * (0x40 - frame) / 32 * alpha / 255;
        quad->color[3].g = colors[1].g * (0x40 - frame) / 32 * alpha / 255;
        quad->color[0].b = colors[0].b * (0x40 - frame) / 32 * alpha / 255;
        quad->color[1].b = colors[3].b * (0x40 - frame) / 32 * alpha / 255;
        quad->color[2].b = colors[2].b * (0x40 - frame) / 32 * alpha / 255;
        quad->color[3].b = colors[1].b * (0x40 - frame) / 32 * alpha / 255;
    }
}

/* from ovl/title/work/t038/YESNOMESW_Init.c */
/* Initialises the yes/no message window (the shared confirmation window). */
void YESNOMESW_Init(void)
{
    SUBGAMEN_KakuninWinInit();
}

/* from ovl/title/work/t038/YESNOMESW_Open.c */
/* Opens the yes/no window for a message; messages 0x23 and 0x24 have their own pair of answers. */
void YESNOMESW_Open(s32 msgNo, s32 *msg)
{
    KakuninWinParam param;
    s32 choice;

    if (msgNo == 0x23) {
        choice = 0;
        *(s32 *)&param.type = 0;
    } else if (msgNo == 0x24) {
        choice = 2;
        *(s32 *)&param.type = 0;
    } else {
        choice = 4;
        *(s32 *)&param.type = 1;
    }
    param.unk0 = kakuninMsgStr[msgNo];
    param.choice[0] = D_00531370[choice];
    param.choice[1] = D_00531370[choice + 1];
    param.choiceCount = 2;
    param.msg32 = msg;
    param.msg16 = NULL;
    SUBGAMEN_KakuninWinOpen(&param);
}

/* from ovl/title/work/t038/YESNOMESW_Close.c */
/* Closes the yes/no message window. */
void YESNOMESW_Close(void)
{
    SUBGAMEN_KakuninWinClose();
}

/* from ovl/title/work/t038/YESNOMESW_GetInfo.c */
/* Gets the yes/no window's result; "no" picked in a type 1 window is reported as 2. */
void YESNOMESW_GetInfo(s32 *result)
{
    KakuninWinInfo info;

    SUBGAMEN_KakuninWinGetInfo(&info);
    if (info.result == 1 && info.type == 1) {
        info.result = 2;
    }
    *result = info.result;
}

/* from ovl/title/work/t038/YESNOMESW_IsEnd.c */
/* Returns 1 when the yes/no message window has finished closing. */
s32 YESNOMESW_IsEnd(void)
{
    return SUBGAMEN_KakuninWinIsEnd();
}

/* from ovl/title/work/t038/YESNOMESW_Reset.c */
/* Removes the yes/no message window at once. */
void YESNOMESW_Reset(void)
{
    SUBGAMEN_KakuninWinReset();
}

/* from ovl/title/work/t038/AUTOSOBI_WinOpen.c */
/* Opens the auto-equip window: a confirmation window with three choices. */
void AUTOSOBI_WinOpen(void)
{
    KakuninWinParam param;

    param.unk0 = D_0052ED8C;
    param.choice[0] = D_00531390[0];
    param.choice[1] = D_00531390[1];
    param.choice[2] = D_00531390[2];
    param.choiceCount = 3;
    param.msg16 = NULL;
    param.msg32 = NULL;
    *(s32 *)&param.type = 0;
    SUBGAMEN_KakuninWinOpen(&param);
}

/* from ovl/title/work/t038/AUTOSOBI_WinClose.c */
/* Closes the auto-equip choice window. */
void AUTOSOBI_WinClose(void)
{
    SUBGAMEN_KakuninWinClose();
}

/* from ovl/title/work/t038/AUTOSOBI_WinGetInfo.c */
/* Gets the auto-equip window's result and type; result 1 in a type 2 window is reported as 2. */
void AUTOSOBI_WinGetInfo(KakuninWinInfo *out)
{
    KakuninWinInfo info;

    SUBGAMEN_KakuninWinGetInfo(&info);
    if (info.result == 1 && info.type == 2) {
        info.result = 2;
    }
    out->result = info.result;
    out->type = info.type;
}

/* from ovl/title/work/t039/AUTOSOBI_WinIsEnd.c */
/* Returns 1 when the auto-play confirmation window has closed. */
s32 AUTOSOBI_WinIsEnd(void)
{
    return SUBGAMEN_KakuninWinIsEnd();
}

/* from ovl/title/work/t039/AUTOSOBI_WinReset.c */
/* Resets the auto-play confirmation window. */
void AUTOSOBI_WinReset(void)
{
    SUBGAMEN_KakuninWinReset();
}

/* from ovl/title/work/t039/TITLE_StartTitle.c */
/* Starts the title screen task in the given mode and forbids soft reset while it sets up. */
void TITLE_StartTitle(u8 mode)
{
    Task *task;
    TitleMainWork *work;

    task = SYS_RgstTask(func_0052B3F0, sizeof(TitleMainWork), 0xFF);
    D_00545EB0 = task;
    work = (TitleMainWork *)task->state;
    work->mode = mode;
    work->step = 0;
    work->unkC = 0;
    work->unk10 = 0;
    work->unk25 = 0;
    SYS_SetValResetKyokaFlag(0);
}

/* from ovl/title/work/t039/TITLE_TitleIsEnd.c */
/* Returns 1 once the title screen task is gone, allowing soft reset again. */
s32 TITLE_TitleIsEnd(void)
{
    if (D_00545EB0 == NULL) {
        SYS_SetValResetKyokaFlag(1);
        return 1;
    }
    return 0;
}

/* from ovl/title/work/t040/func_0052B3F0.c */
/* Title screen main task: logos, title menu (load game / new game), attract movie, name entry and opening movie. */
void func_0052B3F0(Task *task)
{
    TitleMainWork *work = (TitleMainWork *)task->state;
    B3dV3d sup;
    B3dV3d inf;
    TitleMovieParam param;
    B3dCamera *camera;
    B3dV3d *pos;
    s32 result;
    u16 repeat;

    switch (work->step) {
    case 0:
        sup.x = sup.y = sup.z = 500.0f;
        inf.x = inf.y = inf.z = -500.0f;
        B3D_MakeSceneSpace(&sup, &inf, 0);
        B3D_CreateCamera(3);
        camera = B3D_GetCamera(3);
        camera->unk11 = 0;
        camera->unk12 = -1;
        camera->unk4C = 0;
        camera->unk4D = 0;
        camera->unk4E = 0;
        camera->unk4F = 0;
        camera->unk18 = 0;
        camera->unk1C = 0;
        camera->unk34 = 1.0f;
        camera->unk38 = 1000.0f;
        camera->unk20 |= 7;
        camera->unk3C = tan(20.0f * 3.1415927f / 180.0f * 0.5f);
        camera->unk40 = camera->unk3C / 1.3333334f;
        camera->unk22 = -1;
        B3D_QuatConvertToMatrix(camera->matrix, 0.0f, -1.0f, 0.0f, 0.0f);
        pos = &camera->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 12.0f;
        work->step = 1;
    case 1:
        work->readId = _DISC_RegistReadFile(0x6498, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->step = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk((s8)work->readId) == 1) {
            func_0052BF20();
            if ((s8)work->mode != 0) {
                SND_SetEffect(8);
                SNDDRV_StartSound(0x29);
                func_0052C950(0x5E8, 1);
                func_0052C950(0x5E9, 1);
                func_0052C950(0x5EA, 1);
                work->unkC = 0;
                func_0052CA50(1);
                work->step = 10;
            } else {
                MCK_StartMcCheck();
                work->step = 3;
            }
        }
        break;
    case 3:
        if (MCK_McCheckIsEnd() == 1) {
            func_0052CA50(1);
            func_0052C950(0x5E5, 1);
            work->nextStep = 4;
            work->unkC = 0;
            work->step = 0x17;
        }
        break;
    case 4:
        work->unkC++;
        if (work->unkC >= 60 || (sys_padTrig[0] & 0x800)) {
            func_0052CA50(0);
            work->step = 5;
        }
        break;
    case 5:
        if (func_0052CBF8() == 1) {
            func_0052C950(0x5E5, 0);
            func_0052C950(0x5E6, 1);
            func_0052CA50(1);
            work->nextStep = 6;
            work->unkC = 0;
            work->step = 0x17;
        }
        break;
    case 6:
        work->unkC++;
        if (work->unkC >= 30 || (sys_padTrig[0] & 0x800)) {
            func_0052CA50(0);
            work->step = 7;
        }
        break;
    case 7:
        if (func_0052CBF8() == 1) {
            func_0052C950(0x5E6, 0);
            func_0052C950(0x5E7, 1);
            func_0052CA50(1);
            work->nextStep = 8;
            work->unkC = 0;
            work->step = 0x17;
        }
        break;
    case 8:
        work->unkC++;
        if (work->unkC >= 30 || (sys_padTrig[0] & 0x800)) {
            func_0052CA50(0);
            work->step = 9;
        }
        break;
    case 9:
        if (func_0052CBF8() == 1) {
            func_0052C950(0x5E7, 0);
            SND_SetEffect(8);
            SNDDRV_StartSound(0x29);
            func_0052C950(0x5E8, 1);
            func_0052C950(0x5E9, 1);
            func_0052C950(0x5EA, 1);
            work->unkC = 0;
            func_0052CA50(1);
            work->step = 10;
        }
        break;
    case 10:
        if (func_0052CBF8() != 1) {
            break;
        }
        work->step = 11;
    case 11:
        if (sys_padTrig[0] & 0x9FF) {
            SNDDRV_StartSound(0xFD);
            func_0052C950(0x5E9, 0);
            func_0052C950(0x5EA, 0);
            func_0052C950(0x5EB, 1);
            func_0052C950(0x5EC, 1);
            func_0052C950(0x5ED, 1);
            func_0052C950(0x5F2, 1);
            work->step = 0x10;
        } else {
            work->unkC++;
            if (work->unkC >= 530) {
                func_0052CA50(0);
                work->step = 12;
            }
        }
        break;
    case 12:
        result = func_0052CBF8();
        if (result == 1) {
            FIFO_Reset();
            SNDDRV_StopSound(0x29);
            func_0052C950(0x5E8, 0);
            func_0052C950(0x5E9, 0);
            func_0052C950(0x5EA, 0);
            param.x = 0.0f;
            param.y = 0.0f;
            param.z = 0.0f;
            param.width = 0x200;
            param.height = 0x1C0;
            param.format = 0;
            param.bitrate = result;
            param.blend = 0;
            param.unk1C = 0;
            param.unk20 = 0;
            param.unk24 = 0;
            work->movieNo = MOVIE_PlayStart(0x6499, 0, 0, (MovieParam *)&param);
            work->step = 13;
        }
        break;
    case 13:
        if (MOVIE_GetStat(work->movieNo) == 3 || MOVIE_GetStat(work->movieNo) == 4) {
            work->unkC = 0;
            work->step = 15;
        }
        if (sys_padTrig[0] & 0x800) {
            MOVIE_Stop(work->movieNo);
            work->step = 14;
        }
        break;
    case 14:
        if (MOVIE_GetStat(work->movieNo) == 3 || MOVIE_GetStat(work->movieNo) == 4 || MOVIE_GetStat(work->movieNo) == 0) {
            work->unkC = 0;
            work->step = 15;
        }
        break;
    case 15:
        work->unkC++;
        if (work->unkC >= 30) {
            SND_SetEffect(8);
            SNDDRV_StartSound(0x29);
            func_0052C950(0x5E8, 1);
            func_0052C950(0x5E9, 1);
            func_0052C950(0x5EA, 1);
            work->unkC = 0;
            func_0052CA50(1);
            work->step = 10;
        }
        break;
    case 16:
        repeat = sys_padRepeat[0];
        if (repeat & 0x1000) {
            if (work->unk10 == 0) {
                if (sys_padTrig[0] & 0x1000) {
                    work->unk10 = 1;
                    SNDDRV_StartSound(0xFC);
                }
            } else {
                work->unk10--;
                SNDDRV_StartSound(0xFC);
            }
        } else if (repeat & 0x4000) {
            if (work->unk10 == 1) {
                if (sys_padTrig[0] & 0x4000) {
                    work->unk10 = 0;
                    SNDDRV_StartSound(0xFC);
                }
            } else {
                work->unk10++;
                SNDDRV_StartSound(0xFC);
            }
        }
        if (work->unk10 == 0) {
            func_0052C950(0x5EE, 0);
            func_0052C950(0x5EF, 0);
            func_0052C950(0x5F0, 0);
            func_0052C950(0x5F1, 0);
            func_0052C950(0x5EB, 1);
            func_0052C950(0x5EC, 1);
            func_0052C950(0x5ED, 1);
            func_0052C950(0x5F2, 1);
        } else {
            func_0052C950(0x5EB, 0);
            func_0052C950(0x5EC, 0);
            func_0052C950(0x5ED, 0);
            func_0052C950(0x5F2, 0);
            func_0052C950(0x5EE, 1);
            func_0052C950(0x5EF, 1);
            func_0052C950(0x5F0, 1);
            func_0052C950(0x5F1, 1);
        }
        if (sys_padTrig[0] & 0x40) {
            SNDDRV_StartSound(0xFD);
            func_0052CA50(0);
            work->step = 17;
        }
        break;
    case 17:
        if (func_0052CBF8() == 1) {
            func_0052C950(0x5E8, 0);
            func_0052C950(0x5E9, 0);
            func_0052C950(0x5EA, 0);
            func_0052C950(0x5EB, 0);
            func_0052C950(0x5EC, 0);
            func_0052C950(0x5ED, 0);
            func_0052C950(0x5EE, 0);
            func_0052C950(0x5EF, 0);
            func_0052C950(0x5F0, 0);
            func_0052C950(0x5F1, 0);
            func_0052C950(0x5F2, 0);
            if (work->unk10 == 0) {
                SL_StartGameDataLoad();
                SL_GameDataLoadPadOn();
                work->step = 18;
            } else {
                INPUTCHARANAME_Start(0);
                work->step = 19;
            }
        }
        break;
    case 18:
        result = SL_GetGameDataLoadStat();
        if (result == 1) {
            SNDDRV_StopSound(0x29);
            SL_EndGameDataLoad();
            DISC_SetChannel(*((u8 *)GAME_SYS_WORK + 0x2578));
            work->step = 24;
        } else if (result == 2) {
            SL_EndGameDataLoad();
            SYS_SetValResetKyokaFlag(0);
            func_0052C950(0x5E8, 1);
            func_0052C950(0x5EB, 1);
            func_0052C950(0x5EC, 1);
            func_0052C950(0x5ED, 1);
            func_0052C950(0x5F2, 1);
            func_0052CA50(1);
            work->nextStep = 16;
            work->step = 0x17;
        }
        break;
    case 19:
        result = INPUTCHARANAME_IsEnd();
        if (result == 1) {
            SNDDRV_StopSound(0x29);
            work->unk25 = result;
            work->step = 20;
        } else if (result == 2) {
            func_0052C950(0x5E8, 1);
            func_0052C950(0x5EE, 1);
            func_0052C950(0x5EF, 1);
            func_0052C950(0x5F0, 1);
            func_0052C950(0x5F1, 1);
            func_0052CA50(1);
            work->nextStep = 16;
            work->step = 0x17;
        }
        break;
    case 20:
        param.x = 0.0f;
        param.y = 0.0f;
        param.z = 0.0f;
        param.width = 0x200;
        param.height = 0x1C0;
        param.format = 0;
        param.bitrate = 1;
        param.blend = 0;
        param.unk1C = 0;
        param.unk20 = 0;
        param.unk24 = 0;
        work->movieNo = MOVIE_PlayStart(0x6499, 0, 0, (MovieParam *)&param);
        work->step = 21;
        break;
    case 21:
        if (MOVIE_GetStat(work->movieNo) == 3 || MOVIE_GetStat(work->movieNo) == 4) {
            if ((s8)work->unk25 == 1) {
                GameSysWork *sys;

                TITLE_EVT_SET_HENSU(6, 0);
                TITLE_EVT_SET_HENSU(0x16, 0);
                sys = GAME_SYS_WORK;
                sys->unk25AE = 4;
                *(s16 *)((u8 *)sys + 0x257A) = 0x2D2;
                *(s16 *)((u8 *)sys + 0x2870) = -2;
            }
            work->step = 24;
        }
        if (sys_padTrig[0] & 0x800) {
            MOVIE_Stop(work->movieNo);
            work->step = 22;
        }
        break;
    case 22:
        if (MOVIE_GetStat(work->movieNo) == 3 || MOVIE_GetStat(work->movieNo) == 4 || MOVIE_GetStat(work->movieNo) == 0) {
            if ((s8)work->unk25 == 1) {
                GameSysWork *sys;

                TITLE_EVT_SET_HENSU(6, 0);
                TITLE_EVT_SET_HENSU(0x16, 0);
                sys = GAME_SYS_WORK;
                sys->unk25AE = 4;
                *(s16 *)((u8 *)sys + 0x257A) = 0x2D2;
                *(s16 *)((u8 *)sys + 0x2870) = -2;
            }
            work->step = 24;
        }
        break;
    case 23:
        if (func_0052CBF8() == 1) {
            work->step = work->nextStep;
        }
        break;
    case 24:
        B3D_DelScene(0);
        B3D_DelCamera(3);
        func_0052C860();
        SYS_DelTask(task);
        D_00545EB0 = NULL;
        break;
    case 25:
    case 26:
        break;
    }
}

/* from ovl/title/work/t041/func_0052BF20.c */
/* Sets up the title screen pictures: registers the ten textures of the title file, initializes the 2D primitives that show them and starts the blink task. */
void func_0052BF20(void)
{
    s32 handle;
    void *file;
    B3d2DDrawPrim *prim;
    TitleBlinkWork *work;

    handle = FIFO_GetHandle(DISC_GetFifoId(0x6498));
    FIFO_LockMemory(handle);
    file = FIFO_GetAddress(handle);
    B3D_SetImageTexture(func_0052CC48(file, 0), 1, 0, -1, 0xA5);
    B3D_SetImageTexture(func_0052CC48(file, 1), 1, 0, -1, 0xA6);
    B3D_SetImageTexture(func_0052CC48(file, 2), 1, 0, -1, 0xA7);
    B3D_SetImageTexture(func_0052CC48(file, 3), 1, 0, -1, 0xA8);
    B3D_SetImageTexture(func_0052CC48(file, 4), 1, 0, -1, 0xA9);
    B3D_SetImageTexture(func_0052CC48(file, 5), 1, 0, -1, 0xAA);
    B3D_SetImageTexture(func_0052CC48(file, 6), 1, 0, -1, 0xAB);
    B3D_SetImageTexture(func_0052CC48(file, 7), 1, 0, -1, 0xAC);
    B3D_SetImageTexture(func_0052CC48(file, 8), 1, 0, -1, 0xAD);
    B3D_SetImageTexture(func_0052CC48(file, 9), 1, 0, -1, 0xAE);

    prim = B3D_Get2DDrawPrim(0x5E5);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 10;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unk28 = 0xA5;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x200;
    prim->unk30 = 0x200;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5E5);

    prim = B3D_Get2DDrawPrim(0x5E6);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 10;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unk28 = 0xA6;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x200;
    prim->unk30 = 0x200;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5E6);

    prim = B3D_Get2DDrawPrim(0x5E7);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 10;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unk28 = 0xA7;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x200;
    prim->unk30 = 0x200;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5E7);

    prim = B3D_Get2DDrawPrim(0x5E8);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 5;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unk28 = 0xA8;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x200;
    prim->unk30 = 0x200;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5E8);

    prim = B3D_Get2DDrawPrim(0x5E9);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 6;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unk28 = 0xA9;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x100;
    prim->unk30 = 0x20;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 128.0f;
    prim->y = 280.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5E9);

    prim = B3D_Get2DDrawPrim(0x5EA);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 7;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0x60;
    prim->unk28 = 0xAA;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x100;
    prim->unk30 = 0x20;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 128.0f;
    prim->y = 280.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5EA);

    prim = B3D_Get2DDrawPrim(0x5EB);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 15;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unk28 = 0xAB;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x80;
    prim->unk30 = 0x20;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 192.0f;
    prim->y = 267.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5EB);

    prim = B3D_Get2DDrawPrim(0x5EC);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 20;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unk28 = 0xAC;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x7F;
    prim->unk30 = 0x20;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 184.0f;
    prim->y = 267.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5EC);

    prim = B3D_Get2DDrawPrim(0x5ED);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 20;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unk28 = 0xAD;
    prim->unk2A = 1;
    prim->unk2C = 0;
    prim->unk2E = 0x1F;
    prim->unk30 = 0x20;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 311.0f;
    prim->y = 267.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5ED);

    prim = B3D_Get2DDrawPrim(0x5EE);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 15;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unk28 = 0xAE;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x80;
    prim->unk30 = 0x20;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 192.0f;
    prim->y = 267.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5EE);

    prim = B3D_Get2DDrawPrim(0x5EF);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 15;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unk28 = 0xAB;
    prim->unk2A = 0;
    prim->unk2C = 0x20;
    prim->unk2E = 0x80;
    prim->unk30 = 0x20;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 189.0f;
    prim->y = 312.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5EF);

    prim = B3D_Get2DDrawPrim(0x5F0);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 20;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unk28 = 0xAC;
    prim->unk2A = 0;
    prim->unk2C = 0x20;
    prim->unk2E = 0x7F;
    prim->unk30 = 0x20;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 181.0f;
    prim->y = 312.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5F0);

    prim = B3D_Get2DDrawPrim(0x5F1);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 20;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unk28 = 0xAD;
    prim->unk2A = 1;
    prim->unk2C = 0x20;
    prim->unk2E = 0x1F;
    prim->unk30 = 0x20;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 308.0f;
    prim->y = 312.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5F1);

    prim = B3D_Get2DDrawPrim(0x5F2);
    prim->unk8 = 0xF80;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 15;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unk28 = 0xAE;
    prim->unk2A = 0;
    prim->unk2C = 0x20;
    prim->unk2E = 0x80;
    prim->unk30 = 0x20;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 189.0f;
    prim->y = 312.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5F2);

    D_00545EB8 = SYS_RgstTask(func_0052C998, 6, 0xFF);
    work = (TitleBlinkWork *)D_00545EB8->state;
    work->alpha = 0x60;
    work->dir = 0;
    work->unk4 = 0;
    FIFO_UnLockMemory(handle);
    FIFO_OpenMemory(handle);
}

/* from ovl/title/work/t041/func_0052C860.c */
/* Releases the title screen pictures: deletes the ten textures, unlinks the 2D primitives and stops the blink task. */
void func_0052C860(void)
{
    B3D_DelTexture(0xA5);
    B3D_DelTexture(0xA6);
    B3D_DelTexture(0xA7);
    B3D_DelTexture(0xA8);
    B3D_DelTexture(0xA9);
    B3D_DelTexture(0xAA);
    B3D_DelTexture(0xAB);
    B3D_DelTexture(0xAC);
    B3D_DelTexture(0xAD);
    B3D_DelTexture(0xAE);
    B3D_UnLink2DDrawPrim(0x5E5);
    B3D_UnLink2DDrawPrim(0x5E6);
    B3D_UnLink2DDrawPrim(0x5E7);
    B3D_UnLink2DDrawPrim(0x5E8);
    B3D_UnLink2DDrawPrim(0x5E9);
    B3D_UnLink2DDrawPrim(0x5EA);
    B3D_UnLink2DDrawPrim(0x5EB);
    B3D_UnLink2DDrawPrim(0x5EC);
    B3D_UnLink2DDrawPrim(0x5ED);
    B3D_UnLink2DDrawPrim(0x5EE);
    B3D_UnLink2DDrawPrim(0x5EF);
    B3D_UnLink2DDrawPrim(0x5F0);
    B3D_UnLink2DDrawPrim(0x5F1);
    B3D_UnLink2DDrawPrim(0x5F2);
    SYS_DelTask(D_00545EB8);
    D_00545EB8 = 0;
}

/* from ovl/title/work/t042/func_0052C950.c */
/* Shows or hides a 2D draw prim (bit 0 of its flags). */
void func_0052C950(s32 id, s8 visible)
{
    B3d2DDrawPrim *prim;

    prim = B3D_Get2DDrawPrim(id);
    if (visible == 0) {
        prim->unk8 &= 0xFFFE;
    } else {
        prim->unk8 |= 1;
    }
}

/* from ovl/title/work/t042/func_0052C998.c */
/* Task: pulses the alpha of the five title menu prims between 0x60 and 0xFF. */
void func_0052C998(Task *task)
{
    TitleBlinkWork *work;
    s32 alpha;

    work = (TitleBlinkWork *)task->state;
    if (work->dir == 0) {
        work->alpha += 4;
    } else {
        work->alpha -= 4;
    }
    alpha = work->alpha;
    if (alpha >= 0xFF) {
        if (alpha >= 0x140) {
            work->dir = 1;
        }
        alpha = 0xFF;
    } else if (alpha < 0x61) {
        if (alpha < 0x41) {
            work->dir = 0;
        }
        alpha = 0x60;
    }
    B3D_Get2DDrawPrim(0x5EA)->color.a = alpha;
    B3D_Get2DDrawPrim(0x5EC)->color.a = alpha;
    B3D_Get2DDrawPrim(0x5ED)->color.a = alpha;
    B3D_Get2DDrawPrim(0x5F0)->color.a = alpha;
    B3D_Get2DDrawPrim(0x5F1)->color.a = alpha;
}

/* from ovl/title/work/t042/func_0052CA50.c */
/* Starts the full-screen fade prim task: fading in (visible != 0) or fading out. */
void func_0052CA50(s8 fadeIn)
{
    TitleFadePrimWork *work;
    B3d2DDrawPrim *prim;

    D_00545EB4 = SYS_RgstTask(func_0052CB60, sizeof(TitleFadePrimWork), 0xFF);
    work = (TitleFadePrimWork *)D_00545EB4->state;
    work->done = 0;
    prim = B3D_Get2DDrawPrim(0x5F3);
    prim->unkC = 3;
    prim->unk8 = 0xF81;
    prim->unkE = 0xFF;
    prim->unkD = 1;
    prim->unkF = 3;
    prim->unk28 = -1;
    prim->color.r = 0;
    prim->color.g = 0;
    prim->color.b = 0;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk30 = prim->unk2E = 0x200;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5F3);
    if (fadeIn == 0) {
        prim->color.a = 0;
        work->state = 1;
        work->alpha = 0;
    } else {
        prim->color.a = 0xFF;
        work->alpha = 0xFF;
        work->state = 0;
    }
}

/* from ovl/title/work/t042/func_0052CB60.c */
/* Task: steps the fade prim's alpha down (state 0) or up (state 1) until finished. */
void func_0052CB60(Task *task)
{
    TitleFadePrimWork *work;
    B3d2DDrawPrim *prim;

    work = (TitleFadePrimWork *)task->state;
    prim = B3D_Get2DDrawPrim(0x5F3);
    if (work->state != 0) {
        if (work->state != 1) {
            return;
        }
        work->alpha += 0xF;
        if (work->alpha >= 0xFF) {
            work->alpha = 0xFF;
            work->state = 2;
            work->done = 1;
        }
    } else {
        work->alpha -= 0xF;
        if (work->alpha <= 0) {
            work->state = 2;
            work->done = 1;
            work->alpha = 0;
        }
    }
    prim->color.a = work->alpha;
}

/* from ovl/title/work/t042/func_0052CBF8.c */
/* Returns 1 and removes the fade prim and its task once the fade has finished. */
s32 func_0052CBF8(void)
{
    if (((TitleFadePrimWork *)D_00545EB4->state)->done == 1) {
        B3D_UnLink2DDrawPrim(0x5F3);
        SYS_DelTask(D_00545EB4);
        D_00545EB4 = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/title/work/t042/func_0052CC48.c */
/* Returns the address of entry "index" of a packed file (offset table at +0xC, low 2 bits masked). */
u8 *func_0052CC48(u8 *pack, u8 index)
{
    return pack + (*(u32 *)(index * 4 + pack + 0xC) >> 2) * 4;
}

/* from ovl/title/work/t042/InitMapTarget.c */
/* Sets the initial state of every map target flag in the save data for a new game. */
void InitMapTarget(void)
{
    MapTargetSave *save = MAP_TARGET_SAVE;

    save->target[0x000] = 1;
    save->target[0x001] = 1;
    save->target[0x002] = 1;
    save->target[0x003] = 1;
    save->target[0x004] = 1;
    save->target[0x014] = 1;
    save->target[0x015] = 1;
    save->target[0x016] = 1;
    save->target[0x017] = 1;
    save->target[0x018] = 0;
    save->target[0x019] = 1;
    save->target[0x01A] = 1;
    save->target[0x01B] = 1;
    save->target[0x01C] = 1;
    save->target[0x01D] = 1;
    save->target[0x01E] = 1;
    save->target[0x01F] = 0;
    save->target[0x020] = 0;
    save->target[0x021] = 0;
    save->target[0x022] = 0;
    save->target[0x023] = 0;
    save->target[0x025] = 1;
    save->target[0x026] = 1;
    save->target[0x027] = 1;
    save->target[0x028] = 1;
    save->target[0x029] = 1;
    save->target[0x02A] = 1;
    save->target[0x02B] = 1;
    save->target[0x02C] = 1;
    save->target[0x02D] = 1;
    save->target[0x02E] = 1;
    save->target[0x02F] = 1;
    save->target[0x034] = 1;
    save->target[0x035] = 1;
    save->target[0x036] = 1;
    save->target[0x037] = 1;
    save->target[0x038] = 1;
    save->target[0x039] = 1;
    save->target[0x03A] = 1;
    save->target[0x03E] = 1;
    save->target[0x03F] = 1;
    save->target[0x040] = 1;
    save->target[0x041] = 1;
    save->target[0x042] = 1;
    save->target[0x043] = 1;
    save->target[0x044] = 1;
    save->target[0x045] = 1;
    save->target[0x046] = 1;
    save->target[0x047] = 1;
    save->target[0x048] = 1;
    save->target[0x049] = 1;
    save->target[0x04A] = 1;
    save->target[0x04B] = 1;
    save->target[0x04C] = 1;
    save->target[0x04D] = 1;
    save->target[0x06B] = 1;
    save->target[0x06C] = 1;
    save->target[0x06D] = 1;
    save->target[0x06E] = 1;
    save->target[0x06F] = 1;
    save->target[0x070] = 1;
    save->target[0x071] = 1;
    save->target[0x072] = 1;
    save->target[0x073] = 1;
    save->target[0x074] = 1;
    save->target[0x075] = 1;
    save->target[0x076] = 1;
    save->target[0x077] = 1;
    save->target[0x078] = 1;
    save->target[0x079] = 1;
    save->target[0x07A] = 1;
    save->target[0x07B] = 1;
    save->target[0x07C] = 1;
    save->target[0x07D] = 1;
    save->target[0x07E] = 1;
    save->target[0x07F] = 1;
    save->target[0x080] = 1;
    save->target[0x081] = 1;
    save->target[0x082] = 1;
    save->target[0x083] = 1;
    save->target[0x08B] = 1;
    save->target[0x08C] = 1;
    save->target[0x08D] = 1;
    save->target[0x08E] = 1;
    save->target[0x08F] = 1;
    save->target[0x098] = 1;
    save->target[0x099] = 0;
    save->target[0x09A] = 0;
    save->target[0x09B] = 0;
    save->target[0x09C] = 0;
    save->target[0x09D] = 0;
    save->target[0x09E] = 0;
    save->target[0x0A2] = 1;
    save->target[0x0A3] = 1;
    save->target[0x0A4] = 1;
    save->target[0x0A5] = 1;
    save->target[0x0A6] = 1;
    save->target[0x0A7] = 1;
    save->target[0x0A8] = 0;
    save->target[0x0A9] = 0;
    save->target[0x0AA] = 0;
    save->target[0x0AB] = 0;
    save->target[0x0AC] = 0;
    save->target[0x0AD] = 0;
    save->target[0x0AE] = 0;
    save->target[0x0B6] = 1;
    save->target[0x0C5] = 0;
    save->target[0x0C6] = 0;
    save->target[0x0C7] = 0;
    save->target[0x0C8] = 0;
    save->target[0x0CA] = 0;
    save->target[0x0CB] = 0;
    save->target[0x0CC] = 0;
    save->target[0x0CD] = 0;
    save->target[0x0CE] = 0;
    save->target[0x0CF] = 0;
    save->target[0x0D0] = 0;
    save->target[0x0DE] = 1;
    save->target[0x0DF] = 1;
    save->target[0x0E0] = 0;
    save->target[0x0E1] = 0;
    save->target[0x0E2] = 0;
    save->target[0x0E3] = 0;
    save->target[0x0E4] = 0;
    save->target[0x0E5] = 0;
    save->target[0x0E6] = 0;
    save->target[0x0E7] = 0;
    save->target[0x0E8] = 0;
    save->target[0x0E9] = 0;
    save->target[0x0EA] = 0;
    save->target[0x0EB] = 0;
    save->target[0x0EC] = 0;
    save->target[0x0ED] = 0;
    save->target[0x0EE] = 0;
    save->target[0x0EF] = 0;
    save->target[0x0F4] = 0;
    save->target[0x0F5] = 0;
    save->target[0x0F6] = 1;
    save->target[0x0F7] = 1;
    save->target[0x0F8] = 1;
    save->target[0x0F9] = 1;
    save->target[0x0FA] = 1;
    save->target[0x0FB] = 1;
    save->target[0x0FC] = 1;
    save->target[0x0FD] = 1;
    save->target[0x0FE] = 1;
    save->target[0x0FF] = 1;
    save->target[0x100] = 1;
    save->target[0x101] = 1;
    save->target[0x102] = 1;
    save->target[0x103] = 1;
    save->target[0x104] = 1;
    save->target[0x105] = 1;
    save->target[0x106] = 1;
    save->target[0x107] = 1;
    save->target[0x110] = 1;
    save->target[0x111] = 1;
    save->target[0x112] = 1;
    save->target[0x113] = 1;
    save->target[0x114] = 1;
    save->target[0x115] = 1;
    save->target[0x116] = 1;
    save->target[0x117] = 1;
    save->target[0x118] = 1;
    save->target[0x119] = 1;
    save->target[0x11A] = 1;
    save->target[0x11B] = 1;
    save->target[0x11C] = 1;
    save->target[0x11D] = 1;
    save->target[0x11E] = 1;
    save->target[0x11F] = 1;
    save->target[0x120] = 1;
    save->target[0x121] = 1;
    save->target[0x124] = 1;
    save->target[0x125] = 1;
    save->target[0x126] = 1;
    save->target[0x127] = 1;
    save->target[0x128] = 1;
    save->target[0x129] = 1;
    save->target[0x12A] = 1;
    save->target[0x12B] = 1;
    save->target[0x12C] = 1;
    save->target[0x12E] = 1;
    save->target[0x12F] = 1;
    save->target[0x130] = 1;
    save->target[0x131] = 1;
    save->target[0x132] = 1;
    save->target[0x133] = 1;
    save->target[0x134] = 1;
    save->target[0x135] = 1;
    save->target[0x136] = 1;
    save->target[0x138] = 1;
    save->target[0x139] = 1;
    save->target[0x13A] = 1;
    save->target[0x13B] = 1;
    save->target[0x13C] = 1;
    save->target[0x13D] = 1;
    save->target[0x13E] = 1;
    save->target[0x13F] = 1;
    save->target[0x140] = 1;
    save->target[0x142] = 1;
    save->target[0x151] = 1;
    save->target[0x152] = 1;
    save->target[0x153] = 1;
    save->target[0x154] = 1;
    save->target[0x155] = 1;
    save->target[0x156] = 1;
    save->target[0x157] = 1;
    save->target[0x158] = 1;
    save->target[0x159] = 1;
    save->target[0x15A] = 1;
    save->target[0x15B] = 1;
    save->target[0x15C] = 1;
    save->target[0x15D] = 1;
    save->target[0x15E] = 1;
    save->target[0x15F] = 1;
    save->target[0x160] = 1;
    save->target[0x161] = 1;
    save->target[0x162] = 1;
    save->target[0x163] = 1;
    save->target[0x164] = 1;
    save->target[0x165] = 1;
    save->target[0x166] = 1;
    save->target[0x167] = 1;
    save->target[0x168] = 1;
    save->target[0x169] = 1;
    save->target[0x16A] = 1;
    save->target[0x16B] = 0;
    save->target[0x16C] = 0;
    save->target[0x16D] = 1;
    save->target[0x16E] = 1;
    save->target[0x16F] = 1;
    save->target[0x170] = 1;
    save->target[0x171] = 1;
    save->target[0x172] = 0;
    save->target[0x173] = 0;
    save->target[0x174] = 0;
    save->target[0x175] = 0;
    save->target[0x176] = 1;
    save->target[0x177] = 0;
    save->target[0x178] = 0;
    save->target[0x179] = 1;
    save->target[0x17A] = 0;
    save->target[0x17B] = 0;
    save->target[0x17C] = 1;
    save->target[0x17D] = 1;
    save->target[0x17E] = 1;
    save->target[0x17F] = 1;
    save->target[0x180] = 1;
    save->target[0x181] = 1;
    save->target[0x182] = 1;
    save->target[0x183] = 1;
    save->target[0x184] = 1;
    save->target[0x192] = 1;
    save->target[0x193] = 1;
    save->target[0x194] = 1;
    save->target[0x195] = 1;
    save->target[0x196] = 1;
    save->target[0x197] = 1;
    save->target[0x198] = 1;
    save->target[0x199] = 1;
    save->target[0x1A6] = 1;
    save->target[0x1A7] = 1;
    save->target[0x1A8] = 1;
    save->target[0x1A9] = 1;
    save->target[0x1AA] = 1;
    save->target[0x1AB] = 1;
    save->target[0x1AC] = 1;
    save->target[0x1AD] = 1;
    save->target[0x1AE] = 1;
    save->target[0x1AF] = 1;
    save->target[0x1B0] = 1;
    save->target[0x1B1] = 1;
    save->target[0x1B6] = 1;
    save->target[0x1B7] = 1;
    save->target[0x1D0] = 1;
    save->target[0x1D1] = 1;
    save->target[0x1D2] = 1;
    save->target[0x1D3] = 1;
    save->target[0x1D4] = 0;
    save->target[0x1D5] = 1;
    save->target[0x1DE] = 0;
    save->target[0x1DF] = 0;
    save->target[0x1E0] = 0;
    save->target[0x1E1] = 0;
    save->target[0x1E2] = 0;
    save->target[0x1E3] = 0;
    save->target[0x1E4] = 0;
    save->target[0x1E5] = 0;
    save->target[0x1E6] = 0;
    save->target[0x1E7] = 0;
    save->target[0x1E8] = 0;
    save->target[0x1E9] = 0;
    save->target[0x206] = 1;
    save->target[0x207] = 1;
    save->target[0x208] = 1;
    save->target[0x209] = 1;
    save->target[0x20A] = 1;
    save->target[0x20B] = 1;
    save->target[0x20C] = 1;
    save->target[0x20D] = 1;
    save->target[0x20E] = 1;
    save->target[0x20F] = 1;
    save->target[0x210] = 1;
    save->target[0x211] = 1;
    save->target[0x212] = 1;
    save->target[0x213] = 1;
    save->target[0x247] = 0;
    save->target[0x248] = 0;
    save->target[0x249] = 0;
    save->target[0x24A] = 0;
    save->target[0x24B] = 0;
    save->target[0x24C] = 0;
    save->target[0x24D] = 0;
    save->target[0x24E] = 0;
    save->target[0x24F] = 0;
    save->target[0x250] = 0;
    save->target[0x251] = 0;
    save->target[0x252] = 0;
    save->target[0x253] = 0;
    save->target[0x254] = 0;
    save->target[0x255] = 0;
    save->target[0x256] = 0;
    save->target[0x257] = 0;
    save->target[0x273] = 0;
}

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __do_global_dtors);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __do_global_ctors);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __main);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __pack_d);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __unpack_d);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", func_0052D488);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", dpadd);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", dpsub);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", dpmul);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", dpdiv);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __fpcmp_parts_d);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", dpcmp);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", litodp);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", dptoli);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", dptoul);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __negdf2);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __make_dp);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", dptofp);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __pack_f);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __unpack_f);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", func_0052E150);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", fpadd);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", fpsub);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", fpmul);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", fpdiv);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __fpcmp_parts_f);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", fpcmp);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", sitofp);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", fptosi);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", fptoui);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __negsf2);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __make_fp);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", fptodp);

INCLUDE_ASM("ovl/title/asm/nonmatchings/title", __muldi3);
