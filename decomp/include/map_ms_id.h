#ifndef MAP_MS_ID_H
#define MAP_MS_ID_H

/* Keep the masked ID unsigned for the EE compiler's bounds check. */
#ifdef __mips__
#define MAP_IS_ENEMY_MS(id) ({ u32 delta = ((id) - 0x2EE) & 0xFFFF; __asm__("" : "+r"(delta)); delta < 0x10FU; })
#else
#define MAP_IS_ENEMY_MS(id) ((u32)(u16)((id) - 0x2EE) < 0x10FU)
#endif

#endif
