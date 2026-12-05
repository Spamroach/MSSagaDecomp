#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern char *strcpy(char *dst, const char *src);
/* code */
/* Copies the name of a character into `dst`. */
void WINCMN_GetCharaName(u8 charaNo, char *dst)
{
    u8 *chara;

    RpgNaibu_GetMikataData(charaNo, (void **)&chara);
    strcpy(dst, (char *)(0x01FDE880 + chara[0] * 0x78));
}
