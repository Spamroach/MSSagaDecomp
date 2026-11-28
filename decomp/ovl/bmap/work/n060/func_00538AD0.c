#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapBunkatsu { s8 state; s8 group; s16 fileNo; s16 unk4; s8 readId; s8 msSlot; s16 msNo; s16 model; s16 index; } FmapBunkatsu;
extern FmapBunkatsu FMAP_glb_bunkatsu[64];
extern s16 D_0059C058[];
extern void func_00537A60(s16 *chara, s16 *all);
extern s32 FMAP_ChkID(s16 id);
extern s16 func_0052E240(s16 id, s16 kind);
extern s16 FMAP_AnHandleSerch(s16 anim);
extern void FMAP_CreateObj(s16 msNo);
/* code */
/* Creates the objects of all NPCs of the map whose model file is not split-loaded and has no animation handle yet. */
void func_00538AD0(void)
{
    s16 ids[32];
    s16 i;
    s16 j;
    s16 msNo;
    s16 fileNo;

    func_00537A60(NULL, ids);
    for (i = 0; ids[i] != -1; i++) {
        if (FMAP_ChkID(ids[i]) == 0) {
            msNo = func_0052E240(ids[i], 8);
            fileNo = D_0059C058[msNo];
            for (j = 0; j < 64; j++) {
                if (FMAP_glb_bunkatsu[j].fileNo == fileNo) {
                    break;
                }
            }
            if (j >= 64 && FMAP_AnHandleSerch(msNo) == -1) {
                FMAP_CreateObj(msNo);
            }
        }
    }
}
