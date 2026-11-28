// MS Saga: A New Dawn (SLUS-212.70): boot-diagnostics tracing (thread / interrupt / CRI server calls).
// Enabled when the environment variable MSSAGA_TRACE is set (any value). Each traced function is
// wrapped through the function table: the wrapper logs, then calls the original generated function.
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "game_overrides.h"
#include "runtime/ee_scheduler.h"
#include <ps2_recompiled_functions.h>
#include <ps2_recompiled_stubs.h>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>

namespace
{
    constexpr int kMaxLogsPerFunction = 24;

    struct Counter
    {
        int calls = 0;
    };

    bool shouldLog(Counter &c, int every = 0)
    {
        ++c.calls;
        return c.calls <= kMaxLogsPerFunction || (every > 0 && c.calls % every == 0);
    }

    uint32_t a(R5900Context *ctx, int i) { return getRegU32(ctx, 4 + i); }

    // Per-thread scheduler state (pc, priority, status, wait reason, interrupt/callback invocation depth).
    void dumpThreads(PS2Runtime *runtime, const char *why)
    {
        const auto snap = runtime->eeScheduler().snapshot();
        std::printf("[trace] threads (%s):", why);
        for (const auto &t : snap.threads)
            std::printf(" [id=%d pc=0x%x ra=0x%x prio=%d status=%d wait=%d/%d susp=%d inv=%u]", t.id, t.pc, t.ra,
                        t.currentPriority, static_cast<int>(t.status), static_cast<int>(t.waitReason), t.waitId,
                        t.suspendCount, t.invocationDepth);
        std::printf("\n");
        std::fflush(stdout);
    }

    // Log arguments before and v0 after a call that returns normally.
#define MSSAGA_TRACE_CALL(NAME, ADDR, FN, EVERY)                                                         \
    Counter g_cnt_##NAME;                                                                                \
    void trace_##NAME(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)                           \
    {                                                                                                    \
        const bool log = shouldLog(g_cnt_##NAME, EVERY);                                                 \
        const uint32_t ra = getRegU32(ctx, 31);                                                          \
        const uint32_t a0 = a(ctx, 0), a1 = a(ctx, 1), a2 = a(ctx, 2), a3 = a(ctx, 3);                    \
        FN(rdram, ctx, runtime);                                                                         \
        if (log)                                                                                         \
        {                                                                                                \
            if (ctx->pc == ra)                                                                           \
                std::printf("[trace] #%d " #NAME "(0x%x, 0x%x, 0x%x, 0x%x) ra=0x%x -> v0=0x%x\n",        \
                            g_cnt_##NAME.calls, a0, a1, a2, a3, ra, getRegU32(ctx, 2));                  \
            else                                                                                         \
                std::printf("[trace] #%d " #NAME "(0x%x, 0x%x, 0x%x, 0x%x) ra=0x%x -> yielded pc=0x%x\n", \
                            g_cnt_##NAME.calls, a0, a1, a2, a3, ra, ctx->pc);                            \
            std::fflush(stdout);                                                                         \
        }                                                                                                \
    }

    // Log only on entry (thread procs never return).
#define MSSAGA_TRACE_ENTRY(NAME, ADDR, FN)                                                               \
    Counter g_cnt_##NAME;                                                                                \
    void trace_##NAME(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)                           \
    {                                                                                                    \
        if (shouldLog(g_cnt_##NAME))                                                                     \
        {                                                                                                \
            std::printf("[trace] #%d enter " #NAME " pc=0x%x a0=0x%x\n", g_cnt_##NAME.calls, ctx->pc,    \
                        a(ctx, 0));                                                                      \
            std::fflush(stdout);                                                                         \
        }                                                                                                \
        FN(rdram, ctx, runtime);                                                                         \
    }

    // (i)ReferThreadStatus: also report the status word written to the output struct (a1).
#define MSSAGA_TRACE_REFER(NAME, FN)                                                                     \
    Counter g_cnt_##NAME;                                                                                \
    void trace_##NAME(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)                           \
    {                                                                                                    \
        const bool log = shouldLog(g_cnt_##NAME, 600);                                                   \
        const uint32_t id = a(ctx, 0), out = a(ctx, 1), ra = getRegU32(ctx, 31);                         \
        FN(rdram, ctx, runtime);                                                                         \
        if (g_cnt_##NAME.calls % 1200 == 0)                                                              \
            dumpThreads(runtime, #NAME);                                                                 \
        if (log)                                                                                         \
        {                                                                                                \
            std::printf("[trace] #%d " #NAME "(id=%d) ra=0x%x -> v0=0x%x status=0x%x\n", g_cnt_##NAME.calls, \
                        static_cast<int>(id), ra, getRegU32(ctx, 2), out ? READ32(out) : 0u);           \
            std::fflush(stdout);                                                                         \
        }                                                                                                \
    }

    MSSAGA_TRACE_REFER(iReferThreadStatus, iReferThreadStatus_0x279030)
    MSSAGA_TRACE_REFER(ReferThreadStatus, ReferThreadStatus_0x279020)
    MSSAGA_TRACE_CALL(iWakeupThread_a, 0x00279060u, _iWakeupThread_0x279060, 600)
    MSSAGA_TRACE_CALL(iWakeupThread_b, 0x00279FD0u, iWakeupThread_0x279fd0, 600)
    MSSAGA_TRACE_CALL(SleepThread, 0x00279040u, SleepThread_0x279040, 600)
    MSSAGA_TRACE_CALL(CreateThread, 0x00278F20u, CreateThread_0x278f20, 0)
    MSSAGA_TRACE_CALL(StartThread, 0x00278F40u, StartThread_0x278f40, 0)
    MSSAGA_TRACE_CALL(ChangeThreadPriority, 0x00278FB0u, ChangeThreadPriority_0x278fb0, 0)
    MSSAGA_TRACE_CALL(AddIntcHandler, 0x00278E00u, AddIntcHandler_0x278e00, 0)
    MSSAGA_TRACE_CALL(SuspendThread, 0x00279090u, SuspendThread_0x279090, 600)
    MSSAGA_TRACE_CALL(ResumeThread, 0x002790B0u, ResumeThread_0x2790b0, 600)
    MSSAGA_TRACE_CALL(WakeupThread, 0x00279050u, WakeupThread_0x279050, 600)

    // VBlank callback: every 60 calls, dump CRI's scheduling state.
    Counter g_cnt_DISC_VsyncCbFunc;
    void trace_DISC_VsyncCbFunc(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        ++g_cnt_DISC_VsyncCbFunc.calls;
        DISC_VsyncCbFunc_0x1090e8(rdram, ctx, runtime);
        if (g_cnt_DISC_VsyncCbFunc.calls % 60 == 1)
        {
            std::printf("[trace] vint #%d: exec_vint=%u vint_cnt=%u adxt_vsync_cnt=%u vsync_cnt=%u fs_cnt=%u "
                        "fsproc_exec=%u vsyncproc_exec=%u mwidle_cnt=%u lock_level=%d ldptnw_stat=%u ldptnw_hn=0x%x\n",
                        g_cnt_DISC_VsyncCbFunc.calls, READ32(0x003585ECu), READ32(0x00358560u), READ32(0x00357840u),
                        READ32(0x00358540u), READ32(0x00358548u), READ32(0x00358520u), READ32(0x00358518u),
                        READ32(0x00358550u), static_cast<int>(READ32(0x00358510u)), READ32(0x00374878u),
                        READ32(0x00374870u));
            std::fflush(stdout);
        }
    }
    MSSAGA_TRACE_CALL(SVM_ExecSvrFs, 0x0020AF58u, SVM_ExecSvrFs_0x20af58, 600)
    MSSAGA_TRACE_CALL(ADXM_SetupThrd, 0x001F3470u, ADXM_SetupThrd_0x1f3470, 0)
    MSSAGA_TRACE_CALL(SNDDRV_RegistSndData_SYS, 0x0010FFA0u, SNDDRV_RegistSndData_SYS_0x10ffa0, 120)
    MSSAGA_TRACE_CALL(SNDDRV_RegistEndChk, 0x001100E8u, SNDDRV_RegistEndChk_0x1100e8, 120)
    MSSAGA_TRACE_CALL(DISC_ReadEndChk, 0x001098F0u, DISC_ReadEndChk_0x1098f0, 120)
    MSSAGA_TRACE_CALL(LDBN_IsEnd, 0x001293D0u, LDBN_IsEnd_0x1293d0, 120)
    MSSAGA_TRACE_CALL(FONT_LoadStart, 0x00100280u, FONT_LoadStart_0x100280, 0)
    MSSAGA_TRACE_CALL(FONT_IsEndLoad, 0x001002B8u, FONT_IsEndLoad_0x1002b8, 120)
    MSSAGA_TRACE_CALL(SYS_RgstDLL, 0x00106110u, SYS_RgstDLL_0x106110, 0)
    MSSAGA_TRACE_CALL(B3D_Main, 0x00113A30u, B3D_Main_0x113a30, 600)
    MSSAGA_TRACE_CALL(MOVIE_InitSystem, 0x00128130u, MOVIE_InitSystem_0x128130, 0)
    MSSAGA_TRACE_CALL(MOVIE_Main, 0x001281C0u, MOVIE_Main_0x1281c0, 600)
    MSSAGA_TRACE_CALL(RwCameraBeginUpdate, 0x001B89F8u, RwCameraBeginUpdate_0x1b89f8, 600)
    MSSAGA_TRACE_CALL(RwCameraShowRaster, 0x001B8A70u, RwCameraShowRaster_0x1b8a70, 600)
    MSSAGA_TRACE_CALL(sceGsSyncV, 0x0025B948u, sceGsSyncV_0x25b948, 600)
    // sceGsPutDispEnv(sceGsDispEnv*): dump the 5 u64 fields (pmode, smode2, dispfb, display, bgcolor).
    Counter g_cnt_sceGsPutDispEnv;
    void trace_sceGsPutDispEnv(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        ++g_cnt_sceGsPutDispEnv.calls;
        const uint32_t env = a(ctx, 0), ra = getRegU32(ctx, 31);
        if (g_cnt_sceGsPutDispEnv.calls <= 6 || g_cnt_sceGsPutDispEnv.calls % 600 == 0)
        {
            auto q = [&](int i) { return (static_cast<uint64_t>(READ32(env + 8u * i + 4u)) << 32) | READ32(env + 8u * i); };
            std::printf("[trace] #%d sceGsPutDispEnv(env=0x%x) ra=0x%x pmode=0x%llx smode2=0x%llx dispfb=0x%llx display=0x%llx bgcolor=0x%llx\n",
                        g_cnt_sceGsPutDispEnv.calls, env, ra, (unsigned long long)q(0), (unsigned long long)q(1),
                        (unsigned long long)q(2), (unsigned long long)q(3), (unsigned long long)q(4));
            std::fflush(stdout);
        }
        sceGsPutDispEnv_0x25b6a0(rdram, ctx, runtime);
    }
    MSSAGA_TRACE_CALL(sceGsResetGraph, 0x0025B0D8u, sceGsResetGraph_0x25b0d8, 0)
    MSSAGA_TRACE_CALL(sceGsSwapDBuffDc, 0x0025C390u, sceGsSwapDBuffDc_0x25c390, 600)

    // GAME_Main(task): log every change of its state byte (*(*(task+4))).
    int g_lastGameState = -1;
    void trace_GAME_Main(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t task = a(ctx, 0);
        const uint32_t stateAddr = READ32(task + 4u);
        GAME_Main_0x1003f0(rdram, ctx, runtime);
        const int state = static_cast<int>(READ8(stateAddr));
        if (state != g_lastGameState)
        {
            std::printf("[trace] GAME_Main state %d -> %d\n", g_lastGameState, state);
            std::fflush(stdout);
            g_lastGameState = state;
        }
    }

    MSSAGA_TRACE_CALL(adxf_LoadPtBothNw, 0x001EFB60u, adxf_LoadPtBothNw_0x1efb60, 0)
    MSSAGA_TRACE_CALL(cvFsReqRd, 0x001FDE10u, cvFsReqRd_0x1fde10, 0)
    MSSAGA_TRACE_CALL(dvCiOpen, 0x00201498u, dvCiOpen_0x201498, 0)
    MSSAGA_TRACE_CALL(dvCiReqRd, 0x00201738u, dvCiReqRd_0x201738, 0)
    MSSAGA_TRACE_CALL(SRD_Create, 0x001FF388u, SRD_Create_0x1ff388, 0)
    MSSAGA_TRACE_CALL(SRD_ReqRdDvd, 0x001FF4B0u, SRD_ReqRdDvd_0x1ff4b0, 0)
    MSSAGA_TRACE_CALL(SRD_GetStat, 0x001FF650u, SRD_GetStat_0x1ff650, 600)
    MSSAGA_TRACE_CALL(SRD_ExecServer, 0x001FFE30u, SRD_ExecServer_0x1ffe30, 600)
    MSSAGA_TRACE_ENTRY(adxm_safe_proc, 0x001F29E8u, adxm_safe_proc_0x1f29e8)
    MSSAGA_TRACE_ENTRY(adxm_vsync_proc, 0x001F2AD8u, adxm_vsync_proc_0x1f2ad8)
    MSSAGA_TRACE_ENTRY(adxm_fs_proc, 0x001F2BE0u, adxm_fs_proc_0x1f2be0)
    MSSAGA_TRACE_ENTRY(adxm_mwidle_proc, 0x001F2CD0u, adxm_mwidle_proc_0x1f2cd0)

    // RenderWare's VBlank/flip interrupt handler (FUN_001c5088): count calls per cause (a0).
    std::atomic<int> g_rwVsyncCalls[4];
    std::atomic<uint32_t> g_rwVsyncLast[6]; // handler gp, loaded gp, before/after (pause<<16|count<<8|target), flips, gif-kick flips
    void trace_rwVsyncHandler(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t cause = a(ctx, 0);
        g_rwVsyncCalls[cause < 3u ? cause : 3u].fetch_add(1);
        const uint32_t hgp = getRegU32(ctx, 28);
        uint32_t lgp = 0;
        std::memcpy(&lgp, rdram + ((hgp - 0x706Cu) & 0x01FFFFFFu), 4);
        auto b = [rdram, lgp](uint32_t off) { return rdram[(lgp - off) & 0x01FFFFFFu]; };
        const uint32_t before = (b(0x70E9u) << 16) | (b(0x7077u) << 8) | b(0x7454u);
        const uint32_t gifKicks = b(0x7088u);
        FUN_001c5088_0x1c5088(rdram, ctx, runtime);
        const uint32_t after = (b(0x70E9u) << 16) | (b(0x7077u) << 8) | b(0x7454u);
        if (cause == 2u)
        {
            g_rwVsyncLast[0].store(hgp);
            g_rwVsyncLast[1].store(lgp);
            g_rwVsyncLast[2].store(before);
            g_rwVsyncLast[3].store(after);
            if ((before >> 16) != 0u && (after >> 16) == 0u)
                g_rwVsyncLast[4].fetch_add(1); // flips (pause cleared)
            if (b(0x7088u) != gifKicks)
                g_rwVsyncLast[5].fetch_add(1); // flips that kicked the GIF directly
        }
    }

    // RenderWare DMA command dispatcher (FUN_001c4b18): count calls per a0 (-1 = VBlank resume,
    // 1/2 = DMA channel completion, other) and calls that leave the dispatcher paused without advancing.
    std::atomic<int> g_rwDispCalls[4];
    std::atomic<uint32_t> g_rwDispRepause[7]; // pause 0->1 count, last a0, last ra, next after, next before, calls while paused, advancing calls
    void trace_rwDispatcher(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const int32_t cause = static_cast<int32_t>(a(ctx, 0));
        g_rwDispCalls[cause == -1 ? 0 : (cause == 1 ? 1 : (cause == 2 ? 2 : 3))].fetch_add(1);
        const uint32_t ra = getRegU32(ctx, 31);
        auto u8 = [rdram](uint32_t addr) { return static_cast<uint32_t>(rdram[addr & 0x01FFFFFFu]); };
        auto u32 = [rdram](uint32_t addr) { uint32_t v; std::memcpy(&v, rdram + (addr & 0x01FFFFFFu), 4); return v; };
        const uint32_t pauseBefore = u8(0x003D0870u - 0x70E9u);
        const uint32_t nextBefore = u32(0x003D0870u - 0x7080u);
        FUN_001c4b18_0x1c4b18(rdram, ctx, runtime);
        const uint32_t pauseAfter = u8(0x003D0870u - 0x70E9u);
        const uint32_t nextAfter = u32(0x003D0870u - 0x7080u);
        if (pauseBefore == 0u && pauseAfter != 0u)
        {
            g_rwDispRepause[0].fetch_add(1);
            g_rwDispRepause[1].store(static_cast<uint32_t>(cause));
            g_rwDispRepause[2].store(ra);
            g_rwDispRepause[3].store(nextAfter);
            g_rwDispRepause[4].store(nextBefore);
        }
        if (pauseBefore != 0u)
            g_rwDispRepause[5].fetch_add(1); // called while paused
        if (nextBefore != nextAfter)
            g_rwDispRepause[6].fetch_add(1); // calls that advanced
    }

    // Return-address histograms (8 slots each) for _rwDMAForceBufferSwap and _rwDMAReqFlip.
    struct RaHist
    {
        std::atomic<uint32_t> ra[8];
        std::atomic<uint32_t> count[8];
        void add(uint32_t value)
        {
            for (int i = 0; i < 8; ++i)
            {
                uint32_t cur = ra[i].load();
                if (cur == value)
                {
                    count[i].fetch_add(1);
                    return;
                }
                if (cur == 0u && ra[i].compare_exchange_strong(cur, value))
                {
                    count[i].fetch_add(1);
                    return;
                }
                if (cur == value)
                {
                    count[i].fetch_add(1);
                    return;
                }
            }
        }
        void print(const char *name)
        {
            std::printf("[watchdog] ra %s:", name);
            for (int i = 0; i < 8 && ra[i].load() != 0u; ++i)
                std::printf(" %08x=%u", ra[i].load(), count[i].load());
            std::printf("\n");
        }
    };
    RaHist g_raForceSwap, g_raReqFlip, g_raB3DShow, g_raRwShow, g_bpcShowRaster, g_raShowRasterDev;
    void trace_B3DShowRaster(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        g_raB3DShow.add(getRegU32(ctx, 31));
        B3D_ShowRaster_0x1159b0(rdram, ctx, runtime);
    }
    void trace_RwRasterShowRaster(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        g_raRwShow.add(getRegU32(ctx, 31));
        RwRasterShowRaster_0x1be420(rdram, ctx, runtime);
    }
    // _rwDMAAddPkt: detect the return that lands on 0x1d2d28 (stall livelock) and dump the frame.
    std::atomic<uint32_t> g_addPktCalls{0}, g_addPktYields{0}, g_addPktBad{0}, g_addPktYieldFrame{0};
    void trace_rwAddPkt(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        g_addPktCalls.fetch_add(1);
        const uint32_t ra = getRegU32(ctx, 31);
        const uint32_t sp = getRegU32(ctx, 29);
        _rwDMAAddPkt_0x1c5988(rdram, ctx, runtime);
        const uint32_t pc = ctx->pc;
        if (pc == ra)
            return;
        if (pc == 0x001D2D28u && g_addPktBad.fetch_add(1) < 4u)
        {
            auto u32 = [rdram](uint32_t addr) { uint32_t v; std::memcpy(&v, rdram + (addr & 0x01FFFFFCu), 4); return v; };
            const uint32_t frame = sp - 0x30u;
            std::fprintf(stderr, "[addpkt-bad] entry ra=%08x sp=%08x | now pc=%08x sp=%08x ra=%08x | slot[%08x]=%08x s0slot=%08x s1slot=%08x a0=%08x\n",
                         ra, sp, pc, getRegU32(ctx, 29), getRegU32(ctx, 31), frame, u32(frame), u32(frame + 0x20u),
                         u32(frame + 0x10u), getRegU32(ctx, 4));
            std::fflush(stderr);
        }
        else
        {
            const uint32_t y = g_addPktYields.fetch_add(1);
            auto u32 = [rdram](uint32_t addr) { uint32_t v; std::memcpy(&v, rdram + (addr & 0x01FFFFFCu), 4); return v; };
            const uint32_t frame = sp - 0x30u;
            g_addPktYieldFrame.store(frame);
            if (y < 8u)
            {
                std::fprintf(stderr, "[addpkt-yield] #%u entry ra=%08x sp=%08x | left pc=%08x sp=%08x ra=%08x s2=%08x | slot[%08x]=%08x\n",
                             y, ra, sp, pc, getRegU32(ctx, 29), getRegU32(ctx, 31), getRegU32(ctx, 18), frame, u32(frame));
                std::fflush(stderr);
            }
        }
    }

    void trace_rwForceSwap(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        g_raForceSwap.add(getRegU32(ctx, 31));
        _rwDMAForceBufferSwap_0x1c5770(rdram, ctx, runtime);
    }
    void trace_rwReqFlip(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        g_raReqFlip.add(getRegU32(ctx, 31));
        _rwDMAReqFlip_0x1c5cd0(rdram, ctx, runtime);
    }

    // FUN_001d2d28 = RenderWare's sky "show raster" device function (requests the flip). On each call,
    // scan the guest stack for saved return addresses (a word in main-ELF code whose preceding-but-one
    // instruction is jal/jalr) to get the guest call chain; kept for the watchdog.
    std::mutex g_showRasterChainMutex;
    std::string g_showRasterChain;
    std::atomic<uint32_t> g_showRasterCalls{0};
    void trace_rwShowRaster(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t n = g_showRasterCalls.fetch_add(1);
        g_bpcShowRaster.add(ctx->branch_pc);
        g_raShowRasterDev.add(getRegU32(ctx, 31));
        if ((n & 15u) == 0u)
        {
            auto u32 = [rdram](uint32_t addr) { uint32_t v; std::memcpy(&v, rdram + (addr & 0x01FFFFFCu), 4); return v; };
            char buf[512];
            int len = std::snprintf(buf, sizeof(buf), "ra=%08x stack:", getRegU32(ctx, 31));
            const uint32_t sp = getRegU32(ctx, 29);
            int found = 0;
            for (uint32_t off = 0; off < 0x800u && found < 16 && len < 480; off += 4u)
            {
                const uint32_t w = u32(sp + off);
                if (w < 0x00100008u || w >= 0x00381000u || (w & 3u) != 0u)
                    continue;
                const uint32_t insn = u32(w - 8u);
                const bool isJal = (insn >> 26) == 3u;
                const bool isJalr = (insn >> 26) == 0u && (insn & 0x3Fu) == 9u;
                if (!isJal && !isJalr)
                    continue;
                len += std::snprintf(buf + len, sizeof(buf) - len, " %08x", w);
                ++found;
            }
            std::lock_guard<std::mutex> lock(g_showRasterChainMutex);
            g_showRasterChain = buf;
        }
        FUN_001d2d28_0x1d2d28(rdram, ctx, runtime);
    }

    // Main-loop transition waits (FUN_0010e618 state byte 0x442CD4: 3 -> FUN_00110ec8 until 1, 4 -> FUN_0010ae98 until 1).
    std::atomic<uint32_t> g_wait110ec8[2], g_wait10ae98[2]; // calls, last v0
    void trace_wait110ec8(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        g_wait110ec8[0].fetch_add(1);
        SNDDRVN_Reset_0x110ec8(rdram, ctx, runtime);
        g_wait110ec8[1].store(getRegU32(ctx, 2));
    }
    void trace_wait10ae98(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        g_wait10ae98[0].fetch_add(1);
        DISC_Reset_0x10ae98(rdram, ctx, runtime);
        g_wait10ae98[1].store(getRegU32(ctx, 2));
    }

    // Host-side watchdog: every 2 s print call counters and CRI counters read straight from guest RAM,
    // independent of whether the guest scheduler is making progress.
    void startWatchdog(PS2Runtime &runtime)
    {
        uint8_t *ram = runtime.memory().getRDRAM();
        PS2Runtime *rt = &runtime;
        std::thread([ram, rt]()
                    {
                        auto rd = [ram](uint32_t addr) -> uint32_t
                        {
                            uint32_t v;
                            std::memcpy(&v, ram + (addr & 0x01FFFFFFu), 4);
                            return v;
                        };
                        for (int t = 2;; t += 2)
                        {
                            std::this_thread::sleep_for(std::chrono::seconds(2));
                            std::printf("[watchdog] t=%ds vint=%d ReferTS=%d iReferTS=%d SleepThread=%d svrFs=%d "
                                        "srdExec=%d srdStat=%d | guest: vint_cnt=%u fs_cnt=%u exec_vint=%u lock_level=%d "
                                        "ldptnw_stat=%u srd: create=%u rd_begin=%u rd_end=%u history=0x%x enter=%u\n",
                                        t, g_cnt_DISC_VsyncCbFunc.calls, g_cnt_ReferThreadStatus.calls,
                                        g_cnt_iReferThreadStatus.calls, g_cnt_SleepThread.calls, g_cnt_SVM_ExecSvrFs.calls,
                                        g_cnt_SRD_ExecServer.calls, g_cnt_SRD_GetStat.calls,
                                        rd(0x00358560u), rd(0x00358548u), rd(0x003585ECu),
                                        static_cast<int>(rd(0x00358510u)), rd(0x00374878u), rd(0x003618D0u),
                                        rd(0x003618C8u), rd(0x003618CCu), rd(0x003618DCu), rd(0x003618ACu));
                            std::printf("[watchdog] frame: B3D_Main=%d CamBegin=%d CamShow=%d SyncV=%d PutDispEnv=%d "
                                        "ResetGraph=%d SwapDBuffDc=%d GAME_Main_state=%d\n",
                                        g_cnt_B3D_Main.calls, g_cnt_RwCameraBeginUpdate.calls,
                                        g_cnt_RwCameraShowRaster.calls, g_cnt_sceGsSyncV.calls,
                                        g_cnt_sceGsPutDispEnv.calls, g_cnt_sceGsResetGraph.calls,
                                        g_cnt_sceGsSwapDBuffDc.calls, g_lastGameState);
                            dumpThreads(rt, "watchdog");
                            // RenderWare DMA double-buffer state (_rwDMAForceBufferSwap waits while
                            // submitted != completed or busy) and the DMAC registers it depends on.
                            {
                                // RenderWare DMA command list: *(gp-0x7080) = next 8-byte command,
                                // *(gp-0x707C) = end; *(gp-0x70E9) byte = dispatcher paused flag.
                                std::printf("[watchdog] rwvsync: calls cause0=%d cause1=%d cause2=%d other=%d "
                                            "vblanks=%u target=%u pending=%u field_sel=%u\n",
                                            g_rwVsyncCalls[0].load(), g_rwVsyncCalls[1].load(), g_rwVsyncCalls[2].load(),
                                            g_rwVsyncCalls[3].load(), (rd(0x003C97F8u) >> 8) & 0xFFu,
                                            (rd(0x003C941Cu)) & 0xFFu, (rd(0x003C9784u) >> 16) & 0xFFu,
                                            (rd(0x003C9788u)) & 0xFFu);
                                std::printf("[watchdog] rwvsync-last: hgp=%08x lgp=%08x before=%06x after=%06x flips=%u gifkick=%u\n",
                                            g_rwVsyncLast[0].load(), g_rwVsyncLast[1].load(), g_rwVsyncLast[2].load(),
                                            g_rwVsyncLast[3].load(), g_rwVsyncLast[4].load(), g_rwVsyncLast[5].load());
                                std::printf("[watchdog] rwdisp: calls vbl=%d ch1=%d ch2=%d other=%d pause_set=%u last_a0=%d last_ra=%08x next %08x->%08x while_paused=%u advanced=%u\n",
                                            g_rwDispCalls[0].load(), g_rwDispCalls[1].load(), g_rwDispCalls[2].load(),
                                            g_rwDispCalls[3].load(), g_rwDispRepause[0].load(),
                                            static_cast<int>(g_rwDispRepause[1].load()), g_rwDispRepause[2].load(),
                                            g_rwDispRepause[4].load(), g_rwDispRepause[3].load(),
                                            g_rwDispRepause[5].load(), g_rwDispRepause[6].load());
                                g_raForceSwap.print("ForceBufferSwap");
                                g_raReqFlip.print("ReqFlip");
                                g_raB3DShow.print("B3D_ShowRaster");
                                g_raRwShow.print("RwRasterShowRaster");
                                g_bpcShowRaster.print("FUN_001d2d28 branch_pc");
                                g_raShowRasterDev.print("FUN_001d2d28");
                                std::printf("[watchdog] addpkt: calls=%u yields=%u bad=%u last_yield_frame=%08x slot=%08x\n",
                                            g_addPktCalls.load(), g_addPktYields.load(), g_addPktBad.load(),
                                            g_addPktYieldFrame.load(), rd(g_addPktYieldFrame.load()));
                                std::printf("[watchdog] movie: MOVIE_Main=%d B3D_Main=%d\n", g_cnt_MOVIE_Main.calls, g_cnt_B3D_Main.calls);
                                std::printf("[watchdog] mainloop: state=%u cd7=%u cd8=%u cd9=%u wait110ec8=%u(v0=%u) wait10ae98=%u(v0=%u) pad=%04x\n",
                                            rd(0x00442CD4u) & 0xFFu, (rd(0x00442CD4u) >> 24) & 0xFFu,
                                            rd(0x00442CD8u) & 0xFFu, (rd(0x00442CD8u) >> 8) & 0xFFu,
                                            g_wait110ec8[0].load(), g_wait110ec8[1].load(),
                                            g_wait10ae98[0].load(), g_wait10ae98[1].load(),
                                            rd(0x003C98A8u) & 0xFFFFu);
                                {
                                    std::lock_guard<std::mutex> lock(g_showRasterChainMutex);
                                    std::printf("[watchdog] showraster: calls=%u %s\n", g_showRasterCalls.load(),
                                                g_showRasterChain.c_str());
                                }
                                const uint32_t next = rd(0x003C97F0u);
                                std::printf("[watchdog] rwdma-cmd: next=%08x end=%08x cmd=%08x %08x prev=%08x %08x paused=%u "
                                            "VIF1_STAT=%08x GIF_STAT=%08x VIF1_TADR=%08x VIF1_MADR=%08x\n",
                                            next, rd(0x003C97F4u), rd(next), rd(next + 4u), rd(next - 8u), rd(next - 4u),
                                            rd(0x003C9784u) >> 24,
                                            rt->memory().readIORegister(0x10003C00u), rt->memory().readIORegister(0x10003020u),
                                            rt->memory().readIORegister(0x10009030u), rt->memory().readIORegister(0x10009010u));
                            }
                            std::printf("[watchdog] rwdma: submitted=%u completed=%u busy=%u | D_STAT=%08x D_CTRL=%08x "
                                        "VIF1_CHCR=%08x VIF1_QWC=%08x GIF_CHCR=%08x GIF_QWC=%08x\n",
                                        rd(0x003C97F0u), rd(0x003C97F4u), rd(0x003C97E8u) & 0xFFu,
                                        rt->memory().readIORegister(0x1000E010u), rt->memory().readIORegister(0x1000E000u),
                                        rt->memory().readIORegister(0x10009000u), rt->memory().readIORegister(0x10009020u),
                                        rt->memory().readIORegister(0x1000A000u), rt->memory().readIORegister(0x1000A020u));
                            std::fflush(stdout);
                        }
                    })
            .detach();
    }

    void applyMsSagaTrace(PS2Runtime &runtime)
    {
        if (!std::getenv("MSSAGA_TRACE"))
            return;
        startWatchdog(runtime);
        struct { uint32_t addr; PS2Runtime::RecompiledFunction fn; } hooks[] = {
            {0x00278F20u, &trace_CreateThread},       {0x00278F40u, &trace_StartThread},
            {0x00278FB0u, &trace_ChangeThreadPriority}, {0x00278E00u, &trace_AddIntcHandler},
            {0x00279090u, &trace_SuspendThread},      {0x002790B0u, &trace_ResumeThread},
            {0x00279050u, &trace_WakeupThread},       {0x001090E8u, &trace_DISC_VsyncCbFunc},
            {0x0020AF58u, &trace_SVM_ExecSvrFs},      {0x001F3470u, &trace_ADXM_SetupThrd},
            {0x001F29E8u, &trace_adxm_safe_proc},     {0x001F2AD8u, &trace_adxm_vsync_proc},
            {0x001F2BE0u, &trace_adxm_fs_proc},       {0x001F2CD0u, &trace_adxm_mwidle_proc},
            {0x00279030u, &trace_iReferThreadStatus}, {0x00279020u, &trace_ReferThreadStatus},
            {0x00279060u, &trace_iWakeupThread_a},    {0x00279FD0u, &trace_iWakeupThread_b},
            {0x00279040u, &trace_SleepThread},
            {0x001C5088u, &trace_rwVsyncHandler},     {0x001C4B18u, &trace_rwDispatcher},
            {0x001C5770u, &trace_rwForceSwap},        {0x001C5CD0u, &trace_rwReqFlip},
            {0x001D2D28u, &trace_rwShowRaster},
            {0x001C5988u, &trace_rwAddPkt},
            {0x001159B0u, &trace_B3DShowRaster},      {0x001BE420u, &trace_RwRasterShowRaster},
            {0x00110EC8u, &trace_wait110ec8},         {0x0010AE98u, &trace_wait10ae98},
            {0x001EFB60u, &trace_adxf_LoadPtBothNw},  {0x001FDE10u, &trace_cvFsReqRd},
            {0x00201498u, &trace_dvCiOpen},           {0x00201738u, &trace_dvCiReqRd},
            {0x001FF388u, &trace_SRD_Create},         {0x001FF4B0u, &trace_SRD_ReqRdDvd},
            {0x001FF650u, &trace_SRD_GetStat},        {0x001FFE30u, &trace_SRD_ExecServer},
            {0x0010FFA0u, &trace_SNDDRV_RegistSndData_SYS}, {0x001100E8u, &trace_SNDDRV_RegistEndChk},
            {0x001098F0u, &trace_DISC_ReadEndChk},    {0x001293D0u, &trace_LDBN_IsEnd},
            {0x00100280u, &trace_FONT_LoadStart},     {0x001002B8u, &trace_FONT_IsEndLoad},
            {0x00106110u, &trace_SYS_RgstDLL},        {0x001003F0u, &trace_GAME_Main},
            {0x00113A30u, &trace_B3D_Main},           {0x001B89F8u, &trace_RwCameraBeginUpdate},
            {0x001B8A70u, &trace_RwCameraShowRaster}, {0x0025B948u, &trace_sceGsSyncV},
            {0x0025B0D8u, &trace_sceGsResetGraph}, // sceGsPutDispEnv: hooked by mssaga_present.cpp
            {0x0025C390u, &trace_sceGsSwapDBuffDc},
            {0x00128130u, &trace_MOVIE_InitSystem},   {0x001281C0u, &trace_MOVIE_Main},
            // MOVIE_PlayStart/GetStat/Stop are not traced: mssaga_hle.cpp replaces them (movie skip).
        };
        int ok = 0;
        for (const auto &h : hooks)
            ok += runtime.replaceFunction(h.addr, h.fn) ? 1 : 0;
        std::printf("[trace] MSSAGA_TRACE: %d/%zu trace hooks installed\n", ok, std::size(hooks));
    }
}

PS2_REGISTER_GAME_OVERRIDE("MS Saga: A New Dawn trace", "SLUS_212.70", 0x00100008u, 0u, &applyMsSagaTrace)
