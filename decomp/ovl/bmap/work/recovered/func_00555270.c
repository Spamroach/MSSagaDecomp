#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapChengInfo { s16 unk0; s16 unk2; s16 unk4; u8 pad6[2]; f32 pos[3]; f32 rot[3]; } FmapChengInfo;
typedef struct CmmvReturnSave { u8 pad0[0x257A]; s16 mapNo; f32 pos[3]; f32 rot[3]; u8 pad2594[0x1B]; u8 unk25AF; u8 unk25B0; u8 pad25B1[0x2C7]; s32 bgm[2]; u8 pad2880[0x4A1]; u8 unk2D21; u8 unk2D22; } CmmvReturnSave;
#define CMMV_RETURN_SAVE ((CmmvReturnSave *)0x01FFD000)
/* code */
/* Fills a map change request for the given kind from the saved return map and position. */
void func_00555270(FmapChengInfo *info, s32 kind)
{
    register s32 signedKind __asm__("$3");
    register u32 upper __asm__("$2");
    register s32 change __asm__("$2");
    register u32 mapNo __asm__("$2");

    upper = (u32)kind << 16;
    signedKind = (s32)upper >> 16;
    info->unk0 = kind;
    if (signedKind != 0) {
        /* The retail routine retains this otherwise unused change marker. */
        __asm__ volatile ("addiu %0, $0, 1" : "=r"(change) : "r"(signedKind));
    }
    mapNo = *(u16 *)0x01FFF57A;
    info->unk2 = mapNo;
    __asm__ volatile ("" : : : "memory");
    info->unk4 = SL_LAST_SAVE->unk2870;
    info->pos[0] = CMMV_RETURN_SAVE->pos[0];
    info->pos[1] = CMMV_RETURN_SAVE->pos[1];
    info->pos[2] = CMMV_RETURN_SAVE->pos[2];
    info->rot[0] = CMMV_RETURN_SAVE->rot[0];
    info->rot[1] = CMMV_RETURN_SAVE->rot[1];
    info->rot[2] = CMMV_RETURN_SAVE->rot[2];
}
