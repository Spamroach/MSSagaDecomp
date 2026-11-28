#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MakeMsWork { u16 stat; u16 unitNo; u8 readId; s8 cloned; u8 unk6; u8 unk7; u16 unk8[3][16]; u8 unk68[16]; s8 unk78[16]; u16 unk88[3][16]; u8 unkE8[16]; s16 unkF8[16]; s8 unk118[16]; } MakeMsWork;
extern Task *D_0059AB9C;
extern void func_00572748(MakeMsWork *work, u8 slot);
extern LdmsPartFile D_00599050[];
extern LdmsPartFile D_00599750[];
extern LdmsPartFile D_00599848[];
/* code */
/* Sets the MS model request from a character unit: body frame, weapons and option parts. */
s32 MakeMS_SetCharaUnitNo(s32 unitNo)
{
    MakeMsWork *work;
    GlbRec1DA8 *unit;
    s32 i;
    u16 no;
    u8 color;
    u8 kind;
    u16 ofs;

    if (unitNo >= 11) {
        PS2_SysError3("MKMS: MSNO ERROR", unitNo, 0, 0, 0);
    }
    work = (MakeMsWork *)D_0059AB9C->state;
    unit = &GLB_DATA->unk1DA8[unitNo];
    for (i = 0; i < 16; i++) {
        work->unk8[2][i] = 0xFFFF;
        work->unk88[2][i] = 0xFFFF;
        if (work->unk8[0][i] != 0xFFFF) {
            func_00572748(work, i);
            work->unk8[0][i] = 0xFFFF;
            work->unk88[0][i] = 0xFFFF;
        }
    }
    if (work->cloned == 0) {
        B3D_CloneModel(boneModelHandle, 3);
        work->cloned = 1;
    }
    work->unk8[2][0] = unit->unk52[0];
    work->unk88[2][0] = D_00599050[unit->unk52[0]].txdFileId + unit->unk66[0];
    work->unk8[2][1] = unit->unk52[5];
    work->unk88[2][1] = D_00599050[unit->unk52[5]].txdFileId + unit->unk66[5];
    work->unk8[2][2] = unit->unk52[4];
    work->unk88[2][2] = D_00599050[unit->unk52[4]].txdFileId + unit->unk66[4];
    work->unk8[2][3] = unit->unk52[3];
    work->unk88[2][3] = D_00599050[unit->unk52[3]].txdFileId + unit->unk66[3];
    if (unit->unk52[2] != 0xFFFF) {
        work->unk8[2][4] = unit->unk52[2];
        work->unk88[2][4] = D_00599050[unit->unk52[2]].txdFileId + unit->unk66[2];
    } else if (work->unk8[0][4] != 0xFFFF || work->unk8[1][4] != 0xFFFF) {
        work->unk88[2][4] = work->unk8[2][4] = 0xFFFE;
    }
    if (unit->unk52[1] != 0xFFFF) {
        work->unk8[2][5] = unit->unk52[1];
        work->unk88[2][5] = D_00599050[unit->unk52[1]].txdFileId + unit->unk66[1];
    } else if (work->unk8[0][5] != 0xFFFF || work->unk8[1][5] != 0xFFFF) {
        work->unk88[2][5] = work->unk8[2][5] = 0xFFFE;
    }
    for (i = 0; i < 4; i++) {
        if (unit->unk52[6 + i] != 0xFFFF && D_00599750[unit->unk52[6 + i] - 0x15F].fileId != -1) {
            /* the weapon info table (GLB_DATA->unkF6A8) as a plain address: indexing GLB_DATA directly splits the offset */
            kind = ((GlbRecF6A8 *)0x01FEC6A8)[GLB_DATA->unk22FC[unit->unk52[6 + i]].unk20].unk0;
            if (kind != 8 && kind != 10) {
                color = unit->unk66[6];
            } else {
                color = unit->unk66[7];
            }
            work->unk8[2][12 + i] = unit->unk52[6 + i];
            work->unk88[2][12 + i] = D_00599750[unit->unk52[6 + i] - 0x15F].txdFileId + color;
        } else if (work->unk8[0][12 + i] != 0xFFFF || work->unk8[1][12 + i] != 0xFFFF) {
            work->unk8[2][12 + i] = 0xFFFE;
            work->unk88[2][12 + i] = 0xFFFE;
        }
    }
    for (i = 0; i < 6; i++) {
        if (unit->unk22[i].part != 0xFFFF && unit->unk22[i].type >= 2 && unit->unk22[i].type != 5) {
            ofs = 0;
            color = 0;
            switch (unit->unk22[i].type) {
            case 2:
                color = unit->unk66[8];
                break;
            case 3:
                if (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[unit->unk22[i].part].unk20].unkF >= 0x1F
                    && GLB_DATA->unkBFA8[GLB_DATA->unk22FC[unit->unk22[i].part].unk20].unkF <= 0x22) {
                    if (work->unk8[0][6 + i] != 0xFFFF || work->unk8[1][6 + i] != 0xFFFF) {
                        work->unk8[2][6 + i] = 0xFFFE;
                        work->unk88[2][6 + i] = 0xFFFE;
                    }
                    continue;
                }
                color = unit->unk66[9];
                break;
            case 4:
                no = unit->unk22[i].part;
                if (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[no].unk20].unkF >= 0x1F
                    && GLB_DATA->unkBFA8[GLB_DATA->unk22FC[no].unk20].unkF <= 0x22) {
                    if (work->unk8[0][6 + i] != 0xFFFF || work->unk8[1][6 + i] != 0xFFFF) {
                        work->unk8[2][6 + i] = 0xFFFE;
                        work->unk88[2][6 + i] = 0xFFFE;
                    }
                    continue;
                }
                color = unit->unk66[10];
                ofs = (unit->unk22[i].part < 0x1B3) ? 0 : 0x1A1;
                break;
            }
            work->unk8[2][6 + i] = ofs + unit->unk22[i].part;
            work->unk88[2][6 + i] = D_00599848[unit->unk22[i].part + ofs - 0x19C].txdFileId + color;
        } else if (work->unk8[0][6 + i] != 0xFFFF || work->unk8[1][6 + i] != 0xFFFF) {
            work->unk8[2][6 + i] = 0xFFFE;
            work->unk88[2][6 + i] = 0xFFFE;
        }
    }
    work->unitNo = unitNo;
    work->stat = 1;
    if (work->unk8[0][0] == work->unk8[2][0]) {
        work->unk6 = 1;
    } else {
        work->unk6 = 0;
    }
    return 1;
}
