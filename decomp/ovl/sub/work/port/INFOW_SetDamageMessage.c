#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern char *strcat(char *dst, const char *src);
extern char *strcpy(char *dst, const char *src);
extern Task *D_006C3EC8;
extern char D_006C3AC8[2][0x200];
/* code */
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

    work = (InfowWork *)D_006C3EC8->state;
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
    strcpy(D_006C3AC8[0], buf);
    FSF_SetDispArea(0, 0xB, 0x200, 0x22, 0);
    FSF_SetFont(0);
    FSF_CalDispSize(&size[0], NULL, NULL, D_006C3AC8[0]);
    if (size[0] + 16.0f > 496.0f) {
        work->wait = 60;
        len = strlen(D_006C3AC8[0]);
        for (j = 11; j >= 0; j--) {
            D_006C3AC8[0][len++] = ' ';
        }
        D_006C3AC8[0][len] = 0;
        FSF_CalDispSize(&size[0], NULL, NULL, D_006C3AC8[0]);
        strcpy(D_006C3AC8[1], D_006C3AC8[0]);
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
