#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
extern void func_005552D8(void);
/* code */
/* Stores an encounter team in the game data, saves the return map and sets event variable 0x13 to the map number. */
void func_005553A8(FmapEncountTeam *team)
{
    s32 i;

    GLB_DATA->unk12F52 = team->unk0;
    GLB_DATA->unk12F53 = 0xFF;
    GLB_DATA->unk12F5E = 0;
    for (i = 0; i < 5; i++) {
        GLB_DATA->unk12F54[i] = team->unk2[i];
    }
    func_005552D8();
    EvtSetHensu(0x13, GLB_DATA->unk2257A);
}
