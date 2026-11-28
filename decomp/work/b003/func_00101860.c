#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefSwEffectType { u8 unk0; u8 unk1; u8 unk2; s8 unk3; } SwefSwEffectType;
typedef struct SwefSwEffectSprite { u8 pad0[0xD]; u8 unkD; u8 padE[0x5A]; f32 u[4]; f32 v[4]; } SwefSwEffectSprite;
typedef struct SwefSwEffectWork { SwefSwEffectSprite *sprite; u8 pad4[0x30]; s16 unk34; u16 type; SwefSwEffectType *typeEntry; s16 phase; s16 step; s16 state; u8 pad42[4]; s16 unk46; u16 unk48; u8 pad4A[2]; B3dRGBA unk4C; B3dRGBA unk50; B3dRGBA unk54; u8 pad58[0x19A]; s16 trigger; u8 pad1F4[4]; } SwefSwEffectWork;
typedef s32 (*SwefSwEffectPhaseFunc)(SwefSwEffectWork *work);
extern SwefSwEffectPhaseFunc D_00285B80[];
/* code */
/* Switch-effect task: runs the current phase handler until it reports that the frame is done. */
void func_00101860(Task *task)
{
    SwefSwEffectWork *work;

    do {
        work = (SwefSwEffectWork *)task->state;
    } while (D_00285B80[work->phase](work) != 1);
}
