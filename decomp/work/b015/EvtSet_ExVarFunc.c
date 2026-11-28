#include "common.h"
#include "game_decls.h"
/* decls */
typedef s32 (*EvtCallback)(s32 arg);
extern EvtCallback ExVarFunc;
/* code */
/* Registers the external-variable callback. */
void EvtSet_ExVarFunc(EvtCallback func)
{
    ExVarFunc = func;
}
