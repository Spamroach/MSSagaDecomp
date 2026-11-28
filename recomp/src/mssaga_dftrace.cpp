// Diagnostics: MSSAGA_DFTRACE=<count> logs the first <count> calls to the soft-double helpers
// fptodp / dpmul / dptofp (inputs and results), to check the 64-bit integer code they rely on.
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "game_overrides.h"
#include <ps2_recompiled_functions.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>

namespace
{
    int g_left = 0;
    double g_start = 0.0;
    const auto g_t0 = std::chrono::steady_clock::now();
    bool active()
    {
        return g_left > 0 && std::chrono::duration<double>(std::chrono::steady_clock::now() - g_t0).count() >= g_start;
    }

    double asDouble(uint64_t bits)
    {
        double d;
        std::memcpy(&d, &bits, sizeof(d));
        return d;
    }

    void wrap_fptodp(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const float in = ctx->f[12];
        fptodp_0x1315a0(rdram, ctx, runtime);
        if (std::getenv("MSSAGA_DFTRACE_FP") && active() && g_left--)
            std::fprintf(stderr, "[df] fptodp(%g) -> v0=%016llx (%g)\n", in,
                         static_cast<unsigned long long>(GPR_U64(ctx, 2)), asDouble(GPR_U64(ctx, 2)));
    }
    void wrap_dpmul(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint64_t a = GPR_U64(ctx, 4), b = GPR_U64(ctx, 5);
        dpmul_0x1301d8(rdram, ctx, runtime);
        if (std::getenv("MSSAGA_DFTRACE_FP") && active() && g_left--)
            std::fprintf(stderr, "[df] dpmul(%016llx=%g, %016llx=%g) -> %016llx (%g), expected %g\n",
                         static_cast<unsigned long long>(a), asDouble(a), static_cast<unsigned long long>(b), asDouble(b),
                         static_cast<unsigned long long>(GPR_U64(ctx, 2)), asDouble(GPR_U64(ctx, 2)), asDouble(a) * asDouble(b));
    }
    void wrap_dptofp(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint64_t a = GPR_U64(ctx, 4);
        dptofp_0x1309a8(rdram, ctx, runtime);
        if (std::getenv("MSSAGA_DFTRACE_FP") && active() && g_left--)
            std::fprintf(stderr, "[df] dptofp(%016llx=%g) -> %g\n", static_cast<unsigned long long>(a), asDouble(a), ctx->f[0]);
    }


    float rdF(uint8_t *rdram, uint32_t addr)
    {
        float f;
        std::memcpy(&f, rdram + (addr & 0x01FFFFFFu), 4);
        return f;
    }
    void wrap_lookat(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t m = GPR_U32(ctx, 4), target = GPR_U32(ctx, 5), up = GPR_U32(ctx, 6);
        float pos[3] = {rdF(rdram, m + 0x30), rdF(rdram, m + 0x34), rdF(rdram, m + 0x38)};
        float tgt[3] = {rdF(rdram, target), rdF(rdram, target + 4), rdF(rdram, target + 8)};
        float upv[3] = {0, 0, 0};
        if (up)
            for (int i = 0; i < 3; ++i) upv[i] = rdF(rdram, up + 4 * i);
        B3D_SetMatrixLookAt_0x11b3e0(rdram, ctx, runtime);
        if (active() && g_left--)
        {
            std::fprintf(stderr, "[lookat] m=%08x pos=(%g %g %g) target=(%g %g %g) up@%08x=(%g %g %g)\n", m, pos[0], pos[1], pos[2],
                         tgt[0], tgt[1], tgt[2], up, upv[0], upv[1], upv[2]);
            for (int r = 0; r < 4; ++r)
                std::fprintf(stderr, "[lookat]   row%d=(%g %g %g)\n", r, rdF(rdram, m + 16 * r), rdF(rdram, m + 16 * r + 4), rdF(rdram, m + 16 * r + 8));
        }
    }


    const float *guestF(PS2Runtime *runtime, uint8_t *rdram, uint32_t addr)
    {
        if ((addr & 0xF0000000u) == 0x70000000u)
            return reinterpret_cast<const float *>(runtime->memory().getScratchpad() + (addr & 0x3FFFu));
        return reinterpret_cast<const float *>(rdram + (addr & 0x01FFFFFFu));
    }
    void printMatrix(const char *tag, const float *m)
    {
        std::fprintf(stderr, "[mmul]   %s right=(%g %g %g) up=(%g %g %g) at=(%g %g %g) pos=(%g %g %g)\n", tag,
                     m[0], m[1], m[2], m[4], m[5], m[6], m[8], m[9], m[10], m[12], m[13], m[14]);
    }
    void wrap_mmul(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t dst = GPR_U32(ctx, 4), a = GPR_U32(ctx, 5), b = GPR_U32(ctx, 6);
        float ma[16], mb[16];
        std::memcpy(ma, guestF(runtime, rdram, a), sizeof(ma));
        std::memcpy(mb, guestF(runtime, rdram, b), sizeof(mb));
        const uint32_t ra = GPR_U32(ctx, 31);
        RwMatrixMultiply_0x1b0e78(rdram, ctx, runtime);
        const float *md = guestF(runtime, rdram, dst);
        if (md[0] == 0.0f && md[1] == 0.0f && md[2] == 0.0f && (md[4] != 0.0f || md[5] != 0.0f || md[6] != 0.0f) && active() && g_left--)
        {
            std::fprintf(stderr, "[mmul] zero right: dst=%08x a=%08x b=%08x ra=%08x\n", dst, a, b, ra);
            printMatrix("a", ma);
            printMatrix("b", mb);
            printMatrix("dst", md);
        }
    }

    void applyDfTrace(PS2Runtime &runtime)
    {
        const char *v = std::getenv("MSSAGA_DFTRACE");
        if (!v)
            return;
        g_left = std::atoi(v);
        if (const char *colon = std::strchr(v, ':'))
            g_start = std::atof(colon + 1);
        runtime.replaceFunction(0x001315A0u, &wrap_fptodp);
        runtime.replaceFunction(0x001301D8u, &wrap_dpmul);
        runtime.replaceFunction(0x001309A8u, &wrap_dptofp);
        runtime.replaceFunction(0x0011B3E0u, &wrap_lookat);
        runtime.replaceFunction(0x001B0E78u, &wrap_mmul);
        std::fprintf(stderr, "[df] soft-double trace on\n");
    }
}

PS2_REGISTER_GAME_OVERRIDE("MS Saga: soft-double trace", "SLUS_212.70", 0x00100008u, 0u, &applyDfTrace)

namespace
{
    bool degenerate(const float *m)
    {
        const bool rightZero = m[0] == 0.0f && m[1] == 0.0f && m[2] == 0.0f;
        const bool upNonZero = m[4] != 0.0f || m[5] != 0.0f || m[6] != 0.0f;
        return rightZero && upNonZero;
    }

    void wrap_quat2mat(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t dst = GPR_U32(ctx, 4), ra = GPR_U32(ctx, 31);
        const float q[4] = {ctx->f[12], ctx->f[13], ctx->f[14], ctx->f[15]};
        B3D_QuatConvertToMatrix_0x11b580(rdram, ctx, runtime);
        const float *m = guestF(runtime, rdram, dst);
        if (active() && g_left > 0 && (degenerate(m) || (q[0] == 0 && q[1] == 0 && q[2] == 0 && q[3] == 0)))
        {
            --g_left;
            std::fprintf(stderr, "[q2m] ra=%08x dst=%08x quat=(%g %g %g %g)\n", ra, dst, q[0], q[1], q[2], q[3]);
            printMatrix("out", m);
        }
    }

    void wrap_invert(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t dst = GPR_U32(ctx, 4), src = GPR_U32(ctx, 5), ra = GPR_U32(ctx, 31);
        float in[16];
        std::memcpy(in, guestF(runtime, rdram, src), sizeof(in));
        RwMatrixInvert_0x1b07c8(rdram, ctx, runtime);
        const float *m = guestF(runtime, rdram, dst);
        if (active() && g_left > 0 && (degenerate(m) || degenerate(in)))
        {
            --g_left;
            std::fprintf(stderr, "[inv] ra=%08x dst=%08x src=%08x\n", ra, dst, src);
            printMatrix("in", in);
            printMatrix("out", m);
        }
    }

    void applyDfTrace2(PS2Runtime &runtime)
    {
        if (!std::getenv("MSSAGA_DFTRACE"))
            return;
        runtime.replaceFunction(0x0011B580u, &wrap_quat2mat);
        runtime.replaceFunction(0x001B07C8u, &wrap_invert);
    }
}

PS2_REGISTER_GAME_OVERRIDE("MS Saga: matrix trace", "SLUS_212.70", 0x00100008u, 0u, &applyDfTrace2)
