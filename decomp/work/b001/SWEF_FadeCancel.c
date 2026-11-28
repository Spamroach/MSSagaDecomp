#include "common.h"
#include "game_decls.h"
/* decls */
extern Task *D_00285894;
extern Task *D_00285898;
extern void func_00104FB8(Task *task);
/* code */
/* Kills both fade tasks if they exist. */
void SWEF_FadeCancel(void)
{
    if (D_00285894 != NULL) {
        func_00104FB8(D_00285894);
    }
    if (D_00285898 != NULL) {
        func_00104FB8(D_00285898);
    }
}
