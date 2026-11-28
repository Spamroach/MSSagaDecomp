#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
/* refines the shared GlbRec1BAE8: unk12 was the last byte of pad1[0x12] */
typedef struct GlbRec1BAE8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; s32 unk14; u16 unk18[4]; u16 unk20; GlbPartEntry unk22[6]; u16 unk3A[10]; u8 unk4E[11]; u8 pad59[3]; s32 unk5C; s32 unk60; } GlbRec1BAE8;
extern u8 *func_0051C1F8(void *data, s32 index);
extern char *strcpy(char *dst, const char *src);
extern void GLB_SetCharaUnitStatus(GlbCharaUnit *unit);
/* code */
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
