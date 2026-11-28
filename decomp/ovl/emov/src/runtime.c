/* Compiler startup routines linked after the emov game code. */
typedef void (*EmovInitializer)(void);
extern EmovInitializer *D_00526998;
extern EmovInitializer __CTOR_LIST__[];
extern int D_005388B0;

/* Advance the cursor before each call so nested shutdown resumes at the next entry. */
void __do_global_dtors(void)
{
    while (*D_00526998) {
        EmovInitializer *next = D_00526998 + 1;

        D_00526998 = next;
        (*(next - 1))();
    }
}

/* A leading -1 denotes a null-terminated list. Call constructors in reverse order. */
void __do_global_ctors(void)
{
    do {
        unsigned int i;
        unsigned long count = (unsigned long)(int)__CTOR_LIST__[0];

        if (count == (unsigned long)-1) {
            for (count = 0; __CTOR_LIST__[count + 1]; count++) {
            }
        }
        for (i = count; i > 0; i--) {
            __CTOR_LIST__[i]();
        }
    } while (0);
}

/* Mark initialization before running constructors, which may re-enter this routine. */
void __main(void)
{
    if (!D_005388B0) {
        D_005388B0 = 1;
        __do_global_ctors();
    }
}
