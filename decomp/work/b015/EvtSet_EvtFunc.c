#include "common.h"
#include "game_decls.h"
/* decls */
typedef s32 (*EvtCallback)(s32 arg);
extern EvtCallback EvtFunc;
/* code */
/* Registers the event command callback. */
void EvtSet_EvtFunc(EvtCallback func)
{
    EvtFunc = func;
}
