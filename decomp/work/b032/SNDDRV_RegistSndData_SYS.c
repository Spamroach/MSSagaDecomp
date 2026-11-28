#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110F30(u16 id, u16 handle);
extern u16 sndFileTbl[];
extern s32 DISC_RegistBGM(u16 fileId);
extern s32 SND_RegistHDBD_SYS(s32 bank);
/* code */
/* Registers the data of a system sound: a streamed BGM file or the system HD/BD bank. */
s32 SNDDRV_RegistSndData_SYS(u16 id)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0) {
        handle = DISC_RegistBGM(sndFileTbl[id]);
        if (handle < 0) {
            return -1;
        }
    } else if (family == 1) {
        return -2;
    } else if (family == 2) {
        handle = SND_RegistHDBD_SYS(0);
        if (handle < 0) {
            return -1;
        }
        handle += 0x13E;
    } else {
        return -2;
    }
    return func_00110F30(id, handle);
}
