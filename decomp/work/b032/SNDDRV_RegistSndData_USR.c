#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110F30(u16 id, u16 handle);
extern u16 sndFileTbl[];
extern s32 DISC_RegistSE(u16 fileId, u32 addr);
extern s32 SND_RegistHDBD_USR(u32 hd, u32 bd);
/* code */
/* Registers the data of a user sound: a streamed SE file or a user HD/BD bank. */
s32 SNDDRV_RegistSndData_USR(u16 id, u32 addr, u32 bd)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 1) {
        handle = DISC_RegistSE(sndFileTbl[id], addr ? addr : 0xFFFFFFFF);
        if (handle < 0) {
            return -1;
        }
        handle += 0x8B;
    } else if (family == 2) {
        handle = SND_RegistHDBD_USR(addr, bd);
        if (handle < 0) {
            return -1;
        }
        handle += 0xFC;
    } else {
        return -2;
    }
    return func_00110F30(id, handle);
}
