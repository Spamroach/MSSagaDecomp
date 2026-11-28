#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110FC0(u16 id);
extern s32 DISC_StreamPause(s32 handle, s32 pause);
/* code */
/* Pauses or resumes the stream playing sound id (streamed families only). */
s32 SNDDRVN_StreamPause(u16 id, s32 pause)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        handle = func_00110FC0(id);
        if (handle < 0) {
            return -1;
        }
        return DISC_StreamPause(handle, pause);
    }
    return -1;
}
