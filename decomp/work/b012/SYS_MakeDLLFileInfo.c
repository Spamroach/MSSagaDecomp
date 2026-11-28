#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysDllFileInfo { s32 id; s32 size; } SysDllFileInfo;
extern SysDllFileInfo dll_fileInfo[8];
/* code */
/* Rounds the eight DLL file sizes up to 128 bytes and stores them in the DLL file table. */
void SYS_MakeDLLFileInfo(s32 *sizes)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        sizes[i] = (sizes[i] + 0x7F) & ~0x7F;
        dll_fileInfo[i].size = sizes[i];
    }
}
