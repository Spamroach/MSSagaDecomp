#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct RwVideoMode {
    s32 width;
    s32 height;
    s32 depth;
    s32 flags;
    s32 refRate;
    s32 format;
} RwVideoMode;
extern RwVideoMode *RwEngineGetVideoModeInfo(RwVideoMode *modeinfo, s32 modeIndex);
/* code */
/* Queries a RenderWare video mode and returns its size, depth and flags. */
s32 B3D_GetVideoModeInfo(s32 modeIndex, s32 *width, s32 *height, s32 *depth, u16 *flags)
{
    RwVideoMode mode;

    if (RwEngineGetVideoModeInfo(&mode, modeIndex) == NULL) {
        return 0;
    }
    if (width != NULL) {
        *width = mode.width;
    }
    if (height != NULL) {
        *height = mode.height;
    }
    if (depth != NULL) {
        *depth = mode.depth;
    }
    if (flags != NULL) {
        *flags = 0;
        if (mode.flags & 2) {
            *flags = 1;
        }
        if (mode.flags & 4) {
            *flags |= 2;
        }
        if (mode.flags & 0x100) {
            *flags |= 0x40;
        }
        if (mode.flags & 0x200) {
            *flags |= 0x80;
        }
    }
    return 1;
}
