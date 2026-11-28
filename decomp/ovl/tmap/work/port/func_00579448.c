#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern u32 func_005178B8(u32 value, u16 bits);
extern u32 func_00517860(u32 value, u16 bits);
extern u32 func_00517888(u32 value, u16 bits);
extern u32 func_00517918(u32 value, u16 bits);
/* code */
/* Converts a raw bit field with the decoder selected by type (unsigned, signed, ...). */
u32 func_00579448(u16 type, u32 value, u16 bits)
{
    u32 (*decoders[4])(u32 value, u16 bits) = { func_00517860, func_00517888, func_005178B8, func_00517918 };

    return decoders[type](value, bits);
}
