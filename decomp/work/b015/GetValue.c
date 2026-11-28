#include "common.h"
#include "game_decls.h"
/* decls */
extern u8 *D_003CAB8C;
extern s32 GetDataType(u32 id);
/* code */
/* Decodes a 1/2/4-byte variable-length value from the event script at pos; stores it and its data type, returns its length. */
s32 GetValue(s32 pos, s32 *value, s32 *type)
{
    u8 byte;
    u8 head;
    s32 i;
    s32 len;

    byte = D_003CAB8C[pos++];
    if ((byte >> 6) == 3) {
        if ((byte >> 5) == 6) {
            *value = byte;
            head = byte;
            byte = D_003CAB8C[pos];
            *value = (head << 8) + byte;
            *type = GetDataType(*value);
            *value &= 0xFFFF3FFF;
            return 2;
        } else {
            *value = byte;
            for (i = 2; i >= 0; i--) {
                *value = (*value << 8) + D_003CAB8C[pos++];
            }
            *type = GetDataType(*value);
            if (((*value >> 28) & 3) != 3) {
                *value &= 0x1FFFFFFF;
            }
            len = 4;
        }
    } else if (byte >> 7) {
        *value = byte;
        head = byte;
        byte = D_003CAB8C[pos];
        *value = (head << 8) + byte;
        *type = GetDataType(*value);
        *value &= 0xFFFF7FFF;
        return 2;
    } else {
        *value = byte;
        *type = GetDataType(*value);
        len = 1;
    }
    return len;
}
