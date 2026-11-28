#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24[6]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvMainWork { s16 unk0; s16 step; u8 pad4[0xA]; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; u8 pad6C[0x10]; s16 unk7C; u8 pad7E[0xE]; f32 unk8C; } CmmvMainWork;
extern s32 D_00594DB8;
extern void GM_OpenSmallFGMap(void);
extern void GM_OpenSmallDGMap(u16 mapNo);
extern void ENCRADAR_Open(void);
/* code */
/* Opens the small field or dungeon map (and the encounter radar when enabled) if the minimap is switched on. */
void func_00555440(CmmvMainWork *work)
{
    if (GLB_DATA->unk225AC == 0) {
        return;
    }
    if (work->flags & 0x40000000) {
        return;
    }
    work->flags |= 0x40000000;
    if (D_00594DB8 == 0) {
        GM_OpenSmallFGMap();
        if (work->flags & 0x20000) {
            ENCRADAR_Open();
        }
    } else if (D_00594DB8 == 2) {
        GM_OpenSmallDGMap(GLB_DATA->unk2257A);
        if (work->flags & 0x20000) {
            ENCRADAR_Open();
        }
    }
}
