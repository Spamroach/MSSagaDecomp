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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0MulMatrix);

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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0InversMatrix);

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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00585830);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0RotMatrixZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0RotMatrixX);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0RotMatrixY);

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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ViewScreenMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0DropShadowMatrix);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0RotTransPersN);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0RotTransPers);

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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ClipScreen);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ClipScreen3);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVu0ClipAll);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", sceVpu0Reset);
