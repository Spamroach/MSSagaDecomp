#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct EvtOperand { s32 id; s32 index; s32 value; s32 idType; s32 indexType; } EvtOperand;
extern s32 GetValue(s32 pos, s32 *value, s32 *type);
extern void GetRealData(s32 pos, s32 id, s32 *out);
extern s32 EvtGetHairetsu(u16 id, s32 index);
/* code */
/* Decodes one script operand at pos (constant, variable or array element) and returns its encoded length. */
s32 GetData(s32 pos, EvtOperand *op)
{
    s32 cur;
    s32 index;

    cur = pos + GetValue(pos, &op->id, &op->idType);
    if (op->idType == 0) {
        GetRealData(cur, op->id, &op->value);
        return cur - pos;
    }
    if (op->idType == 1) {
        cur += GetValue(cur, &op->index, &op->indexType);
        if (op->indexType == 0) {
            GetRealData(cur, op->index, &index);
            op->index = index;
        }
        op->value = EvtGetHairetsu(op->id, op->index);
    } else {
        op->value = op->id;
    }
    return cur - pos;
}
