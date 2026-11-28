#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; s32 unk8C; s32 encList; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapNpcEntry { u16 type; u16 cond; u16 flags; s16 id; s16 msNo; u8 padA[2]; f32 unkC; u8 pad10[4]; f32 radius; f32 pos[3]; u8 pad24[0xC]; f32 ofs[3]; u16 flags2; u8 pad3E[0xC]; s16 face0; u8 pad4C[4]; s16 face1; u8 pad52[0xC]; s16 obj0; s16 obj1; u8 pad62[0x20]; s8 objStart; s8 objNum; u8 pad84[0x28]; } FmapNpcEntry;
/* Template NPC record (0xE0 bytes) used to create a map object that the map data does not place. */
typedef struct FmapObjTemplate { u8 pad0[0x3A]; s16 unk3A; s16 unk3C; u8 pad3E[0x34]; s16 unk72; s16 unk74; u8 pad76[0x6A]; } FmapObjTemplate;
extern FmapObjTemplate D_0058EC00;
extern s8 D_00587F2E;
extern s16 D_0059C058[];
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 FMAP_ChkID(s16 id);
extern s32 func_0052A270(s32 handle, s32 flags, s32 msNo, s32 id, s32 objStart);
extern s16 func_0052E240(s16 id, s16 kind);
extern void func_0052EA70(u8 *data, s32 size, s16 mapNo, s16 cond);
extern s16 func_0052F120(s16 num);
extern void func_0052F780(s16 objNo, s32 arg1);
/* code */
/* Creates map object `id` on the loaded field map (an NPC from the template record, or a split model). */
void func_005357D8(s16 id)
{
    FmapMapData *map;
    FmapNpcEntry *npc;
    FmapObjTemplate *tmpl;
    s16 face;

    switch (FMAP_ChkID(id)) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 8:
    case 10:
    case 12:
        map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
        if (func_0052A270(map->unk88, -1, -1, id, -1) == 0) {
            tmpl = &D_0058EC00;
            tmpl->unk3A = id;
            tmpl->unk3C = id;
            if ((u32)(id - 1) < 0x139) {
                face = func_0052E240(id, 2);
                tmpl->unk74 = face;
            } else {
                face = -1;
                tmpl->unk74 = face;
            }
            tmpl->unk72 = face;
            func_0052EA70((u8 *)&D_0058EC00, 0xE0, -1, id);
        }
        if (FMAP_ChkID(id) == 10) {
            npc = (FmapNpcEntry *)func_0052A270(map->unk88, -1, -1, id, -1);
            if (npc != NULL) {
                switch (id) {
                case 0x2E4:
                    npc->unkC = 17.0f;
                    npc->radius = 18.0f;
                    break;
                case 0x2E5:
                    npc->unkC = 17.0f;
                    npc->radius = 18.0f;
                    break;
                }
            }
        }
        break;
    case 7:
        func_0052F780(func_0052F120(1), D_0059C058[id - 0x1388]);
        break;
    }
    D_00587F2E = 1;
}
