#include "common.h"
#include "emov_decls.h"

/* from ovl/emov/work/port/CE_CmpData.c */
/* Packs the structure described by def from data into the bit stream; returns the number of bits written. */
s32 CE_CmpData(s32 *def, u8 *data, u8 *bits)
{
    D_00536500.dataOfs = 0;
    D_00536500.defIdx = 0;
    D_00536500.bitPos = 0;
    func_00516BF0(def, data, bits);
    return D_00536500.bitPos;
}

/* from ovl/emov/work/port/CE_ExtData.c */
/* Unpacks the bit stream into the structure described by def. */
void CE_ExtData(s32 *def, u8 *bits, u8 *data)
{
    D_00536500.dataOfs = 0;
    D_00536500.defIdx = 0;
    D_00536500.bitPos = 0;
    func_005170A8(def, data, bits);
}

/* from ovl/emov/work/port/func_00516BF0.c */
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

    while ((D_00536500.dataOfs = def[D_00536500.defIdx]) != -1) {
        type = def[D_00536500.defIdx + 1];
        if (func_005175F8(type) == 0) {
            count = func_00517600(type, 0);
            size = func_00517620(type, 0);
            bitCount = func_00517640(type);
            for (i = 0; i < count; i++) {
                src = data + D_00536500.dataOfs;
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
                    func_005176B8(bits, D_00536500.bitPos, (value >> (bitCount - j)) & 1);
                    D_00536500.bitPos++;
                }
                D_00536500.dataOfs += size;
            }
            D_00536500.defIdx += 2;
        } else {
            baseOfs = def[D_00536500.defIdx];
            count = func_00517600(type, 1);
            size = func_00517620(type, 1);
            D_00536500.defIdx += 2;
            for (i = 0; i < count; i++) {
                D_00536500.dataOfs = def[D_00536500.defIdx];
                next = func_00516EC0(def, data + baseOfs + D_00536500.dataOfs + i * size, bits, &D_00536500);
            }
            D_00536500.defIdx = next + 2;
        }
    }
}

/* from ovl/emov/work/port/func_00516EC0.c */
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

/* from ovl/emov/work/port/func_005170A8.c */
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

    while ((D_00536500.dataOfs = def[D_00536500.defIdx]) != -1) {
        type = def[D_00536500.defIdx + 1];
        if (func_005175F8(type) == 0) {
            count = func_00517600(type, 0);
            size = func_00517620(type, 0);
            bitCount = func_00517640(type);
            for (i = 0; i < count; i++) {
                value = func_00517768(bits, D_00536500.bitPos, type);
                value = func_00517808(func_00517650(type), value, bitCount);
                dst = data + D_00536500.dataOfs;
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
                D_00536500.bitPos += bitCount;
                D_00536500.dataOfs += size;
            }
            D_00536500.defIdx += 2;
        } else {
            baseOfs = def[D_00536500.defIdx];
            count = func_00517600(type, 1);
            size = func_00517620(type, 1);
            D_00536500.defIdx += 2;
            for (i = 0; i < count; i++) {
                D_00536500.dataOfs = def[D_00536500.defIdx];
                next = func_00517308(def, data + baseOfs + D_00536500.dataOfs + i * size, bits, &D_00536500);
            }
            D_00536500.defIdx = next + 2;
        }
    }
}

/* from ovl/emov/work/port/func_00517308.c */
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

/* from ovl/emov/work/port/func_00517498.c */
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

/* from ovl/emov/work/port/func_005175F8.c */
/* Returns 1 when the value is negative (sign bit set). */
s32 func_005175F8(s32 value)
{
    if (value < 0) {
        return 1;
    }
    return 0;
}

/* from ovl/emov/work/port/func_00517600.c */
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

/* from ovl/emov/work/port/func_00517620.c */
/* Element size in bytes of a packed field descriptor (or its raw low 16 bits when wide is set). */
u32 func_00517620(u32 desc, u8 wide)
{
    if (wide != 0) {
        return desc & 0xFFFF;
    }
    return ((desc & 0xC00) >> 10) + 1;
}

/* from ovl/emov/work/port/func_00517640.c */
/* Number of bits each element of a packed field descriptor occupies in the bit stream. */
u16 func_00517640(u32 desc)
{
    return ((desc >> 26) & 0x1F) + 1;
}

/* from ovl/emov/work/port/func_00517650.c */
/* Element type (sign-extension mode) of a packed field descriptor. */
u16 func_00517650(u32 desc)
{
    return (desc & 0x3000) >> 12;
}

/* from ovl/emov/work/port/func_00517660.c */
/* Sign-extends the low "bits" bits of a byte within 8 bits. */
u8 func_00517660(u8 value, s32 bits)
{
    s32 shift = 8 - bits;

    return ((s32)(value << shift)) >> shift;
}

/* from ovl/emov/work/port/func_00517680.c */
/* Sign-extends the low "bits" bits of a halfword within 16 bits. */
u16 func_00517680(u16 value, s32 bits)
{
    s32 shift = 16 - bits;

    return ((s32)(value << shift)) >> shift;
}

/* from ovl/emov/work/port/func_005176A0.c */
/* Keeps only the low "bits" bits of a word. */
u32 func_005176A0(u32 value, s32 bits)
{
    s32 shift = 32 - bits;

    return (value << shift) >> shift;
}

/* from ovl/emov/work/port/func_005176B8.c */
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

/* from ovl/emov/work/port/func_00517730.c */
/* Returns bit number bitPos (MSB first) of a byte stream. */
s32 func_00517730(u8 *data, s32 bitPos)
{
    return (data[bitPos / 8] >> (7 - bitPos % 8)) & 1;
}

/* from ovl/emov/work/port/func_00517768.c */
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

/* from ovl/emov/work/port/func_00517808.c */
/* Converts a raw bit field with the decoder selected by type (unsigned, signed, ...). */
u32 func_00517808(u16 type, u32 value, u16 bits)
{
    u32 (*decoders[4])(u32 value, u16 bits) = { func_00517860, func_00517888, func_005178B8, func_00517918 };

    return decoders[type](value, bits);
}

/* from ovl/emov/work/port/func_00517860.c */
/* Keeps the low "bits" bits of value (unsigned field). */
u32 func_00517860(u32 value, u16 bits)
{
    u32 mask = 0xFFFFFFFF;

    mask = mask << (32 - bits) >> (32 - bits);
    return value & mask;
}

/* from ovl/emov/work/port/func_00517888.c */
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

/* from ovl/emov/work/port/func_005178B8.c */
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

/* from ovl/emov/work/port/func_00517918.c */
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

/* from ovl/emov/work/n000/ENDMOVIE_Start.c */
/* Registers the ending-movie task and resets its step counter. */
void ENDMOVIE_Start(void)
{
    Task *task;

    task = SYS_RgstTask(func_005179C0, 8, 0xFF);
    D_00536510 = task;
    task->state[0] = 0;
}

/* from ovl/emov/work/port/ENDMOVIE_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 ENDMOVIE_IsEnd(void)
{
    return D_00536510 == 0;
}

/* from ovl/emov/work/n000/func_005179C0.c */
/* Ending-movie task: plays the ending movie, then sets up the clear-game state and runs the save screen. */
void func_005179C0(Task *task)
{
    EndMovieWork *work = (EndMovieWork *)task->state;
    EndMovieParam param;

    switch (work->step) {
    case 0:
        B3D_CreateCamera(3);
        ((B3dCameraParam *)B3D_GetCamera(3))->flags |= 7;
        work->step = 1;
        break;
    case 1:
        FIFO_Reset();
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
        work->movieNo = MOVIE_PlayStart(0x649A, 0, 0, (MovieParam *)&param);
        work->step = 2;
        break;
    case 2:
        if (MOVIE_GetStat(work->movieNo) == 3 || MOVIE_GetStat(work->movieNo) == 4 || MOVIE_GetStat(work->movieNo) == 0) {
            work->step = 3;
        }
        break;
    case 3:
        ENDMOVIE_SYS->mapNo = 0x1E7;
        ENDMOVIE_SYS->unk25AD = 4;
        ENDMOVIE_FIXED->unit[1].flags |= 1;
        ENDMOVIE_FIXED->unit[2].flags |= 1;
        ENDMOVIE_FIXED->unit[3].flags |= 1;
        ENDMOVIE_FIXED->unit[8].flags |= 1;
        ENDMOVIE_SYS->posX = -1390.0f;
        ENDMOVIE_SYS->posY = -101.39f;
        ENDMOVIE_SYS->posZ = 334.0f;
        ENDMOVIE_SYS->unk2588 = 0;
        ENDMOVIE_SYS->unk258C = 0;
        ENDMOVIE_SYS->unk2590 = 0;
        EvtSetHensu(0x5A, 1);
        EvtSetHensu(6, 0x14D);
        SL_StartGameDataSave(2, 0x13);
        SL_SlotSosaDispOn();
        SL_GameDataSavePadOn();
        work->step = 4;
        break;
    case 4:
        if (SL_GetGameDataSaveStat() != 0) {
            SL_EndGameDataSave();
            ENDMOVIE_SYS->unk25AD = 6;
            work->step = 5;
        }
        break;
    case 5:
        B3D_DelCamera(3);
        SYS_DelTask(task);
        ENDMOVIE_SYS->unk25AE = 0;
        D_00536510 = 0;
        break;
    }
}

/* from ovl/emov/work/port/INFOW_Init.c */
/* Clears the info window task pointer. */
void INFOW_Init(void)
{
    D_00536918 = NULL;
}

/* from ovl/emov/work/port/INFOW_Open.c */
/* Opens the info window with message msgNo (or just changes the message when it is already open). */
void INFOW_Open(s32 msgNo, s32 *args)
{
    InfowWork *work;
    Task *task;

    if (D_00536918 != NULL) {
        work = (InfowWork *)D_00536918->state;
        INFOW_ChangeMessage(msgNo, args);
        work->state = 1;
    } else {
        task = SYS_RgstTask(func_00518560, 0x20, 0xFE);
        work = (InfowWork *)task->state;
        D_00536918 = task;
        work->state = 0;
        work->suspend = 0;
        work->fade = 0;
        work->slide = 4;
        work->msgNo = -1;
        work->camera = 3;
        INFOW_ChangeMessage(msgNo, args);
        func_005184E8();
    }
}

/* from ovl/emov/work/port/INFOW_SetDamageMessage.c */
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

    work = (InfowWork *)D_00536918->state;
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
    strcpy(D_00536518[0], buf);
    FSF_SetDispArea(0, 0xB, 0x200, 0x22, 0);
    FSF_SetFont(0);
    FSF_CalDispSize(&size[0], NULL, NULL, D_00536518[0]);
    if (size[0] + 16.0f > 496.0f) {
        work->wait = 60;
        len = strlen(D_00536518[0]);
        for (j = 11; j >= 0; j--) {
            D_00536518[0][len++] = ' ';
        }
        D_00536518[0][len] = 0;
        FSF_CalDispSize(&size[0], NULL, NULL, D_00536518[0]);
        strcpy(D_00536518[1], D_00536518[0]);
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

/* from ovl/emov/work/port/INFOW_ChangeMessage.c */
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

    work = (InfowWork *)D_00536918->state;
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
                    strncpy(buf + len, D_00524320[*args], strlen(D_00524320[*args]));
                    len += strlen(D_00524320[*args++]);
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
    strcpy(D_00536518[0], buf);
    FSF_SetDispArea(0, 0xB, 0x200, 0x22, 0);
    FSF_SetFont(0);
    FSF_CalDispSize(&width, NULL, NULL, D_00536518[0]);
    if (width + 16.0f > 496.0f) {
        work->wait = 60;
        pos = strlen(D_00536518[0]);
        for (i = 11; i >= 0; i--) {
            D_00536518[0][pos++] = ' ';
        }
        D_00536518[0][pos] = 0;
        FSF_CalDispSize(&width, NULL, NULL, D_00536518[0]);
        strcpy(D_00536518[1], D_00536518[0]);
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

/* from ovl/emov/work/port/INFOW_SuspendON.c */
/* Makes the info window slide away while something else is shown. */
void INFOW_SuspendON(void)
{
    ((InfowWork *)D_00536918->state)->suspend = 1;
}

/* from ovl/emov/work/port/INFOW_SuspendOFF.c */
/* Lets the info window slide back in. */
void INFOW_SuspendOFF(void)
{
    ((InfowWork *)D_00536918->state)->suspend = 0;
}

/* Requests the info window's closing state. */
void INFOW_Close(void)
{
    ((InfowWork *)D_00536918->state)->state = 2;
}

/* from ovl/emov/work/port/INFOW_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 INFOW_IsEnd(void)
{
    return D_00536918 == 0;
}

/* from ovl/emov/work/port/INFOW_Reset.c */
/* Removes the info window task and its draw prims. */
void INFOW_Reset(void)
{
    if (D_00536918 != NULL) {
        if (((InfowWork *)D_00536918->state)->state != 0) {
            func_005188C8();
        }
        SYS_DelTask(D_00536918);
        D_00536918 = NULL;
    }
}

/* from ovl/emov/work/port/func_005184E8.c */
/* Creates the draw prims of the info window frame. */
void func_005184E8(void)
{
    WinDrawInitParam param;

    param.unk0 = ((InfowWork *)D_00536918->state)->camera;
    param.unk4 = 0x262;
    param.unk8 = 0x200;
    param.unkC = 0x22;
    param.unk10 = 5;
    param.unk14 = D_00524318;
    param.unk18 = 0;
    param.unk1C = NULL;
    param.unk20 = (s32)D_00524280;
    param.unk24 = 0;
    param.unk28 = 0;
    WIN_DrawInit(&param);
}

/* from ovl/emov/work/port/func_00518560.c */
/* Info window task: runs the open/close fade and the suspend slide, then draws. */
void func_00518560(Task *task)
{
    InfowWork *work = (InfowWork *)D_00536918->state;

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
        func_00518640(work);
    }
}

/* from ovl/emov/work/port/func_00518640.c */
/* Draws the info window frame and its (scrolling) message. */
void func_00518640(InfowWork *work)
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
    param.unk28 = (s32)D_00524280;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_00524318;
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
                    FSF_Print("%s", D_00536518[i]);
                }
            }
        } else {
            FSF_SetRegion(0, 0x200, 2);
            FSF_MoveFocus(1, 0.0f, 6.0f);
            FSF_PrintRegion("%s", D_00536518[0]);
            FSF_SetRegion(0, 0, 0);
        }
        FSF_ChangeCamera(oldCamera);
    }
}

/* from ovl/emov/work/port/func_005188C8.c */
/* Unlinks the five 2D draw prims of the info window frame. */
void func_005188C8(void)
{
    s32 id;

    for (id = 0x262; id < 0x267; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}

/* from ovl/emov/work/port/BIT_ADDSUM.c */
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

/* from ovl/emov/work/port/BIT_CHKSUM.c */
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

/* from ovl/emov/work/port/SL_StartGameDataLoad.c */
/* Registers the game-data load task and clears its work and the load globals. */
void SL_StartGameDataLoad(void)
{
    SlLoadWork *work;

    D_00537AC8 = SYS_RgstTask(func_0051C358, sizeof(SlLoadWork), 0xFF);
    work = (SlLoadWork *)D_00537AC8->state;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_00537AD8 = 0;
    D_00537ADC = 0;
    D_00538788 = 0;
    SYS_SetValResetKyokaFlag(0);
}

/* from ovl/emov/work/port/SL_GetGameDataLoadStat.c */
/* Returns the status of the game-data load task. */
s32 SL_GetGameDataLoadStat(void)
{
    return ((SlLoadWork *)D_00537AC8->state)->stat;
}

/* from ovl/emov/work/port/SL_GameDataLoadPadOn.c */
/* Suspends the item sort window (sets the flag at 0x10, named closing in the shared struct). */
void SL_GameDataLoadPadOn(void)
{
    ((ItemSortWinWork *)D_00537AC8->state)->closing = 1;
}

/* from ovl/emov/work/port/SL_EndGameDataLoad.c */
/* Deletes the game-data load task and allows soft reset again. */
void SL_EndGameDataLoad(void)
{
    SYS_DelTask(D_00537AC8);
    D_00537AC8 = NULL;
    SYS_SetValResetKyokaFlag(1);
}

/* from ovl/emov/work/port/SL_StartSaveKakunin.c */
/* Registers the save confirmation task, forbids soft reset and stops the play-time counter. */
void SL_StartSaveKakunin(void)
{
    SlKakuninWork *work;

    D_00537AC4 = SYS_RgstTask(func_0051CCB8, sizeof(SlKakuninWork), 0xFF);
    work = (SlKakuninWork *)D_00537AC4->state;
    work->unkC = 1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_00538788 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}

/* Enables controller input for the save confirmation. */
void SL_SaveKakuninPadOn(void)
{
    ((SlKakuninWork *)D_00537AC4->state)->padOn = 1;
}

/* Returns the save confirmation status. */
s32 SL_GetSaveKakuninStat(void)
{
    return ((SlKakuninWork *)D_00537AC4->state)->stat;
}

/* from ovl/emov/work/port/SL_EndSaveKakunin.c */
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
    SYS_DelTask(D_00537AC4);
    D_00537AC4 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}

/* from ovl/emov/work/port/SL_StartGameDataSave.c */
/* Starts the save-game screen task and stops the play-time counter while it runs. */
void SL_StartGameDataSave(s16 arg0, s16 arg1)
{
    SlSaveWork *work;
    Task *task;

    task = SYS_RgstTask(func_0051D310, sizeof(SlSaveWork), 0xFF);
    work = (SlSaveWork *)task->state;
    D_00537AC8 = task;
    work->unk22 = arg1;
    work->unk20 = arg0;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->unk0 = 0;
    D_00537AD8 = 0;
    D_00537ADC = 0;
    D_00538788 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}

/* from ovl/emov/work/port/SL_GetGameDataSaveStat.c */
/* Returns the status of the game-data load task. */
s32 SL_GetGameDataSaveStat(void)
{
    return ((SlLoadWork *)D_00537AC8->state)->stat;
}

/* from ovl/emov/work/port/SL_GameDataSavePadOn.c */
/* Suspends the item sort window (sets the flag at 0x10, named closing in the shared struct). */
void SL_GameDataSavePadOn(void)
{
    ((ItemSortWinWork *)D_00537AC8->state)->closing = 1;
}

/* from ovl/emov/work/port/SL_EndGameDataSave.c */
/* Deletes the save screen task and restarts the play-time counter. */
void SL_EndGameDataSave(void)
{
    SYS_DelTask(D_00537AC8);
    D_00537AC8 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}

/* from ovl/emov/work/port/SL_SlotSosaDispOn.c */
/* Turns on the slot operation guide display. */
void SL_SlotSosaDispOn(void)
{
    D_00538788 = 1;
}

/* from ovl/emov/work/port/func_00518F78.c */
/* Starts the black full-screen fade panel (prim 0x71C): fadeOut != 0 starts opaque and fades out, 0 fades in. */
void func_00518F78(s8 fadeOut)
{
    Task *task;
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    task = SYS_RgstTask(func_00519088, sizeof(SlFadeWork), 0xFF);
    work = (SlFadeWork *)task->state;
    D_00537AD4 = task;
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

/* from ovl/emov/work/port/func_00519088.c */
/* Fade task: steps the cover alpha by 50 per frame (mode 0 down, mode 1 up) and flags completion. */
void func_00519088(Task *task)
{
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    work = (SlFadeWork *)task->state;
    prim = B3D_Get2DDrawPrim(0x71C);
    switch (work->mode) {
    case 1:
        work->alpha += 50;
        if (work->alpha >= 0xFF) {
            work->alpha = 0xFF;
            work->mode = 2;
            work->done = 1;
        }
        break;
    case 0:
        work->alpha -= 50;
        if (work->alpha <= 0) {
            work->mode = 2;
            work->done = 1;
            work->alpha = 0;
        }
        break;
    default:
        return;
    }
    prim->color.a = work->alpha;
}

/* from ovl/emov/work/port/func_00519120.c */
/* If the fade has finished, removes the fade panel and its task and returns 1; otherwise returns 0. */
s32 func_00519120(void)
{
    if (((SlFadeWork *)D_00537AD4->state)->done != 1) {
        return 0;
    }
    B3D_UnLink2DDrawPrim(0x71C);
    SYS_DelTask(D_00537AD4);
    D_00537AD4 = NULL;
    return 1;
}

/* from ovl/emov/work/port/func_00519170.c */
/* Loads the save screen's three textures from file fileNo and sets up the background quad and the bar/line prims. */
void func_00519170(u16 fileNo)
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
    B3D_SetImageTexture(func_0051C338(data, 0), 1, 0, -1, 0x40);
    B3D_SetImageTexture(func_0051C338(data, 1), 1, 0, -1, 0x41);
    B3D_SetImageTexture(func_0051C338(data, 2), 1, 0, -1, 0x42);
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

/* from ovl/emov/work/port/func_00519520.c */
/* Removes the save screen background prims (0x6CA-0x6CE) and deletes its three textures. */
void func_00519520(void)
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

/* from ovl/emov/work/port/func_00519598.c */
/* Marks all 16 save file entries as unused (slot 0xFF). */
void func_00519598(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        D_00537DE0[i].slot = 0xFF;
    }
}

/* Marks all sixteen save-file headers as empty. */
void func_005195D0(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        D_00537B00[i].unk0 = 0xFE;
    }
}

/* from ovl/emov/work/port/func_00519608.c */
/* Save file list state machine: finds the save directories on the memory card, checks the files of each
   one and reads its header. Returns 0 while busy, 1 when done and -1 when there is no card. */
s32 func_00519608(void)
{
    s32 ret;
    s32 i;
    s32 blocks;
    s32 count;
    s32 slot;
    char *name;

    switch (D_005247C8) {
    case 0:
        func_00519598();
        func_005195D0();
        D_005382F0 = 0;
        strcpy(D_005382B0, "/BASLUS-21270G*");
        D_005247C8 = 1;
        break;
    case 1:
        ret = MC_GetDir(D_005382B0, 0x10, D_00536980);
        if (ret > 0) {
            D_005382F0 = ret;
            for (i = 0; i < D_005382F0; i++) {
                strcpy(D_00537DE0[i].path, "/");
                strcat(D_00537DE0[i].path, D_00536980[i].name);
                D_00537DE0[i].year = D_00536980[i].modified.year;
                D_00537DE0[i].month = D_00536980[i].modified.month;
                D_00537DE0[i].day = D_00536980[i].modified.day;
                D_00537DE0[i].hour = D_00536980[i].modified.hour;
                D_00537DE0[i].min = D_00536980[i].modified.min;
                D_00537DE0[i].sec = D_00536980[i].modified.sec;
                D_00537DE0[i].slot = slot; /* not set yet here in the original either; case 2 fills it in */
            }
            D_005371C0 = 0;
            D_005247C8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_005247C8 = 0;
            return 1;
        } else if (ret == -2 || ret == -1) {
            D_005247C8 = 0;
            return -1;
        }
        break;
    case 2:
        strcpy((char *)D_00537180, D_00537DE0[D_005371C0].path);
        strcat((char *)D_00537180, "/*");
        slot = (D_00537180[0x10] - '0') * 10 + (D_00537180[0x11] - '0');
        D_005247C8 = 3;
        D_00537DE0[D_005371C0].slot = slot;
        break;
    case 3:
        ret = MC_GetDir((char *)D_00537180, 6, D_00536D80);
        if (ret > 0) {
            blocks = 0;
            for (i = 0; i < ret; i++) {
                blocks += (D_00536D80[i].size + 0x3FF) >> 10;
            }
            blocks += (ret - 1) / 2;
            blocks += 2;
            if (blocks != 0x5E) {
                D_00537B00[D_005371C0].unk0 = 0xFF;
                D_005371C0++;
                if (D_005371C0 >= D_005382F0) {
                    D_005247C8 = 0;
                    return 1;
                }
                D_005247C8 = 2;
            } else {
                count = 0;
                for (i = 0; i < ret; i++) {
                    name = D_00536D80[i].name;
                    if (strncmp(name, "BASLUS-21270G", 13) == 0 && D_00536D80[i].size == 0xF200) {
                        count++;
                    }
                    if (strncmp(name, "icon.sys", 8) == 0 && D_00536D80[i].size == 0x3C4) {
                        count++;
                    }
                    if (strncmp(name, "pad.bin", 7) == 0 && D_00536D80[i].size == 0x400) {
                        count++;
                    }
                    if (strncmp(name, "user.ico", 8) == 0 && D_00536D80[i].size == 0x6A96) {
                        count++;
                    }
                }
                if (count == 4 && ret == 6) {
                    strcpy((char *)D_00537180, D_00537DE0[D_005371C0].path);
                    strcat((char *)D_00537180, "/");
                    strcat((char *)D_00537180, "pad.bin");
                    D_005247C8 = 4;
                } else {
                    D_00537B00[D_005371C0].unk0 = 0xFF;
                    D_005371C0++;
                    if (D_005371C0 >= D_005382F0) {
                        D_005247C8 = 0;
                        return 1;
                    }
                    D_005247C8 = 2;
                }
            }
        } else if (ret == -4 || ret == -3) {
            D_00537B00[D_005371C0].unk0 = 0xFF;
            D_005371C0++;
            if (D_005371C0 >= D_005382F0) {
                D_005247C8 = 0;
                return 1;
            }
            D_005247C8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_005247C8 = 0;
            D_005382F0 = 0;
            return -1;
        }
        break;
    case 4:
        ret = MC_Read((char *)D_00537180, (u8 *)&D_00537B00[D_005371C0], sizeof(SlFileHead));
        if (ret == 1) {
            D_005371C0++;
            if (D_005371C0 >= D_005382F0) {
                D_005247C8 = 0;
                return 1;
            }
            D_005247C8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_00537B00[D_005371C0].unk0 = 0xFF;
            D_005371C0++;
            if (D_005371C0 >= D_005382F0) {
                D_005247C8 = 0;
                return 1;
            }
            D_005247C8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_005247C8 = 0;
            D_005382F0 = 0;
            return -1;
        }
        break;
    }
    return 0;
}

/* from ovl/emov/work/port/func_00519B50.c */
/* Sorts the save file entries and their headers by save slot number; unused slots become empty. */
void func_00519B50(void)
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
            if (D_00537DE0[j].slot == i) {
                entries[i] = D_00537DE0[j];
                headers[i] = D_00537B00[j];
            }
        }
    }
    for (i = 0; i < 16; i++) {
        D_00537DE0[i] = entries[i];
        D_00537B00[i] = headers[i];
    }
}

/* from ovl/emov/work/port/func_00519E88.c */
/* Registers the memory card slot selection task and sets up its work. */
void func_00519E88(void)
{
    SlPortSelWork *work;

    D_00537ACC = SYS_RgstTask(func_00519F38, sizeof(SlPortSelWork), 0xFF);
    work = (SlPortSelWork *)D_00537ACC->state;
    work->cursor = D_00537AD8;
    work->state = 0;
    work->result = 0;
    work->done = 0;
    work->slot = D_00537ADC;
}

/* from ovl/emov/work/port/func_00519EE0.c */
/* When the memory card slot selection task is done, returns its result in *result, deletes the task and returns 1. */
s32 func_00519EE0(s32 *result)
{
    SlPortSelWork *work;

    work = (SlPortSelWork *)D_00537ACC->state;
    if (work->done == 1) {
        *result = work->result;
        SYS_DelTask(D_00537ACC);
        D_00537ACC = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/emov/work/port/func_00519F38.c */
/* Task of the memory card slot selection: two windows and a cursor quad, up/down moves, circle picks the port, cross cancels. */
void func_00519F38(Task *task)
{
    SlPortSelWork *work = (SlPortSelWork *)task->state;
    B3d2DQuadPrim *prim;
    s32 i;

    switch (work->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            D_005382F8[i].unk0 = 3;
            D_005382F8[i].unk4 = i * 5 + 0x6CF;
            D_005382F8[i].unkC = i * 0x40 + 0x50;
            D_005382F8[i].unk8 = 0x28;
            D_005382F8[i].unk10 = 0xCE;
            D_005382F8[i].unk14 = 0x28;
            D_005382F8[i].unk18 = 0xFF;
            D_005382F8[i].unk1C = 0xFF;
            D_005382F8[i].unk20 = 1;
            D_005382F8[i].unk38 = D_00538378[i];
            D_005382F8[i].unk3C = D_00538408[i];
            WIN_NormalDrawInit(&D_005382F8[i]);
            WIN_NormalDraw(&D_005382F8[i]);
        }
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6D9);
        prim->unk8 = 0x4F85;
        prim->unkD = 2;
        prim->unkE = 0xA;
        prim->unkC = 3;
        prim->unkF = 3;
        for (i = 0; i < 4; i++) {
            prim->colors[i].r = D_00524778[i].r;
            prim->colors[i].g = D_00524778[i].g;
            prim->colors[i].b = D_00524778[i].b;
            prim->colors[i].a = D_00524778[i].a;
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
            D_00537AD8 = work->cursor;
            D_00537ADC = work->slot;
            MC_SetPort(D_00537AD8);
            MC_SetSlot(D_00537ADC);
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
        if ((s8)D_00538788 == 1) {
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

/* from ovl/emov/work/port/func_0051A420.c */
/* Starts the save-file list task and puts the cursor on the newest file (or, when saving, on the file last used). */
void func_0051A420(s32 mode)
{
    SlFileListWork *work;
    s32 file;
    s32 i;

    D_00537AD0 = SYS_RgstTask(func_0051AD20, sizeof(SlFileListWork), 0xFF);
    work = (SlFileListWork *)D_00537AD0->state;
    work->unk18 = 0xFF;
    work->state = 0;
    work->unk4 = 0;
    work->unk8 = 0;
    work->result = -1;
    work->mode = mode;
    if (mode == 0) {
        file = func_0051ECA8();
    } else {
        file = func_0051ECA8();
        if ((s8)SL_LAST_SAVE->slot != -1) {
            for (i = 0; i < 16; i++) {
                if (D_00537DE0[i].slot == (s8)SL_LAST_SAVE->slot) {
                    SlFileHead *head = &D_00537B00[i];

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
        if (file + 1 < D_005382F1) {
            work->top++;
            work->cursor--;
        }
    } else {
        work->top = 0;
        work->cursor = file;
        if (file == 4 && file + 1 < D_005382F1) {
            work->top++;
            work->cursor--;
        }
    }
}

/* from ovl/emov/work/port/func_0051A5E0.c */
/* Closes the save-file list: ends its five windows, unlinks its draw prims and deletes the task. */
void func_0051A5E0(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        WIN_NormalDrawEnd(&D_00538448[i]);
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
    SYS_DelTask(D_00537AD0);
    D_00537AD0 = NULL;
}

/* Deletes the save-file list task once it reaches its final state. */
s32 func_0051A6C8(void)
{
    SlFileListWork *work = (SlFileListWork *)D_00537AD0->state;

    if (work->state == 4) {
        SYS_DelTask(D_00537AD0);
        D_00537AD0 = NULL;
        return 1;
    }
    return 0;
}

/* Returns the result of the save-file list. */
s32 func_0051A710(void)
{
    return ((SlFileListWork *)D_00537AD0->state)->result;
}

/* from ovl/emov/work/port/func_0051A728.c */
/* Returns the index of the file under the cursor of the save-file list. */
s32 func_0051A728(void)
{
    SlFileListWork *work = (SlFileListWork *)D_00537AD0->state;

    return work->top + work->cursor;
}

/* from ovl/emov/work/port/func_0051A748.c */
/* Makes the save-file list active again: clears its result and redraws its windows and prims at full brightness. */
void func_0051A748(void)
{
    SlFileListWork *work = (SlFileListWork *)D_00537AD0->state;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    s32 j;
    s32 k;

    work->state = 1;
    work->result = -1;
    work->unk18 = 0xFF;
    for (i = 0; i < 5 && i < D_005382F1; i++) {
        D_00538448[i].unk18 = work->unk18;
        WIN_NormalDraw(&D_00538448[i]);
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
                quad->colors[k].r = D_00524788[j][k].r * work->unk18 / 255;
                quad->colors[k].g = D_00524788[j][k].g * work->unk18 / 255;
                quad->colors[k].b = D_00524788[j][k].b * work->unk18 / 255;
            }
        }
    }
    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x70C);
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = D_00524778[i].r * work->unk18 / 255;
        quad->colors[i].g = D_00524778[i].g * work->unk18 / 255;
        quad->colors[i].b = D_00524778[i].b * work->unk18 / 255;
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

/* from ovl/emov/work/port/func_0051AA38.c */
/* Makes the save-file list inactive: redraws its windows and prims at half brightness. */
void func_0051AA38(void)
{
    SlFileListWork *work = (SlFileListWork *)D_00537AD0->state;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    s32 j;
    s32 k;

    work->state = 2;
    work->unk18 = 0x80;
    for (i = 0; i < 5 && i < D_005382F1; i++) {
        D_00538448[i].unk18 = work->unk18;
        WIN_NormalDraw(&D_00538448[i]);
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
                quad->colors[k].r = D_00524788[j][k].r * work->unk18 / 255;
                quad->colors[k].g = D_00524788[j][k].g * work->unk18 / 255;
                quad->colors[k].b = D_00524788[j][k].b * work->unk18 / 255;
            }
        }
    }
    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x70C);
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = D_00524778[i].r * work->unk18 / 255;
        quad->colors[i].g = D_00524778[i].g * work->unk18 / 255;
        quad->colors[i].b = D_00524778[i].b * work->unk18 / 255;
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

/* from ovl/emov/work/port/func_0051AD20.c */
/* Prints the visible rows of the save-file list: number, state or name, unit, play time and place. */
#define SL_FILE_LIST_DRAW_ROWS() \
    for (i = 0; i < 5; i++) { \
        prim = B3D_Get2DDrawPrim(i + 0x70D); \
        prim->unk8 &= ~1; \
        prim = B3D_Get2DDrawPrim(i * 2 + 0x712); \
        prim->unk8 &= ~1; \
        prim = B3D_Get2DDrawPrim(i * 2 + 0x713); \
        prim->unk8 &= ~1; \
        if (i >= D_005382F1) { \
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
        head = &D_00537B00[work->top + i]; \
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
void func_0051AD20(Task *task)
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
            D_00538448[i].unk0 = 3;
            D_00538448[i].unk4 = i * 5 + 0x6DA;
            D_00538448[i].unk8 = 0x18;
            D_00538448[i].unkC = i * 0x40 + 0x50;
            D_00538448[i].unk10 = 0x1C0;
            D_00538448[i].unk14 = 0x30;
            D_00538448[i].unk18 = 0xFF;
            D_00538448[i].unk1C = 0xFF;
            D_00538448[i].unk20 = 3;
            D_00538448[i].unk38 = D_00538588[i];
            D_00538448[i].unk3C = D_005386F0[i];
            WIN_NormalDrawInit(&D_00538448[i]);
            WIN_NormalDraw(&D_00538448[i]);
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
                    quad->colors[k].r = D_00524788[j][k].r;
                    quad->colors[k].g = D_00524788[j][k].g;
                    quad->colors[k].b = D_00524788[j][k].b;
                    quad->colors[k].a = D_00524788[j][k].a;
                }
                quad->x[0] = D_00524738[j].x;
                right = quad->x[0] + D_00524738[j].w;
                quad->x[3] = quad->x[0];
                quad->x[1] = right;
                quad->x[2] = right;
                quad->y[1] = quad->y[0] = i * 0x40 + 0x4A + D_00524738[j].y;
                quad->y[3] = quad->y[2] = quad->y[0] + D_00524738[j].h;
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
            quad->colors[i].r = D_00524778[i].r;
            quad->colors[i].g = D_00524778[i].g;
            quad->colors[i].b = D_00524778[i].b;
            quad->colors[i].a = D_00524778[i].a;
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
        if (D_005382F1 < 5) {
            for (i = D_005382F1; i < 5; i++) {
                WIN_NormalDispON_OFF(&D_00538448[i], 0);
            }
        }
        for (i = 0; i < 5 && i < D_005382F1; i++) {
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
                    if (D_005382F1 >= 5) {
                        work->cursor = 4;
                        work->top = D_005382F1 - 5;
                    } else {
                        work->cursor = D_005382F1 - 1;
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
            if (work->top < D_005382F1 - 5) {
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
                    work->top = D_005382F1 - 5;
                }
                if (work->cursor != 4) {
                    SNDDRV_StartSound(0xFC);
                }
            } else if (work->cursor >= D_005382F1) {
                if (sys_padTrig[0] & 0x4000) {
                    work->cursor = 0;
                    work->top = 0;
                } else {
                    work->cursor = D_005382F1 - 1;
                }
                if (work->cursor != D_005382F1 - 1) {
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

/* from ovl/emov/work/port/func_0051C338.c */
/* Returns the address of a section of a global data file from its offset table (offset rounded down to 4 bytes). */
u8 *func_0051C338(void *data, s32 index)
{
    return (u8 *)data + (((u32 *)data)[(u8)index + 3] >> 2 << 2);
}

/* from ovl/emov/work/port/func_0051C358.c */
/* Game-data load screen task: loads the screen, asks for confirmation, checks the memory card, lists the files, reads the chosen one and closes. */
void func_0051C358(Task *task)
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
            func_00519170(0x6489);
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_00518F78(1);
            INFOW_Open(-1, NULL);
            work->state = 2;
        }
        break;
    case 2:
        if (func_00519120() == 1) {
            work->state = 3;
        }
        break;
    case 3:
        if (work->padOn == 1) {
            work->state = 4;
        }
        break;
    case 4:
        func_00519E88();
        INFOW_ChangeMessage(0x56, NULL);
        work->state = 5;
        break;
    case 5:
        if (func_00519EE0(&result) == 1) {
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
        ret = MC_GetInfo(&D_00537AE0, &D_00537AE4, &D_00537AE8);
        if (ret == 1) {
            if (D_00537AE0 == 2) {
                if (D_00537AE8 == 1) {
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
        if (MC_GetInfo(&D_00537AE0, NULL, NULL) == 1 && D_00537AE0 == 2) {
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
        ret = func_00519608();
        if (ret == 1) {
            if (D_005382F0 == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 2;
                work->nextState = 0xB;
                work->state = 0x14;
            } else {
                func_00519B50();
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
        D_005382F1 = 0x10;
        func_0051A420(0);
        INFOW_ChangeMessage(0x57, NULL);
        work->state = 0xD;
        break;
    case 13:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_0051A710();

            if (sel == 0) {
                file = func_0051A728();
                if (D_00537B00[file].unk0 == 0xFF) {
                    SNDDRV_StartSound(0xFD);
                    func_0051AA38();
                    MCW_OpenMcWindow(0xF);
                    work->nextState = 0xE;
                    work->state = 0x13;
                } else if (D_00537B00[file].unk0 != 0xFE) {
                    SNDDRV_StartSound(0xFD);
                    func_0051AA38();
                    D_00538787 = file;
                    strcpy(D_005371C8, D_00537DE0[file].path);
                    strcat(D_005371C8, D_00537DE0[file].path);
                    MC_InitSLSize();
                    MCW_OpenMcWindow(3);
                    work->nextState = 0xF;
                    work->state = 0x13;
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            } else if (sel == 1) {
                func_0051A5E0();
                INFOW_ChangeMessage(-1, NULL);
                work->state = 4;
            }
        } else if (ret == -1) {
            func_0051A5E0();
            INFOW_ChangeMessage(-1, NULL);
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x12;
        } else if (ret == -2) {
            func_0051A5E0();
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
                func_0051A748();
                MCW_CloseMcWindow();
                work->nextState = 0xD;
                work->retryState = 0x14;
                work->state = 0x15;
            }
        } else if (ret == -1) {
            func_0051A5E0();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        } else if (ret == -2) {
            func_0051A5E0();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        }
        break;
    case 15:
        handle = FIFO_GetHandle(0xD837);
        ret = MC_Read(D_005371C8, FIFO_GetAddress(handle), 0xF200);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            func_0051EBB8();
            SL_LAST_SAVE->slot = D_00537DE0[D_00538787].slot;
            head = &D_00537B00[D_00538787];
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
            func_0051A5E0();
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
            func_0051A5E0();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x16;
            work->state = 0x14;
        }
        break;
    case 17:
        if (MCW_GetMcWindowKey() != -1) {
            func_0051A5E0();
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
        func_00518F78(0);
        INFOW_Close();
        work->state = 0x17;
        break;
    case 23:
        if (func_00519120() == 1 && INFOW_IsEnd() == 1) {
            func_00519520();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 1;
            work->state = 0x1A;
        }
        break;
    case 24:
        func_00518F78(0);
        INFOW_Close();
        work->state = 0x19;
        break;
    case 25:
        if (func_00519120() == 1 && INFOW_IsEnd() == 1) {
            func_00519520();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 2;
            work->state = 0x1A;
        }
        break;
    }
}

/* from ovl/emov/work/port/func_0051CCB8.c */
/* Task of the "save your progress?" confirmation: builds its bars, lines and cursor, moves the cursor and reports Yes/No. */
void func_0051CCB8(Task *task)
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

/* from ovl/emov/work/port/func_0051D310.c */
/* Game-data save screen task: loads the screen, asks for confirmation, checks/formats the memory card, lists the files, writes the chosen one and closes. */
void func_0051D310(Task *task)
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
            func_00519170(0x6489);
            FIFO_LockMemory(FIFO_GetHandle(DISC_GetFifoId(0x648A)));
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_0051EA68();
            func_00518F78(1);
            INFOW_Open(-1, NULL);
            work->unk0 = 3;
        }
        break;
    case 3:
        if (func_00519120() == 1) {
            work->unk0 = 4;
        }
        break;
    case 4:
        if (work->padOn == 1) {
            work->unk0 = 5;
        }
        break;
    case 5:
        func_00519E88();
        INFOW_ChangeMessage(0x32, NULL);
        work->unk0 = 6;
        break;
    case 6:
        if (func_00519EE0(&result) == 1) {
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
        ret = MC_GetInfo(&D_00537AE0, &D_00537AE4, &D_00537AE8);
        if (ret == 1) {
            if (D_00537AE0 == 2) {
                if (D_00537AE8 == 1) {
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
        if (MC_GetInfo(&D_00537AE0, NULL, NULL) == 1 && D_00537AE0 == 2) {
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
        ret = func_00519608();
        if (ret == 1) {
            func_00519B50();
            MCW_CloseMcWindow();
            work->nextState = 0x10;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            work->unk0 = 8;
        }
        break;
    case 14:
        if (MC_GetInfo(&D_00537AE0, &D_00537AE4, &D_00537AE8) == 1) {
            work->unk0 = 0xF;
        }
        break;
    case 15:
        ret = func_00519608();
        if (ret == 1) {
            func_00519B50();
            work->unk0 = 0x10;
        } else if (ret == -1) {
            work->unk0 = 0xE;
        }
        break;
    case 16:
        D_005382F1 = 0x10;
        func_0051A420(1);
        INFOW_ChangeMessage(0x33, NULL);
        work->unk0 = 0x12;
        break;
    case 17:
        func_0051A748();
        work->unk0 = 0x12;
        break;
    case 18:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_0051A710();

            if (sel == 0) {
                SNDDRV_StartSound(0xFD);
                MC_InitSLSize();
                file = func_0051A728();
                D_00538787 = file;
                if (D_00537B00[file].unk0 == 0xFE) {
                    if (D_00537AE4 >= 0x5EU) {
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
                func_0051AA38();
            } else if (sel == 1) {
                func_0051A5E0();
                INFOW_ChangeMessage(-1, NULL);
                work->unk0 = 5;
            }
        } else if (ret == -1) {
            func_0051A5E0();
            INFOW_ChangeMessage(-1, NULL);
            MCW_OpenMcWindow(0);
            work->nextState = 8;
            work->unk0 = 0x1C;
        } else if (ret == -2) {
            func_0051A5E0();
            INFOW_ChangeMessage(-1, NULL);
            MCW_OpenMcWindow(1);
            work->nextState = 9;
            work->unk0 = 0x1C;
        }
        break;
    case 19:
        if (MCW_GetMcWindowKey() != -1) {
            func_0051A5E0();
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
            func_0051A5E0();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_0051A5E0();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 21:
        ret = func_0051DE40(0, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            D_00538787 = D_00538786;
            SL_LAST_SAVE->slot = D_00537DE0[D_00538787].slot;
            head = &D_00537B00[D_00538787];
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
            func_0051A5E0();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 9;
            work->unk0 = 0x1D;
        }
        break;
    case 22:
        if (MCW_GetMcWindowKey() != -1) {
            func_0051A5E0();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x1F;
            work->unk0 = 0x1D;
        }
        break;
    case 23:
    case 24:
        if (MCW_GetMcWindowKey() != -1) {
            func_0051A5E0();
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
            func_0051A5E0();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_0051A5E0();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 26:
        ret = func_0051DE40(1, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            SL_LAST_SAVE->slot = D_00537DE0[D_00538787].slot;
            head = &D_00537B00[D_00538787];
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
            func_0051A5E0();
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
        func_00518F78(0);
        INFOW_Close();
        work->unk0 = 0x20;
        break;
    case 32:
        ret = func_00519120();
        if (ret == 1) {
            s32 end = INFOW_IsEnd();

            if (end == ret) {
                func_00519520();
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
        func_00518F78(0);
        INFOW_Close();
        work->unk0 = 0x22;
        break;
    case 34:
        if (func_00519120() == 1 && INFOW_IsEnd() == 1) {
            func_00519520();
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

/* from ovl/emov/work/port/func_0051DE40.c */
/* Game-data save state machine: builds the save directory name, removes an old save, makes the directory and
   writes icon.sys, user.ico, the game data and the file header. Returns 0 while busy, 1 when done, -1 on an
   error and -2 when there is no card. */
s32 func_0051DE40(s32 overwrite, s16 arg1, s16 arg2)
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

    switch (D_005247CC) {
    case 0:
        if (overwrite == 0) {
            D_00538786 = D_005376C0 = func_0051A728();
            sprintf(number, "%04d", D_005376C0);
            strcpy(D_005382B0, "/");
            strcat(D_005382B0, "BASLUS-21270G");
            strcat(D_005382B0, number);
            D_005247CC = 7;
        } else {
            file = func_0051A728();
            D_005376C0 = D_00537DE0[(u8)file].slot;
            sprintf(number, "%04d", D_005376C0);
            strcpy(D_005382B0, "/");
            strcat(D_005382B0, "BASLUS-21270G");
            strcat(D_005382B0, number);
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, "/*");
            D_005247CC = 1;
        }
        break;
    case 1:
        ret = MC_GetDir(D_00537680, 6, D_00537280);
        if (ret > 0) {
            D_005247CC = 8;
        } else if (ret == -3) {
            D_005247CC = 7;
        } else if (ret == -4) {
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, "/");
            strcat(D_00537680, "icon.sys");
            D_005247CC = 2;
        } else if (ret == -1) {
            D_005247CC = 0;
            return -1;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        break;
    case 2:
        ret = MC_Delete(D_00537680);
        if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        if (ret != 0) {
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, "/");
            strcat(D_00537680, "user.ico");
            D_005247CC = 3;
        }
        break;
    case 3:
        ret = MC_Delete(D_00537680);
        if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        if (ret != 0) {
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, D_005382B0);
            D_005247CC = 4;
        }
        break;
    case 4:
        ret = MC_Delete(D_00537680);
        if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        if (ret != 0) {
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, "/");
            strcat(D_00537680, "pad.bin");
            D_005247CC = 5;
        }
        break;
    case 5:
        ret = MC_Delete(D_00537680);
        if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        if (ret != 0) {
            D_005247CC = 6;
        }
        break;
    case 6:
        ret = MC_Delete(D_005382B0);
        if (ret == 1) {
            D_005247CC = 7;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 7:
        ret = MC_MkDir(D_005382B0);
        if (ret == 1) {
            D_005247CC = 8;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 8:
        memset(&D_00537700, 0, 0x3C4);
        strcpy(D_00537700.Head, "PS2D");
        strcpy(D_00537700.TitleName, "\x82\x6C\x82\x72\x81\x40\x82\x72\x82\x60\x82\x66\x82\x60");
        strcat(D_00537700.TitleName, "\x82\x65\x82\x68\x82\x6B\x82\x64\x81\x40\x81\x6D");
        strcat(D_00537700.TitleName, digits[(D_005376C0 + 1) / 10]);
        strcat(D_00537700.TitleName, digits[(D_005376C0 + 1) % 10]);
        strcat(D_00537700.TitleName, "\x81\x6E\x81\x40");
        if ((u8)(GAME_SYS_WORK->playHour / 10) != 0) {
            strcat(D_00537700.TitleName, digits[GAME_SYS_WORK->playHour / 10]);
        }
        strcat(D_00537700.TitleName, digits[GAME_SYS_WORK->playHour % 10]);
        strcat(D_00537700.TitleName, "\x81\x46");
        strcat(D_00537700.TitleName, digits[GAME_SYS_WORK->playMinute / 10]);
        strcat(D_00537700.TitleName, digits[GAME_SYS_WORK->playMinute % 10]);
        D_00537700.OffsLF = 0xE;
        D_00537700.TransRate = 0x60;
        memcpy(D_00537700.BgColor, bgColor, sizeof(bgColor));
        memcpy(D_00537700.LightDir, lightDir, sizeof(lightDir));
        memcpy(D_00537700.LightColor, lightColor, sizeof(lightColor));
        memcpy(D_00537700.Ambient, ambient, sizeof(ambient));
        strcpy(D_00537700.FnameView, "user.ico");
        strcpy(D_00537700.FnameCopy, "user.ico");
        strcpy(D_00537700.FnameDel, "user.ico");
        strcpy(D_00537680, D_005382B0);
        strcat(D_00537680, "/");
        strcat(D_00537680, "icon.sys");
        D_005247CC = 9;
        break;
    case 9:
        ret = MC_GetDir(D_00537680, 1, D_00537240);
        if (ret == 1) {
            D_005247CC = 0xA;
        } else if (ret == -4 || ret == -3) {
            D_005247CC = 0xB;
        } else if (ret == -1) {
            D_005247CC = 0;
            return -1;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        break;
    case 10:
        ret = MC_Delete(D_00537680);
        if (ret == 1) {
            D_005247CC = 0xB;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 11:
        ret = MC_Write(D_00537680, (u8 *)&D_00537700, 0x3C4);
        if (ret == 1) {
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, "/");
            strcat(D_00537680, "user.ico");
            D_005247CC = 0xC;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 12:
        ret = MC_GetDir(D_00537680, 1, D_00537240);
        if (ret == 1) {
            D_005247CC = 0xD;
        } else if (ret == -4 || ret == -3) {
            D_005247CC = 0xE;
        } else if (ret == -1) {
            D_005247CC = 0;
            return -1;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        break;
    case 13:
        ret = MC_Delete(D_00537680);
        if (ret == 1) {
            D_005247CC = 0xE;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 14:
        handle = FIFO_GetHandle(DISC_GetFifoId(0x648A));
        ret = MC_Write(D_00537680, data = FIFO_GetAddress(handle), 0x6A96);
        if (ret == 1) {
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, D_005382B0);
            D_005247CC = 0xF;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 15:
        ret = MC_GetDir(D_00537680, 1, D_00537240);
        if (ret == 1) {
            D_005247CC = 0x10;
        } else if (ret == -4 || ret == -3) {
            D_005247CC = 0x11;
        } else if (ret == -1) {
            D_005247CC = 0;
            return -1;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        break;
    case 16:
        ret = MC_Delete(D_00537680);
        if (ret == 1) {
            D_005247CC = 0x11;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 17:
        handle = FIFO_GetHandle(0xD837);
        ret = MC_Write(D_00537680, data = FIFO_GetAddress(handle), 0xF200);
        if (ret == 1) {
            D_00538280.unk0 = *(u8 *)0x01FDE88E;
            strcpy(D_00538280.unk1, (char *)0x01FDE880);
            strcpy(D_00538280.unkF, (char *)0x01FDEDA8);
            D_00538280.unk21 = GAME_SYS_WORK->playHour;
            D_00538280.unk22 = GAME_SYS_WORK->playMinute;
            D_00538280.unk23 = GAME_SYS_WORK->playSecond;
            D_00538280.unk26 = arg2;
            D_00538280.unk24 = arg1;
            sceCdReadClock(&clock);
            D_00538280.unk28 = clock.year;
            D_00538280.unk29 = clock.month;
            D_00538280.unk2A = clock.day;
            D_00538280.unk2B = clock.hour;
            D_00538280.unk2C = clock.minute;
            D_00538280.unk2D = clock.second;
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, "/");
            strcat(D_00537680, "pad.bin");
            D_005247CC = 0x12;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 18:
        ret = MC_GetDir(D_00537680, 1, D_00537240);
        if (ret == 1) {
            D_005247CC = 0x13;
        } else if (ret == -4 || ret == -3) {
            D_005247CC = 0x14;
        } else if (ret == -1) {
            D_005247CC = 0;
            return -1;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        break;
    case 19:
        ret = MC_Delete(D_00537680);
        if (ret == 1) {
            D_005247CC = 0x14;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 20:
        ret = MC_Write(D_00537680, (u8 *)&D_00538280, 0x400);
        if (ret == 1) {
            D_005247CC = 0;
            return 1;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    }
    return 0;
}

/* from ovl/emov/work/port/func_0051EA68.c */
/* Builds the save file image: compresses the global data, then scrambles it with a key made from the clock; returns the image. */
u8 *func_0051EA68(void)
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
    CE_CmpData(D_00524348, (u8 *)0x01FDD000, packed);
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

/* from ovl/emov/work/port/func_0051EBB8.c */
/* Unpacks the loaded save file image: unscrambles it, expands it into the global data and fixes up a few fields. */
void func_0051EBB8(void)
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
    CE_ExtData(D_00524348, packed, (u8 *)0x01FDD000);
    SL_LAST_SAVE->unk25AE = SL_LAST_SAVE->unk25AD;
    SL_LAST_SAVE->unk2870 = -1;
    SL_LAST_SAVE->unk2D22 = 1;
    FIFO_UnLockMemory(FIFO_GetHandle(0xD836));
    FIFO_UnLockMemory(FIFO_GetHandle(0xD838));
}

/* from ovl/emov/work/port/func_0051ECA8.c */
/* Returns the index of the valid save file with the newest time stamp. */
s32 func_0051ECA8(void)
{
    s32 newest;
    s32 i;

    newest = 0;
    for (i = 1; i < 16; i++) {
        if (D_00537DE0[i].slot == 0xFF) {
            continue;
        }
        if (D_00537B00[i].unk0 == 0xFF) {
            continue;
        }
        if (D_00537DE0[newest].year < D_00537DE0[i].year) {
            newest = i;
        } else if (D_00537DE0[newest].year == D_00537DE0[i].year) {
            if (D_00537DE0[newest].month < D_00537DE0[i].month) {
                newest = i;
            } else if (D_00537DE0[newest].month == D_00537DE0[i].month) {
                if (D_00537DE0[newest].day < D_00537DE0[i].day) {
                    newest = i;
                } else if (D_00537DE0[newest].day == D_00537DE0[i].day) {
                    if (D_00537DE0[newest].hour < D_00537DE0[i].hour) {
                        newest = i;
                    } else if (D_00537DE0[newest].hour == D_00537DE0[i].hour) {
                        if (D_00537DE0[newest].min < D_00537DE0[i].min) {
                            newest = i;
                        } else if (D_00537DE0[newest].min == D_00537DE0[i].min) {
                            if (D_00537DE0[newest].sec < D_00537DE0[i].sec) {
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

/* from ovl/emov/work/port/MCW_OpenMcWindow.c */
/* Opens the memory card message window for the given message. */
void MCW_OpenMcWindow(s32 message)
{
    McWinWork *work;

    D_00538800 = SYS_RgstTask(func_0051EF70, 0x20, 0xFF);
    work = (McWinWork *)D_00538800->state;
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

/* from ovl/emov/work/port/MCW_OpenMcWindowIsEnd.c */
/* Returns 1 once the memory card window has finished opening. */
s32 MCW_OpenMcWindowIsEnd(void)
{
    McWinWork *work = (McWinWork *)D_00538800->state;

    return work->unk1D == 1;
}

/* from ovl/emov/work/port/MCW_CloseMcWindow.c */
/* Starts closing the memory card window. */
void MCW_CloseMcWindow(void)
{
    McWinWork *work = (McWinWork *)D_00538800->state;

    work->state = 2;
    work->unk1D = 2;
}

/* Deletes the memory card window task once it reaches its final state. */
s32 MCW_CloseMcWindowIsEnd(void)
{
    McWinWork *work = (McWinWork *)D_00538800->state;

    if (work->state == 3) {
        SYS_DelTask(D_00538800);
        D_00538800 = NULL;
        return 1;
    }
    return 0;
}

/* Returns the key recorded by the memory card window. */
s32 MCW_GetMcWindowKey(void)
{
    return ((McWinWork *)D_00538800->state)->key;
}

/* from ovl/emov/work/port/func_0051EF70.c */
/* Task of the memory card message window: builds the frame, the Yes/No cursor and the progress bar, prints the
   message, handles the confirm / Yes-No input or advances the progress bar, and removes the prims on close. */
void func_0051EF70(Task *task)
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
        D_00538808.unk0 = 3;
        D_00538808.unk4 = 0x6BF;
        D_00538808.unk8 = 0x50;
        D_00538808.unkC = work->unk10;
        D_00538808.unk10 = 0x160;
        D_00538808.unk14 = work->unk14;
        D_00538808.unk18 = 0xFF;
        D_00538808.unk1C = 0xFF;
        D_00538808.unk20 = 0xD;
        D_00538808.unk38 = D_00538848;
        D_00538808.unk3C = D_00538890;
        WIN_NormalDrawInit(&D_00538808);
        WIN_NormalDraw(&D_00538808);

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

/* from ovl/emov/work/port/WINCMN_GetMergeFileAdr.c */
/* Returns the address of entry `index` inside a merged file. */
void *WINCMN_GetMergeFileAdr(void *file, s32 index)
{
    return (u8 *)file + func_0051FA40(file, index);
}

/* from ovl/emov/work/port/func_0051FA40.c */
/* Returns the offset of entry `index` from a merged file's header table. */
s32 func_0051FA40(void *file, s32 index)
{
    return ((s32 *)file)[index + 3];
}

/* from ovl/emov/work/port/WINCMN_GetCharaName.c */
/* Copies the name of a character into `dst`. */
void WINCMN_GetCharaName(u8 charaNo, char *dst)
{
    u8 *chara;

    func_0(charaNo, &chara);
    strcpy(dst, (char *)(0x01FDE880 + chara[0] * 0x78));
}

/* from ovl/emov/work/port/WINCMN_GetZeneiNum.c */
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

/* from ovl/emov/work/port/WINCMN_GetKoeiNum.c */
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

/* from ovl/emov/work/port/WINCMN_GetTekiNum.c */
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

/* from ovl/emov/work/port/WINCMN_GetKetasu.c */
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

/* from ovl/emov/work/port/WINCMN_DelTexture.c */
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

/* from ovl/emov/work/port/WINCMN_GetCharaStatus.c */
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

/* from ovl/emov/work/port/WINCMN_GetMSStatus.c */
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

/* from ovl/emov/work/port/WINCMN_GetTechnicSortList.c */
/* Sorts a list of technique numbers into ascending order. */
void WINCMN_GetTechnicSortList(u16 *list, s32 num)
{
    if (num >= 2) {
        func_0051FEE0(list, 0, num - 1);
    }
}

/* from ovl/emov/work/port/WINCMN_GetBstSortList.c */
/* Sorts a list of character numbers by sort key, then by number among equal keys. */
void WINCMN_GetBstSortList(u16 *list, s32 num)
{
    s32 i;
    u16 a;
    u16 b;

    if (num >= 2) {
        func_00520010(list, 0, num - 1);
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

/* from ovl/emov/work/port/func_0051FEE0.c */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_0051FEE0(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_0051FF58(list, left, right);
        func_0051FEE0(list, left, mid - 1);
        func_0051FEE0(list, mid + 1, right);
    }
}

/* from ovl/emov/work/port/func_0051FF58.c */
/* Quicksort partition of a u16 list in ascending order; returns the pivot's final index. */
s32 func_0051FF58(u16 *list, s32 lo, s32 hi)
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

/* from ovl/emov/work/port/func_00520010.c */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_00520010(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_00520088(list, left, right);
        func_00520010(list, left, mid - 1);
        func_00520010(list, mid + 1, right);
    }
}

/* from ovl/emov/work/port/func_00520088.c */
/* Quicksort partition step by character sort key: pivot is list[hi], returns its final index. */
s32 func_00520088(u16 *list, s32 lo, s32 hi)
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

/* from ovl/emov/work/port/WINCMN_drawLinkF4.c */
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

/* from ovl/emov/work/port/WINCMN_drawLinkG4.c */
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

/* from ovl/emov/work/port/WINCMN_drawLinkFT4.c */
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

/* from ovl/emov/work/port/WINCMN_drawLinkGT4.c */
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

/* from ovl/emov/work/port/WINCMN_DrawF4.c */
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

/* from ovl/emov/work/port/WINCMN_DrawG4.c */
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

/* from ovl/emov/work/port/WINCMN_DrawFT4.c */
/* Sets up a textured window sprite prim: tinted colour, position and priority. */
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

/* from ovl/emov/work/port/WINCMN_DrawGT4.c */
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

/* from ovl/emov/work/port/WINCMN_SetUVWH_NO.c */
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

/* from ovl/emov/work/port/WINCMN_SetUVWH_NO_LeftShift.c */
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

/* from ovl/emov/work/port/WINCMN_CursorPosShusei1.c */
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

/* from ovl/emov/work/port/WINCMN_CursorPosShusei2.c */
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

/* from ovl/emov/work/port/WINCMN_SetMSStatus.c */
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

/* from ovl/emov/work/port/WINCMN_SetCharaStatus.c */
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

/* from ovl/emov/work/port/WIN_TitleScrollDrawInit.c */
/* Creates the prims of a window with a title bar and a scroll bar. */
void WIN_TitleScrollDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_00522118(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_005222C8(param->unk3C + 0x1E, param->unk10, param->unk14);
    func_005224A0(param->unk38 + 0x48, param->unk24, param->unk28, param->unk2C, param->unk30, param->unk10);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 11;
    init.unk14 = D_00525C18;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/emov/work/port/WIN_TitleDrawInit.c */
/* Creates the prims of a window with a title bar. */
void WIN_TitleDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_00522118(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_005222C8(param->unk3C + 0x1E, param->unk10, param->unk14);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 8;
    init.unk14 = D_00525C28;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/emov/work/port/WIN_ScrollDrawInit.c */
/* Creates the prims of a window with a scroll bar. */
void WIN_ScrollDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_00522118(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_005224A0(param->unk38 + 0x48, param->unk24, param->unk28, param->unk2C, param->unk30, param->unk10);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 8;
    init.unk14 = D_00525C38;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/emov/work/port/WIN_NormalDrawInit.c */
/* Creates the prims of a plain window frame. */
void WIN_NormalDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_00522118(param->unk38, param->unk3C, param->unk10, param->unk14);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 5;
    init.unk14 = D_00525C30;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/emov/work/port/WIN_TitleScrollDraw.c */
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
        switch (D_00525C18[typeNo]) {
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

/* from ovl/emov/work/port/WIN_TitleDraw.c */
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
        switch (D_00525C28[typeNo]) {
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

/* from ovl/emov/work/port/WIN_ScrollDraw.c */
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
        switch (D_00525C38[typeNo]) {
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

/* from ovl/emov/work/port/WIN_NormalDraw.c */
/* Updates the five prims of a normal window: position (centre of the window), brightness, alpha and priority. */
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
        switch (D_00525C30[typeNo]) {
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

/* from ovl/emov/work/port/WIN_TitleScrollDispON_OFF.c */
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
        switch (D_00525C18[typeNo]) {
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

/* from ovl/emov/work/port/WIN_NormalDispON_OFF.c */
/* Shows or hides the five draw prims of a normal window. */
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
        switch (D_00525C30[typeNo]) {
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

/* from ovl/emov/work/port/WIN_NormalDrawEnd.c */
/* Unlinks the five draw prims of a normal window. */
void WIN_NormalDrawEnd(WinNormalParam *param)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        B3D_UnLink2DDrawPrim(param->unk4 + i);
    }
}

/* from ovl/emov/work/port/func_00522118.c */
/* Fills the prim definitions of a plain window: gradient background and the four frame edges. */
void func_00522118(WincmnLinkF4 *frame, WincmnLinkG4 *back, s32 width, s32 height)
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

/* from ovl/emov/work/port/func_005222C8.c */
/* Fills the prim definitions of a window title bar: the gradient bar and its upper and lower trim. */
void func_005222C8(WincmnLinkG4 *bar, s32 width, s32 height)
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

/* from ovl/emov/work/port/func_005224A0.c */
/* Fills the prim definitions of a window scroll bar: frame, trough and the thumb sized by shown/total. */
void func_005224A0(WincmnLinkF4 *part, s32 y, s32 height, s32 shown, s32 total, s32 width)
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

/* from ovl/emov/work/port/WIN_DrawInit.c */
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

/* from ovl/emov/work/port/WIN_Draw.c */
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

/* from ovl/emov/work/port/WIN_PadNyuryoku1.c */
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

/* from ovl/emov/work/port/WIN_PadNyuryoku2.c */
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

/* from ovl/emov/work/port/WIN_DrawCursor1.c */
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

/* from ovl/emov/work/port/WIN_DrawCursor2.c */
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

/* from ovl/emov/work/port/WIN_CursorAnim.c */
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
