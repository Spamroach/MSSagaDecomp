#include "common.h"
#include "game_decls.h"
/* decls */
extern char *itoa(s32 value, char *dst, s32 radix);
/* code */
/* Converts a '>'-terminated hex string (up to 7 digits) to decimal text in dst. */
void func_00125468(u8 *hex, char *dst)
{
    u8 digits[8];
    s32 count;
    s32 value;
    u8 c;

    count = 0;
    c = *hex;
    if (c != '>') {
        do {
            if ((u32)(c - 'a') < 6) {
                c = c - 0x20;
            }
            if (c < 'A') {
                digits[count] = c - '0';
            } else {
                digits[count] = c - 'A' + 10;
            }
            hex++;
            count++;
            if (count >= 8) break;
            c = *hex;
        } while (c != '>');
    }
    hex = digits;
    if (count != 8) {
        value = 0;
        for (count--; count >= 0; count--) {
            value += *hex++ << (count * 4);
        }
        itoa(value, dst, 10);
    }
}
