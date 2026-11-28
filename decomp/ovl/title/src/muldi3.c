/* Multiply the low words wide, then add both cross products to the high word. */
typedef union {
    unsigned long value;
    struct { unsigned int low, high; } word;
} DoubleWord;

unsigned long __muldi3(unsigned long u, unsigned long v)
{
    DoubleWord a, b, product, lowProduct;

    a.value = u;
    b.value = v;

    /* The MIPS libgcc multiply returns the low and high words in LO and HI. */
    __asm__("multu %2,%3"
            : "=l"(lowProduct.word.low), "=h"(lowProduct.word.high)
            : "d"(a.word.low), "d"(b.word.low));
    product.value = lowProduct.value;
    product.word.high += a.word.low * b.word.high + a.word.high * b.word.low;
    return product.value;
}
