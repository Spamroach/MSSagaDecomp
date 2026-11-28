#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_0010E1F8(void);
extern void func_0010E618(void);
/* code */
/* Program entry: runs constructors, initializes the game and enters the main loop. */
int main(void)
{
    func_0010E1F8();
    func_0010E618();
    return 0;
}
