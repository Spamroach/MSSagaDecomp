#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern u8 *FMAP_MdlSerch(s32 list, s32 no, s32 id, s32 kind);
extern s32 func_0053CB90(void *node);
extern s16 D_0058ED08[8];
extern s32 D_0058ED18[8];
/* code */
/* Toggles eight blink timers (150 frames on, 450 off) and applies them as the emitter-enable flag of the particle models of maps 0xF9..0x101. */
void func_0053BCE0(void)
{
    FmapMapData *map;
    u8 *mdl;
    s16 i;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    for (i = 0; i < 8; i++) {
        if (--D_0058ED08[i] > 300) {
            D_0058ED08[i] = 300;
        }
        if (D_0058ED08[i] <= 0) {
            if (D_0058ED18[i] != 0) {
                D_0058ED08[i] = 450;
                D_0058ED18[i] = 0;
            } else {
                D_0058ED08[i] = 150;
                D_0058ED18[i] = 1;
            }
        }
    }
    switch (FMAP_glb_player.unk4) {
    case 0xF9:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x301D, -1);
        if (func_0053CB90(mdl) == 0) {
            s16 nodes[5] = { 1, 2, 4, 5, 6 };
            for (i = 0; i < 2; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0058ED18[i] != 0) {
                    flags |= 8;
                } else {
                    flags &= 0xFFFFFFF7;
                }
                B3D_ParticleSetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i], flags);
            }
        }
        break;
    case 0xFB:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3021, -1);
        if (func_0053CB90(mdl) == 0) {
            s16 nodes[8] = { 1, 2, 3, 5, 6, 7, 8, 9 };
            for (i = 0; i < 3; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0058ED18[i] != 0) {
                    flags |= 8;
                } else {
                    flags &= 0xFFFFFFF7;
                }
                B3D_ParticleSetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i], flags);
            }
        }
        break;
    case 0xFD:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3027, -1);
        if (func_0053CB90(mdl) == 0) {
            s16 nodes[5] = { 1, 2, 4, 5, 6 };
            for (i = 0; i < 2; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0058ED18[i] != 0) {
                    flags |= 8;
                } else {
                    flags &= 0xFFFFFFF7;
                }
                B3D_ParticleSetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i], flags);
            }
        }
        break;
    case 0x100:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x302D, -1);
        if (func_0053CB90(mdl) == 0) {
            s16 nodes[5] = { 1, 2, 3, 5, 6 };
            for (i = 0; i < 3; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0058ED18[i] != 0) {
                    flags |= 8;
                } else {
                    flags &= 0xFFFFFFF7;
                }
                B3D_ParticleSetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i], flags);
            }
        }
        break;
    case 0x101:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x302F, -1);
        if (func_0053CB90(mdl) == 0) {
            s16 nodes[5] = { 1, 2, 3, 5, 6 };
            for (i = 0; i < 3; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0058ED18[i] != 0) {
                    flags |= 8;
                } else {
                    flags &= 0xFFFFFFF7;
                }
                B3D_ParticleSetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i], flags);
            }
        }
        break;
    }
}
