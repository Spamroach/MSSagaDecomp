#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; f32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
typedef struct FmapMapData { u8 pad0[0x90]; s32 unk90; } FmapMapData;
typedef struct FmapEncArea { u32 tag; u8 pad4[0x16]; u16 unk1A; u8 pad1C[4]; f32 yMax; f32 yMin; f32 x; f32 z; f32 width; f32 depth; s16 unk38; s16 unk3A; } FmapEncArea;
extern s32 FMAP_GetTikeiZokusei(f32 *pos);
extern FmapMapData *FMAP_maddress(s16 no);
extern void *func_00533FF8(s32 handle);
extern s32 func_00534038(s32 handle);
extern s32 func_00534040(s32 handle);
extern u16 func_00523580(u8 zokusei);
/* code */
/* Finds the encounter area the player stands in and copies enemy team `teamNo` from it; returns 1 if found. */
s32 FMAP_EncountTeam(s16 teamNo, FmapEncountTeam *team)
{
    FmapTaskWork *work;
    FmapEncArea *area;
    u16 *src;
    s32 handle;
    s16 zokusei;
    s16 i;
    u8 *data;

    zokusei = FMAP_GetTikeiZokusei(FMAP_glb_player.pos);
    if (zokusei < 0) {
        zokusei = 1;
    }
    if (zokusei != -1) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        if (func_00534038(work->unk68)) {
            return 0;
        }
        handle = FMAP_maddress(work->unk68)->unk90;
        while (!func_00534038(handle)) {
            area = func_00533FF8(handle);
            if (area->tag == 0x434E45 &&
                FMAP_glb_player.pos[1] <= area->yMax && area->yMin <= FMAP_glb_player.pos[1] &&
                area->x <= FMAP_glb_player.pos[0] && FMAP_glb_player.pos[0] < area->x + area->width &&
                area->z <= FMAP_glb_player.pos[2] && FMAP_glb_player.pos[2] < area->z + area->depth) {
                /* skip the area's variable-size tables (2-byte aligned) to its team list */
                data = (u8 *)(((((u32)area + area->unk38 * area->unk3A * 0x18 + 0x6D) & ~1) + area->unk1A * 0x14 + 1) & ~1);
                team->unk0 = func_00523580(zokusei);
                src = (u16 *)(data + 2);
                for (i = 0; i < 5; i++) {
                    team->unk2[i] = src[teamNo * 6 + i];
                }
                team->unkC = 0;
                return 1;
            }
            handle = func_00534040(handle);
        }
    }
    return 0;
}
