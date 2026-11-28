#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u16 D_005DEC90[200];
extern s8 D_005DEE20[200];
extern s8 D_005DEEE8[200];
extern s32 SEC_LoadIsEndCameraData(void);
/* code */
/* Task step: registers all battle performance files (D_005DEC90) for reading at once, waits for them and for the camera data. */
void func_0053A468(Task *task)
{
    SesLoadWork *work = (SesLoadWork *)task->state;
    s8 *flag;
    s8 *id;
    u16 *file;
    s32 i;
    s32 count;
    s32 loaded;
    u8 type;
    s8 ret;
    s32 result;

    switch (work->unk1) {
    case 0:
        flag = D_005DEEE8;
        for (i = 0; i < 200; i++) {
            *flag++ = 0;
        }
        loaded = 0;
        if (work->fileNo != 2) {
            id = D_005DEE20;
            for (i = 0; i < 200; i++) {
                *id++ = -1;
            }
            type = work->fileNo ? 2 : 4;
            count = 0;
            file = D_005DEC90;
            for (i = 0; i < 200 && *file++ != 0xFFFF; i++) {
                count++;
            }
            flag = D_005DEEE8;
            file = D_005DEC90;
            id = D_005DEE20;
            for (i = 0; i < count; i++) {
                if (*flag == 0) {
                    ret = _DISC_RegistReadFile(*file, type, 0xFFFFFFFF);
                    if (ret >= 0) {
                        *id = ret;
                        loaded++;
                        *flag = 2;
                    }
                }
                flag++;
                file++;
                id++;
            }
            work->unk3 = count;
            work->unk4 = loaded;
            if (loaded > 0) {
                work->unk1 = 2;
            } else {
                work->unk1 = 1;
            }
        } else {
            count = 0;
            file = D_005DEC90;
            for (i = 0; i < 200 && *file != 0xFFFF; i++) {
                if (DISC_RegistTenkai(*file, 0, 0xFFFFFFFF) == 1) {
                    *flag = 2;
                    loaded++;
                }
                count++;
                file++;
                flag++;
            }
            work->unk3 = count;
            work->unk4 = loaded;
            if (loaded > 0) {
                work->unk1 = 4;
            } else {
                work->unk1 = 3;
            }
        }
        break;
    case 1:
        type = 2;
        if (work->fileNo == 0) {
            type = 4;
        }
        count = work->unk3;
        flag = D_005DEEE8;
        file = D_005DEC90;
        id = D_005DEE20;
        loaded = 0;
        for (i = 0; i < count; i++) {
            if (*flag == 0) {
                ret = _DISC_RegistReadFile(*file, type, 0xFFFFFFFF);
                if (ret >= 0) {
                    *id = ret;
                    loaded++;
                    *flag = 2;
                }
            }
            flag++;
            file++;
            id++;
        }
        work->unk4 += loaded;
        if (loaded > 0) {
            work->unk1 = 2;
        }
        break;
    case 2:
        count = work->unk3;
        flag = D_005DEEE8;
        id = D_005DEE20;
        loaded = 0;
        for (i = 0; i < count; i++) {
            if (*flag == 2) {
                if (DISC_ReadEndChk(*id) == 1) {
                    *flag = 1;
                    loaded++;
                }
            } else if (*flag == 1 || *flag == 3) {
                loaded++;
            }
            flag++;
            id++;
        }
        if (loaded == work->unk4) {
            if (loaded == count) {
                result = SEC_LoadIsEndCameraData();
                if (result == 1) {
                    work->done = result;
                    work->unk1 = 7;
                } else {
                    work->unk1 = 6;
                }
            } else {
                work->unk1 = 1;
            }
        }
        break;
    case 3:
        count = work->unk3;
        flag = D_005DEEE8;
        file = D_005DEC90;
        loaded = 0;
        for (i = 0; i < count; i++) {
            if (*flag == 0 && DISC_RegistTenkai(*file, 0, 0xFFFFFFFF) == 1) {
                *flag = 2;
                loaded++;
            }
            flag++;
            file++;
        }
        work->unk4 += loaded;
        if (loaded > 0) {
            work->unk1 = 2;
        }
        break;
    case 4:
        count = work->unk3;
        flag = D_005DEEE8;
        id = D_005DEE20;
        loaded = 0;
        for (i = 0; i < count; i++) {
            if (*flag == 2) {
                if (DISC_ReadEndChk(*id) == 1) {
                    *flag = 1;
                    loaded++;
                }
            } else if (*flag == 1 || *flag == 3) {
                loaded++;
            }
        }
        if (loaded == work->unk4) {
            if (loaded == count) {
                result = SEC_LoadIsEndCameraData();
                if (result == 1) {
                    work->done = result;
                    work->unk1 = 7;
                } else {
                    work->unk1 = 6;
                }
            } else {
                work->unk1 = 3;
            }
        }
        break;
    case 6:
        result = SEC_LoadIsEndCameraData();
        if (result == 1) {
            work->done = result;
            work->unk1 = 7;
        }
        break;
    case 7:
        break;
    }
}
