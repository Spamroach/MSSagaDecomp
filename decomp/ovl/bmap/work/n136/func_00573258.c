#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 MakeMS_Close(void);
extern s32 MakeMS_Reflesh(void);
extern void MakeMS_SceneSetModel(s8 scene);
extern void MakeMS_LightDispOFF(void);
extern void func_00573508(void);
extern Task *D_0059ABA0;
extern u16 D_0059ABA8;
extern void (*D_0059ABB0[])(s32 unitNo);
extern B3dV3d D_005A51F8;
extern B3dV3d D_005A5208;
extern s32 D_006573A0;
extern s32 D_006573A4;
extern s32 D_006573A8;
extern s32 D_006573AC;
extern s32 D_006573B0;
extern s32 D_006573B4;
extern s32 D_006573B8;
extern s32 D_006573EC;
/* code */
/* MS viewer task: shows the model once built, turns it with the right stick, applies unit changes and refreshes, closes, and prints the title. */
void func_00573258(Task *task)
{
    B3dModel *model = B3D_GetModel(3);

    if (D_006573BC == 1) {
        if (MakeMS_GetStat() == 1 && D_006573A0 == -1) {
            if (D_006573A8 != 0) {
                func_00573508();
                model->unk8 = 7;
                D_006573B4 = 1;
                D_006573A8 = 0;
            }
            model->unkE |= 1;
            MakeMS_SceneSetModel(7);
        }
        if (D_006573A8 == 0 && D_006573B0 != 0) {
            model = B3D_GetModel(3);
            B3D_RotateObject(model->matrix, &D_005A5208, &D_005A51F8, (f32)sys_padR3X[0] * 0.0078125f * 4.0f / 360.0f, 0);
        }
        if (D_006573A0 != -1) {
            model->unkE &= ~1;
            MakeMS_LightDispOFF();
            D_0059ABB0[D_006573A0](D_006573A4);
            D_006573A0 = -1;
        } else if (D_006573AC == 1) {
            MakeMS_Reflesh();
            D_006573AC = 0;
        }
        if (D_006573B4 != 0) {
            func_00573508();
            D_006573B4 = 0;
        }
        if (D_006573B8 != 0) {
            MakeMS_Close();
            D_006573B8 = 0;
            D_006573BC = 2;
        }
    } else if (D_006573BC == 2) {
        if (MakeMS_GetStat() == 0) {
            SYS_DelTask(D_0059ABA0);
            D_006573BC = 0;
        }
    }
    FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0);
    FSF_SetFontColor(0x18, 0x2B, 0x1A, 0xFF);
    FSF_ChangeCamera(D_006573EC);
    FSF_SetFont(1);
    FSF_SetPriority(D_0059ABA8 + 6);
    FSF_MoveFocus(1, 427.0f, 391.0f);
    FSF_SetFontScale(0.5f);
    FSF_FlagOn(0x4000);
    FSF_SetTiming(0);
    FSF_Print("CUSTOMIZE VIEWER");
}
