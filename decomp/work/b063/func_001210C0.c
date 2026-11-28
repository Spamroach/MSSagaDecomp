#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct RpPDSPipeTemplate RpPDSPipeTemplate;
typedef struct RpPDSPipeEntry { RpPDSPipeTemplate *pipe; u32 parentId; u32 pipeId; u32 type; u32 unk10; } RpPDSPipeEntry;
extern s32 RpPDSPluginAttach(s32 maxPipes);
extern s32 RpPDSRegisterPipe(RpPDSPipeEntry *entry);
extern s32 RpWorldPluginAttach(void);
extern s32 RpMorphPluginAttach(void);
extern s32 RpMatFXPluginAttach(void);
extern s32 RpSkinPluginAttach(void);
extern s32 RpDMorphPluginAttach(void);
extern s32 RpCollisionPluginAttach(void);
extern s32 RtAnimInitialize(void);
extern s32 RpHAnimPluginAttach(void);
extern s32 RpPTankPluginAttach(void);
extern s32 RpPrtStdPluginAttach(void);
extern s32 RpPrtAdvPluginAttach(void);
extern s32 RpUserDataPluginAttach(void);
extern s32 RwEngineTerm(void);
extern s32 func_0011FE48(void);
extern void func_00121FE8(const char *fmt, ...);
extern RpPDSPipeTemplate rwPDS_G3_Bem_MatPipe;
extern RpPDSPipeTemplate rwPDS_G3_DMorph_MatPipe;
extern RpPDSPipeTemplate rwPDS_G3_Gem_MatPipe;
extern RpPDSPipeTemplate rwPDS_G3_Generic_AtmPipe;
extern RpPDSPipeTemplate rwPDS_G3_Generic_MatPipe;
extern RpPDSPipeTemplate rwPDS_G3_Generic_SctPipe;
extern RpPDSPipeTemplate rwPDS_G3_Im3D_SegObjPipe;
extern RpPDSPipeTemplate rwPDS_G3_Im3D_SegPipe;
extern RpPDSPipeTemplate rwPDS_G3_Im3D_TriObjPipe;
extern RpPDSPipeTemplate rwPDS_G3_Im3D_TriPipe;
extern RpPDSPipeTemplate rwPDS_G3_MatfxUV1_AtmPipe;
extern RpPDSPipeTemplate rwPDS_G3_MatfxUV1_MatPipe;
extern RpPDSPipeTemplate rwPDS_G3_MatfxUV1_SctPipe;
extern RpPDSPipeTemplate rwPDS_G3_MatfxUV2_AtmPipe;
extern RpPDSPipeTemplate rwPDS_G3_MatfxUV2_MatPipe;
extern RpPDSPipeTemplate rwPDS_G3_MatfxUV2_SctPipe;
extern RpPDSPipeTemplate rwPDS_G3_SkinGem_MatPipe;
extern RpPDSPipeTemplate rwPDS_G3_Skin_AtmPipe;
extern RpPDSPipeTemplate rwPDS_G3_Skin_MatPipe;
extern RpPDSPipeTemplate rwPDS_G3_SkinfxUV1_AtmPipe;
extern RpPDSPipeTemplate rwPDS_G3_SkinfxUV1_MatPipe;
extern RpPDSPipeTemplate rwPDS_G3_SkinfxUV2_AtmPipe;
extern RpPDSPipeTemplate rwPDS_G3_SkinfxUV2_MatPipe;
#define PDS_REGISTER_PIPE(template, parent, id, kind) \
    do {                                              \
        entry.pipe = &(template);                     \
        entry.pipeId = (id);                          \
        entry.type = (kind);                          \
        entry.parentId = (parent);                    \
        entry.unk10 = 0;                              \
        RpPDSRegisterPipe(&entry);                    \
    } while (0)
#define PLUGIN_ATTACH(attach)                         \
    if (!attach()) {                                  \
        func_00121FE8("PLUGIN ATTACH ERROR\n");       \
        RwEngineTerm();                               \
        return 0;                                     \
    }
/* Same registration as a plain block (no do/while): the game-pipe group at the end is written this way. */
#define PDS_SET_PIPE(template, parent, id, kind)     {                                                    entry.pipe = &(template);                        entry.pipeId = (id);                             entry.type = (kind);                             entry.parentId = (parent);                       entry.unk10 = 0;                                 RpPDSRegisterPipe(&entry);                   }
/* Registers a material pipe and its atomic pipe as a pair. */
#define PDS_REGISTER_PIPE_PAIR(matPipe, matId, atmPipe, atmId)     do {                                                               PDS_REGISTER_PIPE(matPipe, 0, matId, 1);                       PDS_REGISTER_PIPE(atmPipe, matId, atmId, 2);               } while (0)
/* code */
/* Attaches the RenderWare plugins and registers the PS2 PDS pipelines the game uses; 0 (engine terminated) on failure. */
s32 func_001210C0(void)
{
    RpPDSPipeEntry entry;

    RpPDSPluginAttach(7);
    PDS_REGISTER_PIPE(rwPDS_G3_Generic_MatPipe, 0, 0x1001, 1);
    PDS_REGISTER_PIPE(rwPDS_G3_Generic_AtmPipe, 0x1001, 0x1002, 2);
    PDS_REGISTER_PIPE(rwPDS_G3_Generic_SctPipe, 0x1001, 0x1003, 2);
    PDS_REGISTER_PIPE(rwPDS_G3_Im3D_TriPipe, 0, 4, 1);
    PDS_REGISTER_PIPE(rwPDS_G3_Im3D_SegPipe, 0, 5, 1);
    PDS_REGISTER_PIPE(rwPDS_G3_Im3D_TriObjPipe, 4, 6, 2);
    PDS_REGISTER_PIPE(rwPDS_G3_Im3D_SegObjPipe, 5, 7, 2);
    PLUGIN_ATTACH(RpWorldPluginAttach);
    PLUGIN_ATTACH(RpMorphPluginAttach);
    if (RpMatFXPluginAttach()) {
        PDS_REGISTER_PIPE(rwPDS_G3_MatfxUV1_MatPipe, 0, 0x1100B, 1);
        PDS_REGISTER_PIPE(rwPDS_G3_MatfxUV2_MatPipe, 0, 0x1100C, 1);
        PDS_REGISTER_PIPE(rwPDS_G3_MatfxUV1_AtmPipe, 0x1100B, 0x1100D, 2);
        PDS_REGISTER_PIPE(rwPDS_G3_MatfxUV2_AtmPipe, 0x1100C, 0x1100E, 2);
        PDS_REGISTER_PIPE(rwPDS_G3_MatfxUV1_SctPipe, 0x1100B, 0x1100F, 2);
        PDS_REGISTER_PIPE(rwPDS_G3_MatfxUV2_SctPipe, 0x1100C, 0x11010, 2);
        do { /* skin pipe pair registered in its own block */
            PDS_REGISTER_PIPE_PAIR(rwPDS_G3_Skin_MatPipe, 0x11001, rwPDS_G3_Skin_AtmPipe, 0x11002);
        } while (0);
        PDS_REGISTER_PIPE(rwPDS_G3_SkinfxUV1_MatPipe, 0, 0x11011, 1);
        PDS_REGISTER_PIPE(rwPDS_G3_SkinfxUV2_MatPipe, 0, 0x11012, 1);
        PDS_REGISTER_PIPE(rwPDS_G3_SkinfxUV1_AtmPipe, 0x11011, 0x11013, 2);
        PDS_REGISTER_PIPE(rwPDS_G3_SkinfxUV2_AtmPipe, 0x11012, 0x11014, 2);
        PLUGIN_ATTACH(RpSkinPluginAttach);
        PLUGIN_ATTACH(RpDMorphPluginAttach);
        PLUGIN_ATTACH(RpCollisionPluginAttach);
        PLUGIN_ATTACH(RtAnimInitialize);
        PLUGIN_ATTACH(RpHAnimPluginAttach);
        PLUGIN_ATTACH(RpPTankPluginAttach);
        PLUGIN_ATTACH(RpPrtStdPluginAttach);
        PLUGIN_ATTACH(RpPrtAdvPluginAttach);
        if (RpUserDataPluginAttach() && func_0011FE48()) {
            PDS_SET_PIPE(rwPDS_G3_Bem_MatPipe, 0, 0x10005, 1);
            PDS_SET_PIPE(rwPDS_G3_Gem_MatPipe, 0, 0x10004, 1);
            PDS_SET_PIPE(rwPDS_G3_DMorph_MatPipe, 0, 0x1002E, 1);
            PDS_SET_PIPE(rwPDS_G3_SkinGem_MatPipe, 0, 0x10009, 1);
            PDS_SET_PIPE(rwPDS_G3_Skin_AtmPipe, 0, 0x10002, 2);
            PDS_SET_PIPE(rwPDS_G3_Skin_MatPipe, 0, 0x10001, 1);
            PDS_SET_PIPE(rwPDS_G3_Generic_AtmPipe, 0, 2, 2);
            PDS_SET_PIPE(rwPDS_G3_Generic_MatPipe, 0, 1, 1);
            PDS_SET_PIPE(rwPDS_G3_Generic_SctPipe, 0, 3, 2);
            return 1;
        }
    }
    do {
        RwEngineTerm(); /* do/while(0) reproduces the unfilled delay slot and aligned epilogue */
    } while (0);
    return 0;
}
