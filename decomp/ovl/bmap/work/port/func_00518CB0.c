#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u32 func_00518D08(u32 value, u16 bits);
extern u32 func_00518D30(u32 value, u16 bits);
extern u32 func_00518D60(u32 value, u16 bits);
extern u32 func_00518DC0(u32 value, u16 bits);
/* code */
/* Converts a raw bit field with the decoder selected by type (unsigned, signed, ...). */
u32 func_00518CB0(u16 type, u32 value, u16 bits)
{
    u32 (*decoders[4])(u32 value, u16 bits) = { func_00518D08, func_00518D30, func_00518D60, func_00518DC0 };

    return decoders[type](value, bits);
}
