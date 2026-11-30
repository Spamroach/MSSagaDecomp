#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void SNTZENEIW_SetSelectMark(s8 *list);
extern Task *D_0060286C;
/* code */
/* Closes the target selection: clears the select marks, erases the cursor and deletes the task. */
void SNTTGTSEL_End(void)
{
    s8 list[16];

    list[0] = -1;
    SNTZENEIW_SetSelectMark(list);
    SES_CursorErase();
    SYS_DelTask(D_0060286C);
    D_0060286C = NULL;
}
