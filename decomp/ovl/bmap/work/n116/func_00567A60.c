#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MemberListWin { u8 closing; u8 alpha; u8 pad2; u8 disp; s16 x; s16 y; u16 w; u16 h; u8 padC[4]; u16 cursorY; u8 pad12[4]; u8 blink; u8 scroll; f32 scrollH; f32 scrollY; u8 pad20[2]; s16 scrollMax; u8 pad24[8]; s32 camera; } MemberListWin;
typedef struct MemberListWork { u8 pad0[4]; u8 chara[11]; u8 noSelect[11]; } MemberListWork;
extern Task *D_00657050;
extern s32 D_00598904;
extern s32 D_00657054;
extern s32 D_00657058;
extern s32 D_0065705C;
extern s32 D_00657060;
extern f32 D_00657064;
extern s32 D_00657068;
extern s32 D_00657070;
extern s32 D_0059890C;
extern u16 D_003C98C0;
extern u16 D_003C98A0;
extern u16 D_005A4BE8[6];
extern s16 D_005A4BF8[6];
extern s16 D_005A4C08[6];
/* code */
/* Member list task: cursor/page input (with wrap-around), blink and scroll of the window, and the list of pilots with level, name and MS. */
void func_00567A60(Task *task)
{
    MemberListWin *win = (MemberListWin *)D_00657050->state;
    MemberListWork *list = (MemberListWork *)task->state;
    char *colors[2] = { "<CL=$ffffffff>", "<CL=$8e8e8eff>" };
    s32 step;
    s32 blink;
    s32 i;
    s32 entry;
    u8 chara;
    s32 gray;
    f32 y;
    s32 alpha;

    if (D_00598904 == 3) {
        D_00598904 = 1;
    } else if (D_00598904 == 1) {
        if (D_00657070 == 2) {
            if (D_003C98C0 & 4) {
                if (D_0065705C == 0 && D_00657060 == 0) {
                    if (D_00657058 >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_0065705C = D_00657058 - 1;
                    if (D_00657054 >= D_00657058) {
                        D_00657060 = D_00657054 - D_00657058;
                    }
                } else if (D_0065705C < 2) {
                    if (D_00657060 != 0) {
                        SNDDRV_StartSound(0xFC);
                        D_00657060--;
                    } else if (D_0065705C != 0) {
                        goto cursorUp;
                    }
                } else {
                cursorUp:
                    SNDDRV_StartSound(0xFC);
                    D_0065705C--;
                }
            } else if (D_003C98C0 & 8) {
                if (D_0065705C + D_00657060 == D_00657054 - 1) {
                    if (D_00657058 >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_00657060 = 0;
                    D_0065705C = 0;
                } else if (D_0065705C < D_00657058 - 2) {
                    SNDDRV_StartSound(0xFC);
                    D_0065705C++;
                } else if (D_0065705C + D_00657060 < D_00657054 - 2) {
                    SNDDRV_StartSound(0xFC);
                    D_00657060++;
                } else if (D_0065705C < D_00657058 - 1) {
                    SNDDRV_StartSound(0xFC);
                    D_0065705C++;
                }
            } else {
                goto anim;
            }
            D_0065706C = 2;
        } else if ((D_003C98C0 & 0x40) && D_00657070 != 0) {
            if (list->noSelect[D_00657060 + D_0065705C] == 0) {
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
            D_00598904 = 2;
            D_0065706C = 1;
        } else if ((D_003C98C0 & 0x20) && D_00657070 != 0) {
            SNDDRV_StartSound(0xFE);
            D_00598904 = 2;
            D_0065706C = 0;
        } else if (D_003C98C0 & 2) {
            step = D_00657054 - (D_00657060 + D_00657058);
            if (step >= D_00657058) {
                step = D_00657058;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00657060 += step;
            } else if (D_0065705C != D_00657058 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0065705C = D_00657058 - 1;
            }
        } else if (D_003C98C0 & 1) {
            step = D_00657058;
            if (D_00657060 < step) {
                step = D_00657060;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00657060 -= step;
            } else if (D_0065705C != 0) {
                SNDDRV_StartSound(0xFC);
                D_0065705C = 0;
            }
        } else if ((D_003C98C0 & 0x1000) || (D_003C98A0 & 0x1000)) {
            if ((D_003C98C0 & 0x1000) && D_0065705C == 0 && D_00657060 == 0) {
                if (D_00657058 >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_0065705C = D_00657058 - 1;
                if (D_00657054 >= D_00657058) {
                    D_00657060 = D_00657054 - D_00657058;
                }
            } else if (D_0065705C >= 2) {
                SNDDRV_StartSound(0xFC);
                D_0065705C--;
            } else if (D_00657060 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00657060--;
            } else if (D_0065705C != 0) {
                SNDDRV_StartSound(0xFC);
                D_0065705C--;
            }
        } else if ((D_003C98C0 & 0x4000) || (D_003C98A0 & 0x4000)) {
            if ((D_003C98C0 & 0x4000) && D_0065705C + D_00657060 == D_00657054 - 1) {
                if (D_00657058 >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_00657060 = 0;
                D_0065705C = 0;
            } else if (D_0065705C < D_00657058 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0065705C++;
            } else if (D_00657060 + D_0065705C < D_00657054 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00657060++;
            } else if (D_0065705C < D_00657058 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0065705C++;
            }
        }
    }
anim:
    if (D_00598904 == 2) {
        win->blink = 50;
    } else if (D_00657068 != 0) {
        blink = win->blink;
        blink += B3D_GetVSyncInterval();
        if (blink < 101) {
            win->blink = blink;
        } else {
            win->blink = 100;
            D_00657068 = 0;
        }
    } else {
        blink = win->blink;
        blink -= B3D_GetVSyncInterval();
        if (blink < 0) {
            win->blink = 0;
            D_00657068 = 1;
        } else {
            win->blink = blink;
        }
    }
    win->cursorY = D_005A4BE8[D_0065705C];
    if (win->scroll != 0) {
        f32 limit;

        win->scrollY = D_00657064 * (f32)D_00657060;
        limit = (f32)(win->scrollMax - 8);
        if (limit < win->scrollY + win->scrollH) {
            win->scrollY = limit - win->scrollH;
        }
    }
    if (win->disp != 0) {
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->x, win->y, win->w, win->h, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->camera);
        FSF_SetFont(1);
        FSF_SetPriority((u16)D_0059890C + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        alpha = win->alpha;
        FSF_SetColor(alpha * 255 / 100, alpha * 255 / 100, alpha * 255 / 100, 0xFF);
        FSF_MoveFocus(1, 22.0f, 9.0f);
        FSF_Print("Member List");
        FSF_MoveFocus(1, 271.0f, 9.0f);
        /* "<CL=$5ed991>(triangle)</CL> button:Status" */
        FSF_Print("<CL=$5ed991>\201\242</CL> button\201FStatus");
        for (i = 0; i < D_00657058; i++) {
            y = (f32)D_005A4BF8[i];
            entry = D_00657060 + i;
            gray = list->noSelect[entry] != 0;
            chara = list->chara[entry];
            FSF_MoveFocus(1, 15.0f, y);
            FSF_SetFont(0);
            FSF_Print("%sLv%2d</CL>", colors[gray], GLB_DATA->unk1880[chara].unkE);
            FSF_MoveFocus(1, 71.0f, y);
            FSF_Print("%s%s</CL>", colors[gray], &GLB_DATA->unk1880[chara]);
            FSF_SetFont(1);
            FSF_MoveFocus(1, 255.0f, (f32)D_005A4C08[i]);
            /* "%s(MS):%s</CL>" */
            FSF_Print("%s\202l\202r\201F%s</CL>", colors[gray], &GLB_DATA->unk1DA8[chara]);
        }
    }
}
