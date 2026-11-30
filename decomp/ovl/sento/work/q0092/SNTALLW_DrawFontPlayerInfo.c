#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void WINCMN_GetCharaStatus(u8 charaNo, s8 *list);
extern void WINCMN_GetMSStatus(u8 msNo, s8 *list);
extern char *sntwin_chStatusStr[];
extern char *sntwin_msStatusStr[];
/* code */
/* Prints one party member's line of the all-units window: MS and pilot names, HP (coloured by how low it is), TP, EN and the pilot and MS status effects. */
void SNTALLW_DrawFontPlayerInfo(s32 id, f32 x, f32 y)
{
    s8 status[0x10];
    MikataData data;
    u32 param[8];
    s32 value;
    s32 i;

    ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0, (s32 *)param, 0);
    FSF_SetFont(1);
    FSF_MoveFocus(1, x + 1.0f, y + 2.0f);
    RpgNaibu_GetMikataData(id, (void **)&data);
    FSF_Print("%s", data.msRec);
    FSF_MoveFocus(1, x + 1.0f, y + 22.0f);
    FSF_Print("%s", data.charRec);
    if (param[0] == 0) {
        FSF_SetFontColor(0x80, 0x80, 0x80, 0xFF);
    } else if (param[0] <= param[1] / 3) {
        FSF_SetFontColor(0xFF, 0x80, 0, 0xFF);
    } else {
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    }
    FSF_MoveFocus(1, x + 125.0f, y + 2.0f);
    FSF_Print("HP");
    FSF_SetRegion(0x93, 0x20, 1);
    FSF_MoveFocus(1, x + 147.0f, y + 2.0f);
    FSF_PrintNum(param[0], 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, x + 184.0f, y + 2.0f);
    FSF_Print("/");
    FSF_SetRegion(0xC6, 0x20, 1);
    FSF_MoveFocus(1, x + 198.0f, y + 2.0f);
    FSF_PrintNum(param[1], 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);

    FSF_MoveFocus(1, x + 125.0f, y + 22.0f);
    FSF_Print("TP");
    value = Naibu_GetNowTp(id);
    FSF_SetRegion(0x93, 0x20, 1);
    FSF_MoveFocus(1, x + 155.0f, y + 22.0f);
    FSF_PrintNum(value, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, x + 184.0f, y + 22.0f);
    FSF_Print("/");
    value = Naibu_GetMaxTp(id);
    FSF_SetRegion(0xC6, 0x20, 1);
    FSF_MoveFocus(1, x + 206.0f, y + 22.0f);
    FSF_PrintNum(value, 0x4000);
    FSF_SetRegion(0, 0, 0);

    value = SentoNaibu_GetNowCharge(id);
    FSF_MoveFocus(1, x + 466.0f, y + 2.0f);
    FSF_Print("EN");
    FSF_SetRegion(0x1D2, 0x10, 1);
    FSF_MoveFocus(1, x + 466.0f, y + 22.0f);
    FSF_PrintNum(value, 0x4000);
    FSF_SetRegion(0, 0, 0);

    WINCMN_GetCharaStatus(id, status);
    FSF_MoveFocus(1, x + 238.0f, y + 22.0f);
    for (i = 0; i < 4; i++) {
        if (status[i] == -1) {
            break;
        }
        FSF_Print("%s", sntwin_chStatusStr[status[i]]);
    }
    WINCMN_GetMSStatus(id, status);
    FSF_MoveFocus(1, x + 238.0f, y + 2.0f);
    for (i = 0; i < 6; i++) {
        if (status[i] == -1) {
            break;
        }
        FSF_Print("%s", sntwin_msStatusStr[status[i]]);
    }
}
