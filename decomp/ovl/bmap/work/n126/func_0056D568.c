#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; u8 padE[2]; s16 unk10; u8 pad12[0xC]; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; u8 pad50[4]; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern s32 MemberList_Disp(s32 disp);
extern s32 MemberList_Suspend(s32 suspend);
extern s32 MemberList_ButtonMode(s32 mode);
/* code */
/* Hides the member list, optionally resumes it, and sets its button mode to 2. */
void func_0056D568(MnmfMapMenuWork *work, s32 resume)
{
    MemberList_Disp(0);
    if (resume) {
        MemberList_Suspend(0);
    }
    MemberList_ButtonMode(2);
}
