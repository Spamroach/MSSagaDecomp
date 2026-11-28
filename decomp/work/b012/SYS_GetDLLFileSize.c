#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysDllFileInfo { s32 id; s32 size; } SysDllFileInfo;
extern SysDllFileInfo dll_fileInfo[8];
/* code */
/* Returns the buffer size of the DLL with the given id from the DLL file table (0 if unknown). */
s32 SYS_GetDLLFileSize(s32 id)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (dll_fileInfo[i].id == id) {
            return dll_fileInfo[i].size;
        }
    }
    return 0;
}
