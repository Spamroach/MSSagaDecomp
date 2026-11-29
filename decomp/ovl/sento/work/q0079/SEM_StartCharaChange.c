#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SemCharaChangeWork { u8 state; u8 id; u8 koeiNo; } SemCharaChangeWork;
extern SemCharaChangeWork D_005ED168;
/* code */
/* Requests the unit swap cut-in for the given unit and its rear-guard slot. */
void SEM_StartCharaChange(u8 id, u8 koeiNo)
{
    D_005ED168.state = 1;
    D_005ED168.id = id;
    D_005ED168.koeiNo = koeiNo;
}
