/* Compiler startup shared by overlays. Each module supplies its own state symbols. */
typedef void (*Initializer)(void);
extern Initializer *DTOR_CURSOR;
extern Initializer __CTOR_LIST__[];
extern int CTORS_STARTED;

/* Advance the cursor before each call so nested shutdown resumes at the next entry. */
void __do_global_dtors(void)
{
    while (*DTOR_CURSOR) {
        Initializer *next = DTOR_CURSOR + 1;

        DTOR_CURSOR = next;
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
    if (!CTORS_STARTED) {
        CTORS_STARTED = 1;
        __do_global_ctors();
    }
}
