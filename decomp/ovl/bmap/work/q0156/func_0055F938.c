#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapUnitTemplate { char name[0x12]; u8 unk12[3]; u8 pad15; u16 sobi[6]; u16 parts[6]; u16 weapons[4]; u8 partCol[6]; u8 weaponCol[2]; u8 subCol[3]; u8 pad41[3]; s32 unk44[2]; } BmapUnitTemplate;
extern BmapUnitTemplate D_00596DA8[];
typedef struct BmapCharaUnit { char name[0x12]; u8 unk12[3]; u8 unk15; u16 unk16[5]; u8 gridW; u8 gridH; GlbPartEntry sobi[6]; GlbPartEntry sobiPos[6]; u16 parts[6]; u16 weapons[4]; u8 partCol[6]; u8 weaponCol[2]; u8 subCol[3]; u8 pad71[3]; s32 unk74[2]; } BmapCharaUnit;
extern u8 glb_wset[][2];
extern u8 D_6C2BF0[][8];
extern char *strcpy(char *dst, const char *src);
/* code */
/* Builds character unit charaNo from unit template tmplNo: copies name, parts and equipment, lays the equipment out on the 8x8 grid and updates the sortie record. */
void func_0055F938(s32 charaNo, s32 tmplNo)
{
    BmapCharaUnit *unit = (BmapCharaUnit *)&GLB_DATA->unk1DA8[charaNo];
    BmapUnitTemplate *tmpl = &D_00596DA8[tmplNo];
    u8 grid[8][8];
    s32 i;
    s32 x;
    s32 y;
    s32 r;
    s32 bit;
    s32 ok;
    s32 placed;
    s32 shapeNo;
    u8 row;
    s32 cy;
    s32 cx;
    u8 slot;

    strcpy(unit->name, tmpl->name);
    for (i = 0; i < 3; i++) {
        unit->unk12[i] = tmpl->unk12[i];
    }
    unit->parts[0] = tmpl->parts[0];
    unit->parts[1] = tmpl->parts[1];
    unit->parts[2] = tmpl->parts[2];
    unit->parts[3] = tmpl->parts[3];
    unit->parts[4] = tmpl->parts[4];
    unit->parts[5] = tmpl->parts[5];
    unit->weapons[0] = tmpl->weapons[0];
    unit->weapons[1] = tmpl->weapons[1];
    unit->weapons[2] = tmpl->weapons[2];
    unit->weapons[3] = tmpl->weapons[3];
    unit->gridW = glb_wset[GLB_DATA->unk22FC[unit->parts[0]].unk20][0];
    unit->gridH = glb_wset[GLB_DATA->unk22FC[unit->parts[0]].unk20][1];
    for (i = 0; i < 6; i++) {
        unit->sobi[i].part = tmpl->sobi[i];
    }
    unit->partCol[0] = tmpl->partCol[0];
    unit->partCol[1] = tmpl->partCol[1];
    unit->partCol[2] = tmpl->partCol[2];
    unit->partCol[3] = tmpl->partCol[3];
    unit->partCol[4] = tmpl->partCol[4];
    unit->partCol[5] = tmpl->partCol[5];
    for (i = 0; i < 2; i++) {
        unit->weaponCol[i] = tmpl->weaponCol[i];
    }
    unit->subCol[0] = tmpl->subCol[0];
    unit->subCol[1] = tmpl->subCol[1];
    unit->subCol[2] = tmpl->subCol[2];
    for (i = 0; i < 2; i++) {
        unit->unk74[i] = tmpl->unk44[i];
    }
    for (i = 0; i < 6; i++) {
        GLB_SetCharaUnitSobiIchi((GlbCharaUnit *)unit, i);
    }
    GLB_SetCharaUnitExSobi((LdmsUnitModel *)unit);
    GLB_SetCharaUnitStatus((GlbCharaUnit *)unit);

    for (y = 0; y < 8; y++) {
        for (x = 7; x >= 0; x--) {
            grid[y][x] = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        if (unit->sobi[i].type == 0xFFFF || unit->sobi[i].part == 0xFFFF) {
            continue;
        }
        if (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[unit->sobi[i].part].unk20].unk1C == 0xFF) {
            continue;
        }
        placed = 0;
        for (y = 0; y < unit->gridH; y++) {
            for (x = 0; x < unit->gridW; x++) {
                shapeNo = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[unit->sobi[i].part].unk20].unk1C;

                ok = 1;
                for (r = 0; r < 8; r++) {
                    row = D_6C2BF0[shapeNo][r];
                    cy = y + r;
                    for (bit = 0; bit < 8; bit++) {
                        cx = bit + x;
                        if ((row >> (7 - bit)) & 1) {
                            if (GLB_DATA->unk1DA8[charaNo].unk20 - 1 < cx || GLB_DATA->unk1DA8[charaNo].unk21 - 1 < cy || grid[0][y * 8 + x + (r * 8 + bit)] != 0) {
                                ok = 0;
                                break;
                            }
                        }
                    }
                    if (!ok) {
                        break;
                    }
                }
                if (ok) {
                    unit->sobiPos[i].type = x;
                    unit->sobiPos[i].part = y;
                    for (r = 0; r < 8 && (cy = r + y) < 8; r++) {
                        for (bit = 0; bit < 8 && (cx = bit + x) < 8; bit++) {
                            if ((D_6C2BF0[shapeNo][r] >> (7 - bit)) & 1) {
                                grid[cy][cx] = 1;
                            }
                        }
                    }
                    placed = 1;
                    break;
                }
            }
            if (placed == 1) {
                break;
            }
        }
    }

    for (i = 0; (u32)i < 6; i++) {
        slot = GLB_DATA->unkB89[i];
        if (slot != 0xFF && GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0 == charaNo) {
            GLB_DATA->unkB90[slot].unk4 = unit->unk16[0];
            break;
        }
    }
}
