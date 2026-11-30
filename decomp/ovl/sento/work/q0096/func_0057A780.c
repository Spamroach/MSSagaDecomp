#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntanalysewEnemy { s16 hp; s8 msStatus[6]; s8 charaStatus[4]; s8 en; u8 padD; } SntanalysewEnemy;
extern SntanalysewEnemy D_00601708[5];
extern char *sntwin_chStatusStr[];
extern char *sntwin_msStatusStr[];
/* code */
/* Prints one enemy's line of the analyse window: MS name, HP (hidden until analysed), EN, status effects and special abilities. */
void func_0057A780(s32 id, f32 x, f32 y)
{
    void *data[3];
    s32 i;
    s32 analyse;
    s32 maxHp;

    FSF_SetFont(1);
    FSF_MoveFocus(1, x + 1.0f + 5.0f, y + 2.0f);
    RpgNaibu_GetTekiData(id, data);
    FSF_Print("%s", data[2]);
    FSF_MoveFocus(1, x + 125.0f, y + 2.0f);
    FSF_Print("HP");
    for (i = 0; i < 3; i++) {
        analyse = Naibu_GetMsTokushu(i, 0x1B);
        if (analyse == 1) {
            break;
        }
    }
    if (GLB_DATA->unk22463[GLB_DATA->unk12FB0[((GlbRec12F60 *)data[0])->unk0].unk2] == 1 || analyse == 1) {
        if (GLB_DATA->unk12FB0[((GlbRec12F60 *)data[0])->unk0].unk0 >= 8) {
            FSF_SetRegion(0x93, 0x20, 1);
            FSF_MoveFocus(1, x + 147.0f, y + 2.0f);
            FSF_Print("????");
            FSF_SetRegion(0, 0, 0);
            FSF_SetRegion(0xC6, 0x20, 1);
            FSF_MoveFocus(1, x + 198.0f, y + 2.0f);
            FSF_Print("????");
            FSF_SetRegion(0, 0, 0);
        } else {
            FSF_SetRegion(0x93, 0x20, 1);
            FSF_MoveFocus(1, x + 147.0f, y + 2.0f);
            FSF_PrintNum(D_00601708[id - 6].hp, 0x4000);
            FSF_SetRegion(0, 0, 0);
            maxHp = Naibu_GetMaxHp(id);
            FSF_SetRegion(0xC6, 0x20, 1);
            FSF_MoveFocus(1, x + 198.0f, y + 2.0f);
            FSF_PrintNum(maxHp, 0x4000);
            FSF_SetRegion(0, 0, 0);
        }
        FSF_MoveFocus(1, x + 184.0f, y + 2.0f);
        FSF_Print("/");
    } else {
        FSF_SetRegion(0x93, 0x20, 1);
        FSF_MoveFocus(1, x + 147.0f, y + 2.0f);
        FSF_Print("???");
        FSF_SetRegion(0, 0, 0);
    }
    FSF_MoveFocus(1, x + 466.0f, y + 2.0f);
    FSF_Print("EN");
    FSF_SetRegion(0x1D2, 0x10, 1);
    FSF_MoveFocus(1, x + 466.0f, y + 22.0f);
    FSF_PrintNum(D_00601708[id - 6].en, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, x + 238.0f, y + 22.0f);
    for (i = 0; i < 4 && D_00601708[id - 6].charaStatus[i] != -1; i++) {
        FSF_Print("%s", sntwin_chStatusStr[D_00601708[id - 6].charaStatus[i]]);
    }
    FSF_MoveFocus(1, x + 238.0f, y + 2.0f);
    for (i = 0; i < 6 && D_00601708[id - 6].msStatus[i] != -1; i++) {
        FSF_Print("%s", sntwin_msStatusStr[D_00601708[id - 6].msStatus[i]]);
    }
    FSF_MoveFocus(1, x + 6.0f, y + 22.0f);
    FSF_Print("SP");
    FSF_MoveFocus(1, x + 53.0f, y + 22.0f);
    if (GLB_DATA->unk22463[GLB_DATA->unk12FB0[((GlbRec12F60 *)data[0])->unk0].unk2] == 1 || analyse == 1) {
        if (((GlbRec1BAE8 *)data[2])->unk60 & 0x10) {
            FSF_Print("BeamPrf ");
        }
        if (((GlbRec1BAE8 *)data[2])->unk60 & 0x20) {
            FSF_Print("BltPrf ");
        }
        if (((GlbRec1BAE8 *)data[2])->unk60 & 0x40) {
            FSF_Print("MelPrf ");
        }
        if (((GlbRec1BAE8 *)data[2])->unk60 & 0x1C00) {
            FSF_Print("Slf-Rcvr");
        }
    } else {
        FSF_Print("???");
    }
}
