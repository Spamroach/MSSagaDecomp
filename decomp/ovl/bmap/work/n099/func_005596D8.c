#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPart { u8 unk0; u8 unk1; u8 unk2; u8 unk3; u8 unk4; u8 unk5; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; s16 unk14; s16 unk16; s16 unk18; } CptPart;
typedef struct CptModelSlot { u8 state; u8 cameraKind; u8 pad2; u8 unk3; u8 unk4; u8 unk5; s16 unk6; s16 unk8; u8 padA[2]; s32 model; s32 subModel; s32 camParam0; s32 camParam1; u8 pad1C[4]; CptPart part[4]; } CptModelSlot;
typedef struct CptWork { u8 cameraOwner[8]; CptModelSlot slot[5]; } CptWork;
extern Task *D_0063E248;
extern void func_00559B08(CptPart *part);
extern void func_00559C58(CptPart *part);
/* code */
/* Runs one monitor frame part: 1 = create its four 2D prims and pick the start corner, 2/3 = move in, 4 = shrink, 5 = remove the prims. */
void func_005596D8(CptPart *part)
{
    u16 width[2] = { 0x142, 0x40 };
    u8 red[2] = { 0x00, 0xF0 };
    u8 green[2] = { 0xFF, 0xF0 };
    u8 blue[2] = { 0x00, 0xF0 };
    u8 blend[2] = { 0x80, 0x81 };
    u8 mode[2] = { 1, 3 };
    B3d2DDrawPrim *prim;
    s32 id;
    s32 i;
    s32 offset;

    switch (part->unk0) {
    case 0:
        break;
    case 1:
        id = (u16)part->unk12;
        for (i = 0; i < 4; i++) {
            prim = B3D_Get2DDrawPrim(id);
            prim->unk8 = 0x8984;
            prim->unkC = part->unk18;
            prim->color.r = red[part->unk4];
            prim->pad1C[0] = red[part->unk4];
            prim->color.g = green[part->unk4];
            prim->pad1C[1] = green[part->unk4];
            prim->color.b = blue[part->unk4];
            prim->pad1C[2] = blue[part->unk4];
            prim->unkD = mode[part->unk4];
            prim->unkF = 3;
            prim->unk48 = 65535.0f;
            *(f32 *)prim->pad4C = 65535.0f;
            prim->unkE = blend[part->unk4];
            B3D_Link2DDrawPrim(id++);
        }
        part->unk14 = width[part->unk4];
        for (i = 0; i < 3; i++) {
            if (((CptWork *)D_0063E248->state)->cameraOwner[i] == 0xFF) {
                break;
            }
        }
        offset = (i == 3) ? 0x100 : 0;
        if (part->unk5 != 0) {
            if (part->unk1 == 0) {
                part->unk6 = part->unkA;
                part->unk8 = part->unk10 + offset;
            } else if (part->unk1 == 1) {
                part->unk6 = part->unkE;
                part->unk8 = part->unkC - offset;
            } else if (part->unk1 == 2) {
                part->unk6 = part->unkE + offset;
                part->unk8 = part->unk10;
            } else {
                part->unk6 = part->unkA - offset;
                part->unk8 = part->unkC;
            }
            part->unk0 = 2;
            part->unk3 = 0;
            part->unk2 = 0x82;
        } else {
            if (part->unk1 == 0) {
                part->unk6 = part->unkA;
                part->unk8 = part->unkC;
            } else if (part->unk1 == 1) {
                part->unk6 = part->unkE;
                part->unk8 = part->unk10;
            } else if (part->unk1 == 2) {
                part->unk6 = part->unkA;
                part->unk8 = part->unk10;
            } else {
                part->unk6 = part->unkE;
                part->unk8 = part->unkC;
            }
            part->unk0 = 3;
            part->unk3 = 2;
            part->unk2 = 2;
        }
        break;
    case 2:
        func_00559B08(part);
        func_00559C58(part);
        if (part->unk2 >= 3) {
            part->unk2 -= 0x10;
        }
        if (part->unk3 != 0) {
            part->unk0 = 3;
        }
        break;
    case 3:
        if (part->unk2 >= 3) {
            part->unk2 -= 0x10;
        }
        if (part->unk16 >= 0x40) {
            part->unk16 -= 8;
        }
        func_00559B08(part);
        func_00559C58(part);
        break;
    case 4:
        func_00559B08(part);
        func_00559C58(part);
        if (part->unk16 > 0x10) {
            part->unk16 -= 0x10;
        } else {
            part->unk0 = 5;
        }
        break;
    case 5:
        id = (u16)part->unk12;
        for (i = 0; i < 4; i++) {
            B3D_UnLink2DDrawPrim(id++);
        }
        part->unk0 = 0;
        break;
    }
}
