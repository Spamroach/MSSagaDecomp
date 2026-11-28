#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 strlen(const char *str);
extern s32 sceSifLoadModule(const char *path, s32 argLen, const char *args);
/* code */
/* Loads an IOP module, retrying until it succeeds (the argument string is the path itself). */
void func_0010F4F0(const char *path, const char *args)
{
    while (sceSifLoadModule(path, strlen(args) + 1, args) < 0) {
    }
}
