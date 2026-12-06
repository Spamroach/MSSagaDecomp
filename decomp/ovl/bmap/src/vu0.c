#include "common.h"

extern s32 DIntr(void);
extern s32 EIntr(void);
extern void sceVu0CopyVector(f32 *, f32 *);
extern void sceVu0RotMatrixZ(f32 [4][4], f32 [4][4], f32);
extern void sceVu0RotMatrixY(f32 [4][4], f32 [4][4], f32);
extern void sceVu0RotMatrixX(f32 [4][4], f32 [4][4], f32);
extern void sceVu0ScaleVector(f32 *, f32 *, f32);
extern void sceVu0Normalize(f32 *, f32 *);
extern void sceVu0TransposeMatrix(f32 [4][4], f32 [4][4]);
extern void sceVu0UnitMatrix(f32 [4][4]);
extern void sceVu0TransMatrix(f32 [4][4], f32 [4][4], f32 *);
extern void sceVu0InversMatrix(f32 [4][4], f32 [4][4]);
extern void sceVu0OuterProduct(f32 *, f32 *, f32 *);
extern void sceVu0MulMatrix(f32 [4][4], f32 [4][4], f32 [4][4]);

void sceVu0ApplyMatrix(f32 *out, f32 matrix[4][4], f32 *vector)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 16(%0)\n\t"
        "lqc2 $vf6, 32(%0)\n\t"
        "lqc2 $vf7, 48(%0)\n\t"
        "lqc2 $vf8, 0(%1)\n\t"
        "vmulax.xyzw ACC, $vf4, $vf8x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf8y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n\t"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n\t"
        "sqc2 $vf9, 0(%2)"
        :
        : "r"(matrix), "r"(vector), "r"(out)
        : "memory");
    if (enabled) EIntr();
}

void sceVu0MulMatrix(f32 dst[4][4], f32 left[4][4], f32 vertices[4][4])
{
    register f32 *dstCursor __asm__("$18") = (f32 *)dst;
    register f32 *verticesCursor __asm__("$16") = (f32 *)vertices;
    s32 enabled = DIntr();

    /* Transform each column of the right matrix with the left matrix. */
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "lqc2 $vf4, 0x0(%2)\n\t"
        "lqc2 $vf5, 0x10(%2)\n\t"
        "lqc2 $vf6, 0x20(%2)\n\t"
        "lqc2 $vf7, 0x30(%2)\n\t"
        "addiu $7, $0, 0x4\n\t"
        "1:\n\t"
        "lqc2 $vf8, 0x0(%1)\n\t"
        "vmulax.xyzw ACC, $vf4, $vf8x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf8y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n\t"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n\t"
        "sqc2 $vf9, 0x0(%0)\n\t"
        "addi $7, $7, -0x1\n\t"
        "addi %1, %1, 0x10\n\t"
        "bne $0, $7, 1b\n\t"
        "addi %0, %0, 0x10\n\t"
        ".set pop"
        : "+r"(dstCursor), "+r"(verticesCursor)
        : "r"(left)
        : "$7", "memory");
    if (enabled) EIntr();
}

void sceVu0OuterProduct(f32 *out, f32 *left, f32 *right)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "vopmula.xyz ACC, $vf4, $vf5\n\t"
        "vopmsub.xyz $vf6, $vf5, $vf4\n\t"
        "vsub.w $vf6, $vf6, $vf6\n\t"
        "sqc2 $vf6, 0(%2)"
        :
        : "r"(left), "r"(right), "r"(out)
        : "memory");
    if (enabled) EIntr();
}

f32 sceVu0InnerProduct(f32 *left, f32 *right)
{
    f32 result;
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf5, $vf4, $vf5\n\t"
        "vaddy.x $vf5, $vf5, $vf5y\n\t"
        "vaddz.x $vf5, $vf5, $vf5z\n\t"
        "qmfc2 $2, $vf5\n\t"
        "mtc1 $2, %0"
        : "=f"(result) : "r"(left), "r"(right) : "$2", "memory");
    if (enabled) EIntr();
    return result;
}

void sceVu0Normalize(f32 *out, f32 *in)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vmul.xyz $vf5, $vf4, $vf4\n\t"
        "vaddy.x $vf5, $vf5, $vf5y\n\t"
        "vaddz.x $vf5, $vf5, $vf5z\n\t"
        "vsqrt Q, $vf5x\n\t"
        "vwaitq\n\t"
        "vaddq.x $vf5, $vf0, Q\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vdiv Q, $vf0w, $vf5x\n\t"
        "vsub.xyzw $vf6, $vf0, $vf0\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf6, $vf4, Q\n\t"
        "sqc2 $vf6, 0(%1)"
        :
        : "r"(in), "r"(out)
        : "memory");
    if (enabled) EIntr();
}

void sceVu0TransposeMatrix(f32 out[4][4], f32 in[4][4])
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lq $8, 0(%0)\n\t"
        "lq $9, 16(%0)\n\t"
        "lq $10, 32(%0)\n\t"
        "lq $11, 48(%0)\n\t"
        "pextlw $12, $9, $8\n\t"
        "pextuw $13, $9, $8\n\t"
        "pextlw $14, $11, $10\n\t"
        "pextuw $15, $11, $10\n\t"
        "pcpyld $8, $14, $12\n\t"
        "pcpyud $9, $12, $14\n\t"
        "pcpyld $10, $15, $13\n\t"
        "pcpyud $11, $13, $15\n\t"
        "sq $8, 0(%1)\n\t"
        "sq $9, 16(%1)\n\t"
        "sq $10, 32(%1)\n\t"
        "sq $11, 48(%1)"
        :
        : "r"(in), "r"(out)
        : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    if (enabled) EIntr();
}

void sceVu0InversMatrix(f32 out[4][4], f32 in[4][4])
{
    s32 enabled = DIntr();

    /* Transpose the rotation and apply its negative to the translation. */
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "lq $8, 0x0(%1)\n\t"
        "lq $9, 0x10(%1)\n\t"
        "lq $10, 0x20(%1)\n\t"
        "lqc2 $vf4, 0x30(%1)\n\t"
        "vmove.xyzw $vf5, $vf4\n\t"
        "vsub.xyz $vf4, $vf4, $vf4\n\t"
        "vmove.xyzw $vf9, $vf4\n\t"
        "qmfc2 $11, $vf4\n\t"
        "pextlw $12, $9, $8\n\t"
        "pextuw $13, $9, $8\n\t"
        "pextlw $14, $11, $10\n\t"
        "pextuw $15, $11, $10\n\t"
        "pcpyld $8, $14, $12\n\t"
        "pcpyud $9, $12, $14\n\t"
        "pcpyld $10, $15, $13\n\t"
        "qmtc2 $8, $vf6\n\t"
        "qmtc2 $9, $vf7\n\t"
        "qmtc2 $10, $vf8\n\t"
        "vmulax.xyz ACC, $vf6, $vf5x\n\t"
        "vmadday.xyz ACC, $vf7, $vf5y\n\t"
        "vmaddz.xyz $vf4, $vf8, $vf5z\n\t"
        "vsub.xyz $vf4, $vf9, $vf4\n\t"
        "sq $8, 0x0(%0)\n\t"
        "sq $9, 0x10(%0)\n\t"
        "sq $10, 0x20(%0)\n\t"
        "sqc2 $vf4, 0x30(%0)\n\t"
        ".set pop"
        :
        : "r"(out), "r"(in)
        : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    if (enabled) EIntr();
}

void sceVu0DivVector(f32 *out, f32 *in, f32 scalar)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "mfc1 $8, %2\n\t"
        "qmtc2 $8, $vf5\n\t"
        "vdiv Q, $vf0w, $vf5x\n\t"
        "vwaitq\n\t"
        "vmulq.xyzw $vf4, $vf4, Q\n\t"
        "sqc2 $vf4, 0(%1)"
        :
        : "r"(in), "r"(out), "f"(scalar)
        : "$8", "memory");
    if (enabled) EIntr();
}

void sceVu0DivVectorXYZ(f32 *out, f32 *in, f32 scalar)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "mfc1 $8, %2\n\t"
        "qmtc2 $8, $vf5\n\t"
        "vdiv Q, $vf0w, $vf5x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf4, $vf4, Q\n\t"
        "sqc2 $vf4, 0(%1)"
        :
        : "r"(in), "r"(out), "f"(scalar)
        : "$8", "memory");
    if (enabled) EIntr();
}

void sceVu0InterVector(f32 *out, f32 *first, f32 *second, f32 weight)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "mfc1 $8, %3\n\t"
        "qmtc2 $8, $vf6\n\t"
        "vaddw.x $vf7, $vf0, $vf0w\n\t"
        "vsub.x $vf8, $vf7, $vf6\n\t"
        "vmulax.xyzw ACC, $vf4, $vf6x\n\t"
        "vmaddx.xyzw $vf9, $vf5, $vf8x\n\t"
        "sqc2 $vf9, 0(%2)"
        :
        : "r"(first), "r"(second), "r"(out), "f"(weight)
        : "$8", "memory");
    if (enabled) EIntr();
}

void sceVu0AddVector(f32 *out, f32 *left, f32 *right)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "vadd.xyzw $vf6, $vf4, $vf5\n\t"
        "sqc2 $vf6, 0(%2)"
        :
        : "r"(left), "r"(right), "r"(out)
        : "memory");
    if (enabled) EIntr();
}

void sceVu0SubVector(f32 *out, f32 *left, f32 *right)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "vsub.xyzw $vf6, $vf4, $vf5\n\t"
        "sqc2 $vf6, 0(%2)"
        :
        : "r"(left), "r"(right), "r"(out)
        : "memory");
    if (enabled) EIntr();
}

void sceVu0MulVector(f32 *out, f32 *left, f32 *right)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyzw $vf6, $vf4, $vf5\n\t"
        "sqc2 $vf6, 0(%2)"
        :
        : "r"(left), "r"(right), "r"(out)
        : "memory");
    if (enabled) EIntr();
}

void sceVu0ScaleVector(f32 *out, f32 *in, f32 scalar)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "mfc1 $8, %2\n\t"
        "qmtc2 $8, $vf5\n\t"
        "vmulx.xyzw $vf6, $vf4, $vf5x\n\t"
        "sqc2 $vf6, 0(%1)"
        :
        : "r"(in), "r"(out), "f"(scalar)
        : "$8", "memory");
    if (enabled) EIntr();
}

void sceVu0TransMatrix(f32 out[4][4], f32 in[4][4], f32 *translation)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 48(%0)\n\t"
        "lq $7, 0(%0)\n\t"
        "lq $8, 16(%0)\n\t"
        "lq $9, 32(%0)\n\t"
        "vadd.xyz $vf5, $vf5, $vf4\n\t"
        "sq $7, 0(%2)\n\t"
        "sq $8, 16(%2)\n\t"
        "sq $9, 32(%2)\n\t"
        "sqc2 $vf5, 48(%2)"
        :
        : "r"(in), "r"(translation), "r"(out)
        : "$7", "$8", "$9", "memory");
    if (enabled) EIntr();
}

void sceVu0CopyVector(f32 *out, f32 *in)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lq $6, 0(%0)\n\t"
        "sq $6, 0(%1)"
        :
        : "r"(in), "r"(out)
        : "$6", "memory");
    if (enabled) EIntr();
}

void sceVu0CopyMatrix(f32 out[4][4], f32 in[4][4])
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lq $6, 0(%0)\n\t"
        "lq $7, 16(%0)\n\t"
        "lq $8, 32(%0)\n\t"
        "lq $9, 48(%0)\n\t"
        "sq $6, 0(%1)\n\t"
        "sq $7, 16(%1)\n\t"
        "sq $8, 32(%1)\n\t"
        "sq $9, 48(%1)"
        :
        : "r"(in), "r"(out)
        : "$6", "$7", "$8", "$9", "memory");
    if (enabled) EIntr();
}

void sceVu0FTOI4Vector(s32 *out, f32 *in)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vftoi4.xyzw $vf5, $vf4\n\t"
        "sqc2 $vf5, 0(%1)"
        :
        : "r"(in), "r"(out)
        : "memory");
    if (enabled) EIntr();
}

void sceVu0FTOI0Vector(s32 *out, f32 *in)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vftoi0.xyzw $vf5, $vf4\n\t"
        "sqc2 $vf5, 0(%1)"
        :
        : "r"(in), "r"(out)
        : "memory");
    if (enabled) EIntr();
}

void sceVu0ITOF4Vector(f32 *out, s32 *in)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vitof4.xyzw $vf5, $vf4\n\t"
        "sqc2 $vf5, 0(%1)"
        :
        : "r"(in), "r"(out)
        : "memory");
    if (enabled) EIntr();
}

void sceVu0ITOF0Vector(f32 *out, s32 *in)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vitof0.xyzw $vf5, $vf4\n\t"
        "sqc2 $vf5, 0(%1)"
        :
        : "r"(in), "r"(out)
        : "memory");
    if (enabled) EIntr();
}

void sceVu0UnitMatrix(f32 out[4][4])
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "vsub.xyzw $vf4, $vf0, $vf0\n\t"
        "vadd.w $vf4, $vf4, $vf0\n\t"
        "vmr32.xyzw $vf5, $vf4\n\t"
        "vmr32.xyzw $vf6, $vf5\n\t"
        "vmr32.xyzw $vf7, $vf6\n\t"
        "sqc2 $vf4, 48(%0)\n\t"
        "sqc2 $vf5, 32(%0)\n\t"
        "sqc2 $vf6, 16(%0)\n\t"
        "sqc2 $vf7, 0(%0)"
        :
        : "r"(out)
        : "memory");
    if (enabled) EIntr();
}

extern const f32 D_0059B6C0[4];

/* Called by the VU rotation kernels with the reduced angle in vf6.x and
 * the cosine sign in a3. Returns the signed cosine of the reduced angle
 * in vf4.x and its sine in vf4.y. */
void func_00585830(void)
{
    register const f32 *coefficients __asm__("$8") = D_0059B6C0;

    /* Evaluate the odd sine polynomial, then take sqrt(1 - sine squared). */
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "lqc2 $vf5, 0(%0)\n\t"
        "vmr32.w $vf6, $vf6\n\t"
        "vaddx.x $vf4, $vf0, $vf6x\n\t"
        "vmul.x $vf6, $vf6, $vf6\n\t"
        "vmulx.yzw $vf4, $vf4, $vf0x\n\t"
        "vmulw.xyzw $vf8, $vf5, $vf6w\n\t"
        "vsub.xyzw $vf5, $vf0, $vf0\n\t"
        "vmulx.xyzw $vf8, $vf8, $vf6x\n\t"
        "vmulx.xyz $vf8, $vf8, $vf6x\n\t"
        "vaddw.x $vf4, $vf4, $vf8w\n\t"
        "vmulx.xy $vf8, $vf8, $vf6x\n\t"
        "vaddz.x $vf4, $vf4, $vf8z\n\t"
        "vmulx.x $vf8, $vf8, $vf6x\n\t"
        "vaddy.x $vf4, $vf4, $vf8y\n\t"
        "vaddx.x $vf4, $vf4, $vf8x\n\t"
        "vaddx.xy $vf4, $vf5, $vf4x\n\t"
        /* Recover the cosine magnitude from the sine in vf4.x. */
        "vmul.x $vf7, $vf4, $vf4\n\t"
        "vsubx.w $vf7, $vf0, $vf7x\n\t"
        "vsqrt Q, $vf7w\n\t"
        "vwaitq\n\t"
        "bnez $7, 1f\n\t"
        "vaddq.x $vf7, $vf0, Q\n\t"
        "b 2f\n\t"
        "vaddx.x $vf4, $vf5, $vf7x\n\t"
        "1: vsubx.x $vf4, $vf5, $vf7x\n\t"
        "2:\n\t"
        ".set pop"
        : : "r"(coefficients) : "memory");
}

/* Reduce the angle about pi/2 and call the shared polynomial kernel.
 * The helper preserves v0 (interrupt state) and uses a2 to save ra. */
#define VU_ROTATION_ANGLE(join, angle) \
    __asm__ volatile( \
        ".set push\n\t.set noreorder\n\t.set noat\n\t" \
        "mtc1 $0, $f0\n\tc.lt.s %0, $f0\n\t" \
        "li $1, 0x3fc90fdb\n\tmtc1 $1, $f0\n\t" \
        "bc1f 1f\n\tnop\n\t" \
        "add.s %0, $f0, %0\n\tj " #join "\n\taddiu $7, $0, 1\n\t" \
        "1: sub.s %0, $f0, %0\n\tdaddu $7, $0, $0\n\t" \
        ".globl " #join "\n\t.type " #join ", @function\n\t" #join ":\n\t" \
        "mfc1 $8, %0\n\tqmtc2 $8, $vf6\n\t" \
        "daddu $6, $31, $0\n\tjal func_00585830\n\tnop\n\t" \
        "daddu $31, $6, $0\n\t.set pop" \
        : "+f"(angle) : : "$6", "$7", "$8", "$f0", "memory")

/* Multiply four input columns by the rotation basis in vf6 through vf9. */
#define VU_ROTATE_COLUMNS \
        ".set push\n\t.set noreorder\n\t" \
        "addiu $7, $0, 4\n\t" \
        "1: lqc2 $vf4, 0(%1)\n\t" \
        "vmulax.xyzw ACC, $vf6, $vf4x\n\t" \
        "vmadday.xyzw ACC, $vf7, $vf4y\n\t" \
        "vmaddaz.xyzw ACC, $vf8, $vf4z\n\t" \
        "vmaddw.xyzw $vf5, $vf9, $vf4w\n\t" \
        "sqc2 $vf5, 0(%0)\n\t" \
        "addi $7, $7, -1\n\taddi %1, %1, 16\n\t" \
        "bne $0, $7, 1b\n\taddi %0, %0, 16\n\t.set pop"

void sceVu0RotMatrixZ(f32 out[4][4], f32 in[4][4], f32 angle)
{
    register f32 *dst __asm__("$17") = (f32 *)out;
    register f32 *src __asm__("$16") = (f32 *)in;
    s32 enabled = DIntr();

    VU_ROTATION_ANGLE(func_005858FC, angle);
    /* Set up the four columns of the Z rotation basis. */
    __asm__ volatile(
        "vmove.xyzw $vf6, $vf5\n\t"
        "vmove.xyzw $vf7, $vf5\n\t"
        "vmove.xyzw $vf9, $vf0\n\t"
        "vsub.xyz $vf9, $vf9, $vf9\n\t"
        "vmr32.xyzw $vf8, $vf9\n\t"
        "vsub.zw $vf4, $vf4, $vf4\n\t"
        "vaddx.y $vf6, $vf5, $vf4x\n\t"
        "vaddy.x $vf6, $vf5, $vf4y\n\t"
        "vsubx.x $vf7, $vf5, $vf4x\n\t"
        "vaddy.y $vf7, $vf5, $vf4y\n\t"
        VU_ROTATE_COLUMNS
        : "+r"(dst), "+r"(src)
        : : "$7", "memory");
    if (enabled) EIntr();
}

void sceVu0RotMatrixX(f32 out[4][4], f32 in[4][4], f32 angle)
{
    register f32 *dst __asm__("$17") = (f32 *)out;
    register f32 *src __asm__("$16") = (f32 *)in;
    s32 enabled = DIntr();

    VU_ROTATION_ANGLE(func_005859EC, angle);
    /* Set up the four columns of the X rotation basis. */
    __asm__ volatile(
        "vmove.xyzw $vf6, $vf5\n\t"
        "vmove.xyzw $vf7, $vf5\n\t"
        "vmove.xyzw $vf8, $vf5\n\t"
        "vmove.xyzw $vf9, $vf5\n\t"
        "vaddw.x $vf6, $vf5, $vf0w\n\t"
        "vaddw.w $vf9, $vf5, $vf0w\n\t"
        "vsub.zw $vf4, $vf4, $vf4\n\t"
        "vaddx.z $vf7, $vf5, $vf4x\n\t"
        "vaddy.y $vf7, $vf5, $vf4y\n\t"
        "vsubx.y $vf8, $vf5, $vf4x\n\t"
        "vaddy.z $vf8, $vf5, $vf4y\n\t"
        VU_ROTATE_COLUMNS
        : "+r"(dst), "+r"(src)
        : : "$7", "memory");
    if (enabled) EIntr();
}

void sceVu0RotMatrixY(f32 out[4][4], f32 in[4][4], f32 angle)
{
    register f32 *dst __asm__("$17") = (f32 *)out;
    register f32 *src __asm__("$16") = (f32 *)in;
    s32 enabled = DIntr();

    VU_ROTATION_ANGLE(func_00585AE4, angle);
    /* Set up the four columns of the Y rotation basis. */
    __asm__ volatile(
        "vmove.xyzw $vf6, $vf5\n\t"
        "vmove.xyzw $vf7, $vf5\n\t"
        "vmove.xyzw $vf8, $vf5\n\t"
        "vmove.xyzw $vf9, $vf5\n\t"
        "vaddw.y $vf7, $vf5, $vf0w\n\t"
        "vaddw.w $vf9, $vf5, $vf0w\n\t"
        "vsub.zw $vf4, $vf4, $vf4\n\t"
        "vsubx.z $vf6, $vf5, $vf4x\n\t"
        "vaddy.x $vf6, $vf5, $vf4y\n\t"
        "vaddx.x $vf8, $vf5, $vf4x\n\t"
        "vaddy.z $vf8, $vf5, $vf4y\n\t"
        VU_ROTATE_COLUMNS
        : "+r"(dst), "+r"(src)
        : : "$7", "memory");
    if (enabled) EIntr();
}

#undef VU_ROTATION_ANGLE
#undef VU_ROTATE_COLUMNS

void sceVu0RotMatrix(f32 out[4][4], f32 in[4][4], f32 angles[4])
{
    sceVu0RotMatrixZ(out, in, angles[2]);
    sceVu0RotMatrixY(out, out, angles[1]);
    sceVu0RotMatrixX(out, out, angles[0]);
}

void sceVu0ClampVector(f32 *out, f32 *in, f32 minimum, f32 maximum)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "mfc1 $8, %2\n\t"
        "mfc1 $9, %3\n\t"
        "lqc2 $vf6, 0(%0)\n\t"
        "qmtc2 $8, $vf4\n\t"
        "qmtc2 $9, $vf5\n\t"
        "vmaxx.xyzw $vf6, $vf6, $vf4x\n\t"
        "vminix.xyzw $vf6, $vf6, $vf5x\n\t"
        "sqc2 $vf6, 0(%1)"
        :
        : "r"(in), "r"(out), "f"(minimum), "f"(maximum)
        : "$8", "$9", "memory");
    if (enabled) EIntr();
}

void sceVu0CameraMatrix(f32 out[4][4], f32 *position, f32 *forward, f32 *up)
{
    f32 basis[4][4] __attribute__((aligned(16)));
    f32 right[4] __attribute__((aligned(16)));

    sceVu0UnitMatrix(basis);
    sceVu0OuterProduct(right, up, forward);
    sceVu0Normalize(basis[0], right);
    sceVu0Normalize(basis[2], forward);
    sceVu0OuterProduct(basis[1], basis[2], basis[0]);
    sceVu0TransMatrix(basis, basis, position);
    sceVu0InversMatrix(out, basis);
}

void sceVu0NormalLightMatrix(f32 out[4][4], f32 *first, f32 *second, f32 *third)
{
    f32 direction[4] __attribute__((aligned(16)));
    sceVu0ScaleVector(direction, first, -1.0f);
    sceVu0Normalize(out[0], direction);
    sceVu0ScaleVector(direction, second, -1.0f);
    sceVu0Normalize(out[1], direction);
    sceVu0ScaleVector(direction, third, -1.0f);
    sceVu0Normalize(out[2], direction);
    out[3][0] = out[3][1] = out[3][2] = 0.0f;
    out[3][3] = 1.0f;
    sceVu0TransposeMatrix(out, out);
}

void sceVu0LightColorMatrix(f32 out[4][4], f32 *first, f32 *second, f32 *third, f32 *ambient)
{
    sceVu0CopyVector(out[0], first);
    sceVu0CopyVector(out[1], second);
    sceVu0CopyVector(out[2], third);
    sceVu0CopyVector(out[3], ambient);
}

/* Compose the perspective projection and the scale and offset of the viewport. */
void sceVu0ViewScreenMatrix(f32 out[4][4], f32 distance, f32 scaleX, f32 scaleY, f32 centerX,
                            f32 centerY, f32 zMin, f32 zMax, f32 nearPlane, f32 farPlane)
{
    f32 screen[4][4] __attribute__((aligned(16)));
    f32 depthOffset = (-zMax * nearPlane + zMin * farPlane) / (-nearPlane + farPlane);
    f32 depthScale = farPlane * nearPlane * (-zMin + zMax) / (-nearPlane + farPlane);

    sceVu0UnitMatrix(out);
    out[0][0] = distance;
    out[1][1] = distance;
    *(u32 *)&out[2][2] = 0;
    *(u32 *)&out[3][3] = 0;
    out[3][2] = 1.0f;
    out[2][3] = 1.0f;
    sceVu0UnitMatrix(screen);
    screen[0][0] = scaleX;
    screen[1][1] = scaleY;
    screen[2][2] = depthScale;
    screen[3][0] = centerX;
    screen[3][1] = centerY;
    screen[3][2] = depthOffset;
    sceVu0MulMatrix(out, screen, out);
}

/* Construct a homogeneous shadow matrix for a point or directional light. */
void sceVu0DropShadowMatrix(f32 matrix[4][4], f32 *light, s32 mode, f32 x, f32 y, f32 z)
{
    if (mode != 0) {
        f32 lx = light[0];
        f32 ly = light[1];
        f32 lz = light[2];
        f32 dot = x * lx + y * ly + z * lz;
        f32 depth = 1.0f - dot;

        matrix[0][0] = x * lx + depth;
        matrix[1][0] = y * lx;
        matrix[2][0] = z * lx;
        matrix[3][0] = -lx;
        matrix[0][1] = x * ly;
        matrix[1][1] = y * ly + depth;
        matrix[2][1] = z * ly;
        matrix[3][1] = -ly;
        matrix[0][2] = x * lz;
        matrix[1][2] = y * lz;
        matrix[2][2] = z * lz + depth;
        matrix[3][2] = -lz;
        matrix[0][3] = x;
        matrix[1][3] = y;
        matrix[2][3] = z;
        matrix[3][3] = depth - 1.0f;
    } else {
        f32 lx = light[0];
        f32 ly = light[1];
        f32 lz = light[2];
        f32 dot = x * lx + y * ly + z * lz;
        f32 factor = -1.0f / dot;

        matrix[0][0] = factor * (x * lx - dot);
        matrix[1][0] = factor * (y * lx);
        matrix[2][0] = factor * (z * lx);
        matrix[3][0] = factor * -lx;
        matrix[0][1] = factor * (x * ly);
        matrix[1][1] = factor * (y * ly - dot);
        matrix[2][1] = factor * (z * ly);
        matrix[3][1] = factor * -ly;
        matrix[0][2] = factor * (x * lz);
        matrix[1][2] = factor * (y * lz);
        matrix[2][2] = factor * (z * lz - dot);
        matrix[3][2] = factor * -lz;
        matrix[0][3] = 0.0f;
        matrix[1][3] = 0.0f;
        matrix[2][3] = 0.0f;
        matrix[3][3] = factor * -dot;
    }
}

void sceVu0RotTransPersN(s32 *dst, f32 matrix[4][4], f32 *vertices, s32 remaining, s32 mode)
{
    register s32 *dstCursor __asm__("$20") = dst;
    register f32 *matrixCursor __asm__("$19") = (f32 *)matrix;
    register f32 *verticesCursor __asm__("$18") = (f32 *)vertices;
    register s32 remainingCursor __asm__("$17") = remaining;
    register s32 modeCursor __asm__("$16") = mode;
    s32 enabled = DIntr();

    /* Project successive vertices using the same transform and conversion mode. */
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "lqc2 $vf4, 0x0(%3)\n\t"
        "lqc2 $vf5, 0x10(%3)\n\t"
        "lqc2 $vf6, 0x20(%3)\n\t"
        "lqc2 $vf7, 0x30(%3)\n\t"
        "1:\n\t"
        "lqc2 $vf8, 0x0(%1)\n\t"
        "vmulax.xyzw ACC, $vf4, $vf8x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf8y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n\t"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n\t"
        "vdiv Q, $vf0w, $vf9w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf9, $vf9, Q\n\t"
        "beqz %4, 2f\n\t"
        "vftoi4.xyzw $vf10, $vf9\n\t"
        "vftoi0.zw $vf10, $vf9\n\t"
        "2:\n\t"
        "sqc2 $vf10, 0x0(%0)\n\t"
        "addi %2, %2, -0x1\n\t"
        "addi %1, %1, 0x10\n\t"
        "bne $0, %2, 1b\n\t"
        "addi %0, %0, 0x10\n\t"
        ".set pop"
        : "+r"(dstCursor), "+r"(verticesCursor), "+r"(remainingCursor)
        : "r"(matrixCursor), "r"(modeCursor)
        : "memory");
    if (enabled) EIntr();
}

void sceVu0RotTransPers(s32 *out, f32 matrix[4][4], f32 *vertex, s32 mode)
{
    s32 enabled = DIntr();

    /* Transform the vertex, divide by W, and convert to screen coordinates. */
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "lqc2 $vf4, 0x0(%1)\n\t"
        "lqc2 $vf5, 0x10(%1)\n\t"
        "lqc2 $vf6, 0x20(%1)\n\t"
        "lqc2 $vf7, 0x30(%1)\n\t"
        "lqc2 $vf8, 0x0(%2)\n\t"
        "vmulax.xyzw ACC, $vf4, $vf8x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf8y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n\t"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n\t"
        "vdiv Q, $vf0w, $vf9w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf9, $vf9, Q\n\t"
        "beqz %3, 1f\n\t"
        "vftoi4.xyzw $vf10, $vf9\n\t"
        "vftoi0.zw $vf10, $vf9\n\t"
        "1:\n\t"
        "sqc2 $vf10, 0x0(%0)\n\t"
        ".set pop"
        :
        : "r"(out), "r"(matrix), "r"(vertex), "r"(mode)
        : "memory");
    if (enabled) EIntr();
}

void sceVu0CopyVectorXYZ(f32 *out, f32 *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

void sceVu0InterVectorXYZ(f32 *out, f32 *first, f32 *second, f32 weight)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "mfc1 $8, %3\n\t"
        "qmtc2 $8, $vf6\n\t"
        "vmove.w $vf9, $vf4\n\t"
        "vaddw.x $vf7, $vf0, $vf0w\n\t"
        "vsub.x $vf8, $vf7, $vf6\n\t"
        "vmulax.xyz ACC, $vf4, $vf6x\n\t"
        "vmaddx.xyz $vf9, $vf5, $vf8x\n\t"
        "sqc2 $vf9, 0(%2)"
        :
        : "r"(first), "r"(second), "r"(out), "f"(weight)
        : "$8", "memory");
    if (enabled) EIntr();
}

void sceVu0ScaleVectorXYZ(f32 *out, f32 *in, f32 scalar)
{
    s32 enabled = DIntr();

    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "mfc1 $8, %2\n\t"
        "qmtc2 $8, $vf5\n\t"
        "vmulx.xyz $vf4, $vf4, $vf5x\n\t"
        "sqc2 $vf4, 0(%1)"
        :
        : "r"(in), "r"(out), "f"(scalar)
        : "$8", "memory");
    if (enabled) EIntr();
}

s32 sceVu0ClipScreen(f32 *vertex)
{
    s32 result;
    register s32 clipped __asm__("$3");
    s32 enabled = DIntr();

    /* Test the screen coordinates against the VU clipping bounds. */
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "vsub.xyzw $vf4, $vf0, $vf0\n\t"
        "lui %0, 0x4580\n\t"
        "dsll %0, %0, 16\n\t"
        "ori %0, %0, 0x4580\n\t"
        "dsll %0, %0, 16\n\t"
        "lqc2 $vf7, 0x0(%1)\n\t"
        "qmtc2 %0, $vf6\n\t"
        "ctc2 $0, $vi16\n\t"
        "vsub.xyw $vf5, $vf7, $vf4\n\t"
        "vsub.xy $vf5, $vf6, $vf7\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "cfc2 %0, $vi16\n\t"
        "andi %0, %0, 0xC0\n\t"
        ".set pop"
        : "=r"(clipped)
        : "r"(vertex)
        : "memory");
    result = clipped;
    if (enabled) EIntr();
    return result;
}

s32 sceVu0ClipScreen3(f32 *first, f32 *second, f32 *third)
{
    s32 result;
    register s32 clipped __asm__("$3");
    s32 enabled = DIntr();

    /* Test the screen coordinates against the VU clipping bounds. */
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "vsub.xyzw $vf4, $vf0, $vf0\n\t"
        "lui %0, 0x4580\n\t"
        "dsll %0, %0, 16\n\t"
        "ori %0, %0, 0x4580\n\t"
        "dsll %0, %0, 16\n\t"
        "lqc2 $vf6, 0x0(%1)\n\t"
        "lqc2 $vf8, 0x0(%2)\n\t"
        "lqc2 $vf9, 0x0(%3)\n\t"
        "qmtc2 %0, $vf7\n\t"
        "ctc2 $0, $vi16\n\t"
        "vsub.xyw $vf5, $vf6, $vf4\n\t"
        "vsub.xy $vf5, $vf7, $vf6\n\t"
        "vsub.xyw $vf5, $vf8, $vf4\n\t"
        "vsub.xy $vf5, $vf7, $vf8\n\t"
        "vsub.xyw $vf5, $vf9, $vf4\n\t"
        "vsub.xy $vf5, $vf7, $vf9\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "cfc2 %0, $vi16\n\t"
        "andi %0, %0, 0xC0\n\t"
        ".set pop"
        : "=r"(clipped)
        : "r"(first), "r"(second), "r"(third)
        : "memory");
    result = clipped;
    if (enabled) EIntr();
    return result;
}

s32 sceVu0ClipAll(f32 *lower, f32 *upper, f32 matrix[4][4], f32 *vertices, s32 remaining)
{
    s32 result;
    register s32 clipped __asm__("$3");
    register f32 *verticesCursor __asm__("$17") = (f32 *)vertices;
    register s32 remainingCursor __asm__("$16") = remaining;
    s32 enabled = DIntr();

    /* Stop at the first vertex inside the transformed bounds. */
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "lqc2 $vf8, 0x0(%1)\n\t"
        "lqc2 $vf4, 0x0(%5)\n\t"
        "lqc2 $vf5, 0x10(%5)\n\t"
        "lqc2 $vf6, 0x20(%5)\n\t"
        "lqc2 $vf7, 0x30(%5)\n\t"
        "lqc2 $vf9, 0x0(%3)\n\t"
        "lqc2 $vf10, 0x0(%4)\n\t"
        "lqc2 $vf11, 0x0(%3)\n\t"
        "lqc2 $vf12, 0x0(%4)\n\t"
        "1:\n\t"
        "vmulax.xyzw ACC, $vf4, $vf8x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf8y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n\t"
        "vmaddw.xyzw $vf8, $vf7, $vf8w\n\t"
        "vmulw.xyz $vf11, $vf9, $vf8w\n\t"
        "vmulw.xyz $vf12, $vf10, $vf8w\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "ctc2 $0, $vi16\n\t"
        "vsub.xyw $vf11, $vf8, $vf11\n\t"
        "vsub.xyw $vf12, $vf12, $vf8\n\t"
        "vmove.w $vf11, $vf9\n\t"
        "vmove.w $vf12, $vf10\n\t"
        "vnop\n\t"
        "addi %1, %1, 0x10\n\t"
        "lqc2 $vf8, 0x0(%1)\n\t"
        "addi %2, %2, -0x1\n\t"
        "cfc2 %0, $vi16\n\t"
        "andi %0, %0, 0xC0\n\t"
        "beqz %0, 2f\n\t"
        "nop\n\t"
        "bne $0, %2, 1b\n\t"
        "nop\n\t"
        "addi %0, $0, 0x1\n\t"
        "2:\n\t"
        ".set pop"
        : "=r"(clipped), "+r"(verticesCursor), "+r"(remainingCursor)
        : "r"(lower), "r"(upper), "r"(matrix)
        : "memory");
    result = clipped;
    if (enabled) EIntr();
    return result;
}

void sceVpu0Reset(void)
{
    extern u128 D_0059B6D0[];
    s32 enabled = DIntr();

    *(volatile u32 *)0x10003830 = 0;
    *(volatile u32 *)0x10003820 = 0;
    *(volatile u32 *)0x10003810 = 1;
    __asm__ volatile(
        "cfc2 $8, $vi28\n\t"
        "ori $8, $8, 2\n\t"
        "ctc2 $8, $vi28\n\t"
        "sync.p"
        : : : "$8", "memory");
    /* Send both quadwords of the reset packet to the VIF0 FIFO. */
    __asm__ volatile(
        "lui $5, %%hi(%0)\n\t"
        "lui $6, 0x1000\n\t"
        "addiu $5, $5, %%lo(%0)\n\t"
        "ori $6, $6, 0x4000\n\t"
        "lq $3, 0($5)\n\t"
        "sq $3, 0($6)\n\t"
        "lq $4, 16($5)\n\t"
        "sq $4, 0($6)"
        : : "i"(D_0059B6D0) : "$3", "$4", "$5", "$6", "memory");
    if (enabled) EIntr();
}

/* The next retail object starts on a 16-byte boundary. */
__asm__(".balign 16");
