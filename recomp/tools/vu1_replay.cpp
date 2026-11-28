// VU1 replay harness (NOTES.md items 27 and 37).
//
// Loads PS2X_VU1_DUMP snapshots (vu1_NNN_before.bin / vu1_NNN_after.bin: 8-byte header {startPC, 'VU1D'},
// VU1State, 16 KB code, 16 KB data), re-runs the VU1 interpreter from the recorded MSCAL entry and
// compares VU data memory and registers against the recorded "after" snapshot.
//
// Every program is also run on both VU1 cores - the reference pipeline model (run) and the fast core
// (runFast, PS2X_VU1_FAST) - and the two must agree on everything: the whole VU1State (VF/VI/ACC,
// Q/P/I/R, MAC/status/clip, pc, cycle count), VU data memory and the PATH1 (XGKICK) packet bytes.
//
//   vu1_replay <dir>                       replay every before/after pair in <dir>
//   vu1_replay <dir> --fuzz <n>            differential test of the two cores on <n> random microprograms
//                                          (adversarial operands, flag reads, FDIV/EFU, XGKICK, loops
//                                          that run into the cycle budget); <dir> is ignored
//   vu1_replay <dir> --bench <n> [--fast]  also time <n> repetitions of each program (VU cycles/s) on
//                                          the reference core, or the fast core with --fast
//   --nostatus                             fuzz: STATUS-free programs (the ones --aot-gen-fuzz compiles)
//
// With compiled microcode linked and PS2X_VU1_AOT=1, every program also runs on the fast core with the
// compiled blocks (NOTES item 44) and must match the reference in everything but STATUS, which compiled
// code does not maintain (no STATUS reader may run on it: the runtime disables compiled code for such
// code images).
//   vu1_replay --aot-gen <outDir> <dir>...  generate the compiled blocks (see aotGenerate)
#include "runtime/ps2_memory.h"
#include "runtime/gs/gs_frontend.h"
#include "runtime/ps2_vu1.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <map>
#include <set>
#include <fstream>
#include <random>
#include <string>
#include <vector>
#include <bit>
#include <stdexcept>
#include <tuple>
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

namespace
{
    constexpr uint32_t kCodeSize = 16384u;
    constexpr uint32_t kDataSize = 16384u;

    struct Snapshot
    {
        uint32_t startPC = 0;
        VU1State state{};
        std::vector<uint8_t> code;
        std::vector<uint8_t> data;
    };

    bool loadSnapshot(const std::filesystem::path &path, Snapshot &out)
    {
        std::ifstream f(path, std::ios::binary);
        if (!f)
            return false;
        uint32_t header[2]{};
        f.read(reinterpret_cast<char *>(header), sizeof(header));
        if (header[1] != 0x56553144u)
            return false;
        out.startPC = header[0];
        f.read(reinterpret_cast<char *>(&out.state), sizeof(VU1State));
        out.code.resize(kCodeSize);
        out.data.resize(kDataSize);
        f.read(reinterpret_cast<char *>(out.code.data()), kCodeSize);
        f.read(reinterpret_cast<char *>(out.data.data()), kDataSize);
        return static_cast<bool>(f);
    }

    int compare(const Snapshot &expected, const VU1State &state, const std::vector<uint8_t> &data, std::string &report)
    {
        int diffs = 0;
        for (uint32_t q = 0; q < kDataSize / 16u; ++q)
        {
            if (std::memcmp(expected.data.data() + q * 16u, data.data() + q * 16u, 16u) != 0)
            {
                if (diffs < 4)
                {
                    uint32_t a[4], b[4];
                    std::memcpy(a, expected.data.data() + q * 16u, 16u);
                    std::memcpy(b, data.data() + q * 16u, 16u);
                    char line[200];
                    std::snprintf(line, sizeof(line), "  data[%u] expected %08x %08x %08x %08x got %08x %08x %08x %08x\n",
                                  q, a[0], a[1], a[2], a[3], b[0], b[1], b[2], b[3]);
                    report += line;
                }
                ++diffs;
            }
        }
        for (int r = 1; r < 32; ++r)
            if (std::memcmp(expected.state.vf[r], state.vf[r], sizeof(state.vf[r])) != 0)
            {
                ++diffs;
                if (diffs < 8)
                    report += "  vf" + std::to_string(r) + " differs\n";
            }
        for (int r = 1; r < 16; ++r)
            if (static_cast<int16_t>(expected.state.vi[r]) != static_cast<int16_t>(state.vi[r]))
            {
                ++diffs;
                if (diffs < 8)
                    report += "  vi" + std::to_string(r) + " expected " + std::to_string(expected.state.vi[r]) +
                              " got " + std::to_string(state.vi[r]) + "\n";
            }
        return diffs;
    }

    struct RunResult
    {
        VU1State state{};
        std::vector<uint8_t> data;
        std::vector<uint8_t> packets; // PATH1 packets, concatenated
        uint32_t packetCount = 0;
        bool stopped = false; // runtime error stop (reserved instruction, malformed PATH1 packet)
    };

    std::vector<uint8_t> *g_capture = nullptr;
    uint32_t *g_captureCount = nullptr;

    bool g_aotCompare = false; // PS2X_VU1_AOT=1 and compiled chunks linked: also run the compiled blocks

    RunResult runOnce(bool fast, const Snapshot &before, const Snapshot &after, uint8_t *vuCode,
                      GS &gs, PS2Memory &memory, bool aot = false)
    {
        RunResult result;
        g_capture = &result.packets;
        g_captureCount = &result.packetCount;
        VU1Interpreter vu(VU1Interpreter::Unit::VU1);
        vu.setFastCore(fast);
        vu.setAotEnabled(aot);
        vu.state() = before.state;
        result.data = before.data;
        vu.execute(vuCode, kCodeSize, result.data.data(), kDataSize, gs, &memory,
                   before.startPC, after.state.top, after.state.itop, 65536);
        result.state = vu.state();
        result.stopped = vu.stopRequested();
        g_capture = nullptr;
        g_captureCount = nullptr;
        return result;
    }

    // Field-by-field so struct padding cannot cause false mismatches.
    int compareCores(const RunResult &ref, const RunResult &fast, std::string &report, bool withStatus = true,
                     const char *label = "fast core")
    {
        int diffs = 0;
        const auto note = [&](const std::string &what)
        {
            if (++diffs <= 8)
                report += std::string("  ") + label + ": " + what + "\n";
        };
        const VU1State &a = ref.state, &b = fast.state;
        for (int r = 0; r < 32; ++r)
            if (std::memcmp(a.vf[r], b.vf[r], sizeof(a.vf[r])) != 0)
            {
                char v[160];
                uint32_t x[4], y[4];
                std::memcpy(x, a.vf[r], 16);
                std::memcpy(y, b.vf[r], 16);
                std::snprintf(v, sizeof(v), "vf%d %08x %08x %08x %08x vs %08x %08x %08x %08x", r, x[0], x[1], x[2], x[3], y[0], y[1], y[2], y[3]);
                note(v);
            }
        for (int r = 0; r < 16; ++r)
            if (a.vi[r] != b.vi[r])
                note("vi" + std::to_string(r) + " " + std::to_string(a.vi[r]) + " vs " + std::to_string(b.vi[r]));
        if (std::memcmp(a.acc, b.acc, sizeof(a.acc)) != 0)
            note("acc differs");
        const auto bits = [](float f)
        {
            uint32_t u;
            std::memcpy(&u, &f, 4);
            return u;
        };
        char line[160];
        const auto field = [&](const char *name, uint64_t x, uint64_t y)
        {
            if (x != y)
            {
                std::snprintf(line, sizeof(line), "%s %llx vs %llx", name, static_cast<unsigned long long>(x),
                              static_cast<unsigned long long>(y));
                note(line);
            }
        };
        field("q", bits(a.q), bits(b.q));
        field("p", bits(a.p), bits(b.p));
        field("i", bits(a.i), bits(b.i));
        field("r", a.r, b.r);
        field("pc", a.pc, b.pc);
        field("mac", a.mac, b.mac);
        field("clip", a.clip, b.clip);
        if (withStatus)
            field("status", a.status, b.status);
        field("cycles", a.cycles, b.cycles);
        field("ebit", a.ebit, b.ebit);
        field("stoppedByD", a.stoppedByD, b.stoppedByD);
        field("stoppedByT", a.stoppedByT, b.stoppedByT);
        field("branchPending", a.branchPending, b.branchPending);
        if (ref.data != fast.data)
            note("VU data memory differs");
        field("packet count", ref.packetCount, fast.packetCount);
        if (ref.packets != fast.packets)
            note("PATH1 packet bytes differ (" + std::to_string(ref.packets.size()) + " vs " +
                 std::to_string(fast.packets.size()) + " bytes)");
        return diffs;
    }

    // ---- Differential fuzzing (--fuzz N): random microprograms, both cores, compare everything. ----
    struct Fuzzer
    {
        std::mt19937 rng;
        bool statusFree = false; // no FSAND/FSEQ/FSSET (compiled code does not maintain STATUS)
        explicit Fuzzer(uint32_t seed) : rng(seed) {}
        uint32_t u(uint32_t n) { return static_cast<uint32_t>(rng() % n); }

        uint32_t specialFloat()
        {
            static constexpr uint32_t specials[] = {
                0x00000000u, 0x80000000u, 0x3F800000u, 0xBF800000u, 0x7F7FFFFFu, 0xFF7FFFFFu,
                0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x00000001u, 0x80400000u, 0x00800000u,
                0x80800000u, 0x00FFFFFFu, 0x01000000u, 0x7F000000u, 0x7EFFFFFFu, 0x40000000u,
                0x3F000000u, 0xC0400000u, 0x1F800000u, 0x5F800000u, 0x20000000u, 0x60000000u};
            return specials[u(sizeof(specials) / sizeof(specials[0]))];
        }
        uint32_t randomFloat()
        {
            switch (u(8))
            {
            case 0:
            case 1:
                return specialFloat();
            case 2: // tiny / huge exponents, to hit the underflow/overflow boundaries
                return (rng() & 0x807FFFFFu) | ((u(2) ? u(4) : 251u + u(5)) << 23);
            case 3: // small integers (ITOF/FTOI, exact zeros from subtraction)
            {
                const float f = static_cast<float>(static_cast<int>(u(9)) - 4);
                uint32_t b;
                std::memcpy(&b, &f, 4);
                return b;
            }
            default: // normal values around 1
                return (rng() & 0x807FFFFFu) | ((110u + u(36)) << 23);
            }
        }

        uint32_t upper()
        {
            const uint32_t dest = u(3) == 0 ? 0xFu : u(16);
            const uint32_t ft = u(32), fs = u(32), fd = u(32);
            uint32_t word;
            if (u(3) != 0)
            {
                static constexpr uint8_t ops[] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B,
                                                  0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
                                                  0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23,
                                                  0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F};
                word = (dest << 21) | (ft << 16) | (fs << 11) | (fd << 6) | ops[u(sizeof(ops))];
            }
            else
            {
                static constexpr uint8_t specials[] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
                                                       0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15,
                                                       0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                                                       0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2C,
                                                       0x2D, 0x2E, 0x2F, 0x30};
                const uint32_t special = specials[u(sizeof(specials))];
                word = (dest << 21) | (ft << 16) | (fs << 11) | ((special >> 2) << 6) | 0x3Cu | (special & 3u);
            }
            return word;
        }

        uint32_t viDest() { return 1u + u(14); } // vi15 keeps the XGKICK pointer
        uint32_t lowerSpecial(uint32_t special, uint32_t dest, uint32_t ft, uint32_t fs)
        {
            return 0x80000000u | (dest << 21) | (ft << 16) | (fs << 11) | ((special >> 2) << 6) | 0x3Cu | (special & 3u);
        }
        uint32_t lower(int32_t pairIndex, int32_t pairCount)
        {
            const uint32_t dest = u(3) == 0 ? 0xFu : u(16);
            const uint32_t ft = u(32), fs = u(32);
            const uint32_t vit = viDest(), vis = u(16);
            const uint32_t imm11 = u(2048);
            uint32_t pick = u(30);
            if (statusFree && pick >= 4u && pick <= 6u)
                pick = pick == 4u ? 1u : pick == 5u ? 7u : 9u; // FMAND / FCAND / IADDIU instead
            switch (pick)
            {
            case 0: return 0x8000033Cu; // NOP
            case 1: return (0x1Au << 25) | (vit << 16) | (vis << 11); // FMAND
            case 2: return (0x1Bu << 25) | (vit << 16) | (vis << 11); // FMOR
            case 3: return (0x18u << 25) | (vit << 16) | (vis << 11); // FMEQ
            case 4: return (0x16u << 25) | (vit << 16) | (u(2) << 21) | u(2048); // FSAND
            case 5: return (0x14u << 25) | (vit << 16) | (u(2) << 21) | u(2048); // FSEQ
            case 6: return (0x15u << 25) | (u(2) << 21) | u(2048); // FSSET
            case 7: return (0x12u << 25) | (rng() & 0xFFFFFFu); // FCAND
            case 8: return (u(2) ? 0x11u : 0x1Cu) << 25 | (u(2) ? (rng() & 0xFFFFFFu) : (vit << 16)); // FCSET / FCGET
            case 9: return (0x08u << 25) | (vit << 16) | (vis << 11) | imm11; // IADDIU
            case 10: return (0x01u << 25) | (dest << 21) | (u(15) << 16) | (fs << 11) | imm11; // SQ
            case 11: return (0x00u << 25) | (dest << 21) | (ft << 16) | (vis << 11) | imm11; // LQ
            case 12: return (0x04u << 25) | (dest << 21) | (vit << 16) | (vis << 11) | imm11; // ILW
            case 13: return (0x05u << 25) | (dest << 21) | (u(16) << 16) | (vis << 11) | imm11; // ISW
            case 14: return lowerSpecial(0x38u + u(3), u(16), ft, fs); // DIV / SQRT / RSQRT (fsf/ftf)
            case 15: return lowerSpecial(u(2) ? 0x3Bu : 0x7Bu, 0, 0, 0); // WAITQ / WAITP
            case 16:
            {
                static constexpr uint8_t efu[] = {0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x78, 0x79, 0x7A, 0x7C, 0x7D, 0x7E};
                return lowerSpecial(efu[u(sizeof(efu))], dest, 0, fs);
            }
            case 17: return lowerSpecial(0x64u, dest, ft, 0); // MFP
            case 18: return lowerSpecial(u(2) ? 0x30u : 0x31u, dest, ft, fs); // MOVE / MR32
            case 19: return lowerSpecial(0x3Cu, u(4), vit, fs); // MTIR
            case 20: return lowerSpecial(0x3Du, dest, ft, vis); // MFIR
            case 21: return lowerSpecial(0x34u + u(4), dest, u(2) ? ft : vit, u(2) ? fs : vis); // LQI/SQI/LQD/SQD
            case 22: return lowerSpecial(0x40u + u(4), dest, ft, fs); // RNEXT/RGET/RINIT/RXOR
            case 23: return 0x80000000u | (vit << 16) | (vis << 11) | (viDest() << 6) | (0x30u + u(2)); // IADD/ISUB
            case 24: return 0x80000000u | (vit << 16) | (vis << 11) | (u(32) << 6) | 0x32u; // IADDI
            case 25: return lowerSpecial(0x3Eu + u(2), dest, vit, vis); // ILWR / ISWR
            case 26: return lowerSpecial(0x6Cu, 0, 0, 15u << 0) | (15u << 11); // XGKICK vi15
            case 27: // short forward or backward conditional branch (backward ones may loop to the budget)
            {
                int32_t offset = static_cast<int32_t>(u(7)) - 2;
                if (pairIndex + 1 + offset >= pairCount - 2 || pairIndex + 1 + offset < 0)
                    offset = 1;
                const uint32_t op = 0x28u + u(2); // IBEQ / IBNE
                return (op << 25) | (u(16) << 16) | (u(16) << 11) | (static_cast<uint32_t>(offset) & 0x7FFu);
            }
            case 28: return lowerSpecial(0x68u + u(2), 0, vit, 0); // XTOP / XITOP
            default: return (0x09u << 25) | (vit << 16) | (vis << 11) | imm11; // ISUBIU
            }
        }
    };

    // Fuzz program <iteration> (deterministic): code, data and state in before, TOP/ITOP in after.
    uint32_t buildFuzzProgram(int iteration, Snapshot &before, Snapshot &after, int32_t &pairCount, bool statusFree = false)
    {
        Fuzzer f(0x5EED0000u + static_cast<uint32_t>(iteration));
        f.statusFree = statusFree;
        before.code.assign(kCodeSize, 0);
        before.data.resize(kDataSize);
        for (uint32_t i = 0; i < kDataSize; i += 4)
        {
            const uint32_t w = f.u(4) == 0 ? (f.rng() & 0xFFFFu) : f.randomFloat();
            std::memcpy(before.data.data() + i, &w, 4);
        }
        // GIF tag for XGKICK (vi15 = 0x300): NLOOP 2, EOP, PACKED, NREG 1 (A+D), then 2 qwords.
        const uint64_t tag[2] = {2ull | (1ull << 15) | (1ull << 60), 0xEull};
        std::memcpy(before.data.data() + 0x300 * 16, tag, 16);

        VU1State &st = before.state;
        st = {};
        for (int r = 1; r < 32; ++r)
            for (int c = 0; c < 4; ++c)
            {
                const uint32_t w = f.randomFloat();
                std::memcpy(&st.vf[r][c], &w, 4);
            }
        st.vf[0][3] = 1.0f;
        for (int r = 1; r < 15; ++r)
            st.vi[r] = static_cast<int32_t>(f.u(3) == 0 ? f.u(65536) - 32768 : f.u(1024));
        st.vi[15] = 0x300;
        for (int c = 0; c < 4; ++c)
        {
            const uint32_t w = f.randomFloat();
            std::memcpy(&st.acc[c], &w, 4);
        }
        const uint32_t qw = f.randomFloat(), pw = f.randomFloat(), iw = f.randomFloat();
        std::memcpy(&st.q, &qw, 4);
        std::memcpy(&st.p, &pw, 4);
        std::memcpy(&st.i, &iw, 4);
        st.r = 0x3F800000u | (f.rng() & 0x7FFFFFu);
        st.mac = f.rng() & 0xFFFFu;
        st.status = f.rng() & 0xFFFu;
        st.clip = f.rng() & 0xFFFFFFu;

        pairCount = 8 + static_cast<int32_t>(f.u(120));
        const uint32_t startPC = 8u * f.u(64);
        for (int32_t k = 0; k < pairCount; ++k)
        {
            uint32_t up = f.upper(), lo = f.lower(k, pairCount);
            if (f.u(12) == 0)
            {
                up |= 0x80000000u; // I bit: lower is the I immediate
                lo = f.randomFloat();
            }
            if (k == pairCount - 2)
            {
                up |= 0x40000000u; // E bit; the next pair is the delay slot
                if ((lo >> 25) >= 0x20u && (lo >> 25) <= 0x2Fu)
                    lo = 0x8000033Cu;
            }
            if (k == pairCount - 1 && (lo >> 25) >= 0x20u && (lo >> 25) <= 0x2Fu)
                lo = 0x8000033Cu;
            const uint32_t pc = startPC + 8u * static_cast<uint32_t>(k);
            std::memcpy(before.code.data() + pc, &lo, 4);
            std::memcpy(before.code.data() + pc + 4, &up, 4);
        }
        before.startPC = startPC;
        after.state.top = f.u(1024);
        after.state.itop = f.u(1024);

        return startPC;
    }

    int fuzz(int iterations, GS &gs, PS2Memory &memory, bool statusFree)
    {
        int failures = 0;
        int errorRuns = 0;
        uint64_t totalCycles = 0, totalPackets = 0;
        const char *firstEnv = std::getenv("VU1_FUZZ_FIRST"); // debugging: start at this iteration
        const char *dumpEnv = std::getenv("VU1_FUZZ_DUMP");   // debugging: write the first failing program here
        for (int iteration = firstEnv ? std::atoi(firstEnv) : 0; iteration < iterations && failures < 5; ++iteration)
        {
            Snapshot before, after;
            int32_t pairCount = 0;
            const uint32_t startPC = buildFuzzProgram(iteration, before, after, pairCount, statusFree);
            uint8_t *vuCode = memory.getVU1Code();
            std::memcpy(vuCode, before.code.data(), kCodeSize);
            memory.markVU1CodeModified();
            const RunResult ref = runOnce(false, before, after, vuCode, gs, memory);
            const RunResult fast = runOnce(true, before, after, vuCode, gs, memory);
            totalCycles += ref.state.cycles;
            totalPackets += ref.packetCount;
            std::string report;
            int diffs = compareCores(ref, fast, report);
            // A program the reference stops with a runtime error (malformed GIF packet from random
            // stores over the tag, reserved op) is not compared with the compiled blocks: they apply
            // PATH1 progress lazily, so they notice the error later than the interpreter's next pair.
            if (g_aotCompare && !ref.stopped)
            {
                const RunResult aot = runOnce(true, before, after, vuCode, gs, memory, true);
                diffs += compareCores(ref, aot, report, false, "compiled");
            }
            errorRuns += ref.stopped;
            if (diffs != 0)
            {
                if (dumpEnv && failures == 0)
                {
                    std::ofstream f(dumpEnv, std::ios::binary);
                    const uint32_t header[2] = {startPC, 0x56553144u};
                    f.write(reinterpret_cast<const char *>(header), 8);
                    f.write(reinterpret_cast<const char *>(&before.state), sizeof(VU1State));
                    f.write(reinterpret_cast<const char *>(before.code.data()), kCodeSize);
                    f.write(reinterpret_cast<const char *>(before.data.data()), kDataSize);
                }
                ++failures;
                std::printf("fuzz iteration %d (seed %08x, %d pairs, start %04x, %llu cycles): DIFFERENT\n%s", iteration,
                            0x5EED0000u + iteration, pairCount, startPC,
                            static_cast<unsigned long long>(ref.state.cycles), report.c_str());
            }
        }
        std::printf("fuzz: %d program(s)%s, %d mismatch(es), %llu VU cycles, %llu PATH1 packets%s, %d runtime-error stop(s)%s\n",
                    iterations, statusFree ? " (STATUS-free)" : "", failures, static_cast<unsigned long long>(totalCycles),
                    static_cast<unsigned long long>(totalPackets), g_aotCompare ? ", compiled blocks compared" : "", errorRuns,
                    g_aotCompare ? " (not compared with compiled blocks)" : "");
        return failures;
    }
}

namespace
{
    // ---- AOT block compiler (--aot-gen, NOTES items 40 and 44) ----------------------------------
    // One C++ function per distinct 1 KiB microcode chunk (plus the bytes its last block runs into).
    // Every basic block of the chunk becomes a labelled straight-line block of C++ that keeps VU
    // registers in locals across blocks (they are loaded at function entry and stored at exit), with
    // the fast core's timing resolved per pair at generation time: the issue cycle is the maximum of
    // the previous cycle + 1 and the producers' ready cycles (producers inside the block are known;
    // the first pairs of a block test three hazard descriptors for the previous block's last pairs).
    // MAC results are only computed and queued where a flag read can observe them (liveness over the
    // chunk's blocks; leaving the chunk counts as a read). Helpers: src/lib/vu/ps2_vu1_block.h.
    uint64_t fnv64(const uint8_t *data, size_t size)
    {
        uint64_t h = 0xCBF29CE484222325ull;
        for (size_t i = 0; i < size; ++i)
            h = (h ^ data[i]) * 0x100000001B3ull;
        return h;
    }

    constexpr uint32_t kChunkBytes = VU1Interpreter::kAotChunkBytes;
    constexpr uint32_t kPairCount = kCodeSize / 8u;

    uint32_t fld(uint32_t w, int shift, uint32_t mask) { return (w >> shift) & mask; }
    uint32_t toComp(uint32_t dest) { return ((dest >> 3) & 1u) | (((dest >> 2) & 1u) << 1) | (((dest >> 1) & 1u) << 2) | ((dest & 1u) << 3); }
    int32_t imm11(uint32_t w) { return static_cast<int32_t>(w << 21) >> 21; }
    std::string hex4(uint32_t v)
    {
        char b[16];
        std::snprintf(b, sizeof(b), "%04X", v);
        return b;
    }
    std::string hexu(uint64_t v)
    {
        char b[32];
        std::snprintf(b, sizeof(b), "0x%llXu", static_cast<unsigned long long>(v));
        return b;
    }

    enum class Up { Nop, Fmac, Max, Mini, Itof, Ftoi, Abs, Clip, Reserved };
    enum { kSrcVec, kSrcBc, kSrcQ, kSrcI };
    // VU1Block::kAdd .. kOpMsub
    enum { kAdd = 1, kSub, kMul, kMadd, kMsub, kOpMula, kOpMsub };
    struct UpperOp
    {
        Up kind = Up::Reserved;
        int fkind = 0;
        int src = kSrcVec, bc = 0;
        bool toAcc = false;
        uint32_t dc = 0; // dest lanes, bit c = component c
        int fs = 0, ft = 0, dreg = 0;
        float scale = 1.0f;
        bool writesVf() const
        {
            return dc != 0u && (kind == Up::Fmac || kind == Up::Max || kind == Up::Mini || kind == Up::Itof ||
                                kind == Up::Ftoi || kind == Up::Abs);
        }
        bool productSum() const { return fkind == kMadd || fkind == kMsub || fkind == kOpMsub; }
    };

    UpperOp decodeUpper(uint32_t w)
    {
        UpperOp u;
        const uint32_t op = w & 0x3Fu;
        u.dc = toComp(fld(w, 21, 15));
        u.fs = static_cast<int>(fld(w, 11, 31));
        u.ft = static_cast<int>(fld(w, 16, 31));
        const int fd = static_cast<int>(fld(w, 6, 31));
        const auto fmac = [&](int kind, int src, int bc = 0)
        {
            u.kind = Up::Fmac;
            u.fkind = kind;
            u.src = src;
            u.bc = bc;
        };
        if (op < 0x3Cu)
        {
            u.dreg = fd;
            if (op <= 0x1Bu)
            {
                const int bc = static_cast<int>(op & 3u);
                switch (op >> 2)
                {
                case 0: fmac(kAdd, kSrcBc, bc); break;
                case 1: fmac(kSub, kSrcBc, bc); break;
                case 2: fmac(kMadd, kSrcBc, bc); break;
                case 3: fmac(kMsub, kSrcBc, bc); break;
                case 4: u.kind = Up::Max; u.src = kSrcBc; u.bc = bc; break;
                case 5: u.kind = Up::Mini; u.src = kSrcBc; u.bc = bc; break;
                default: fmac(kMul, kSrcBc, bc); break;
                }
                return u;
            }
            switch (op)
            {
            case 0x1C: fmac(kMul, kSrcQ); break;
            case 0x1D: u.kind = Up::Max; u.src = kSrcI; break;
            case 0x1E: fmac(kMul, kSrcI); break;
            case 0x1F: u.kind = Up::Mini; u.src = kSrcI; break;
            case 0x20: fmac(kAdd, kSrcQ); break;
            case 0x21: fmac(kMadd, kSrcQ); break;
            case 0x22: fmac(kAdd, kSrcI); break;
            case 0x23: fmac(kMadd, kSrcI); break;
            case 0x24: fmac(kSub, kSrcQ); break;
            case 0x25: fmac(kMsub, kSrcQ); break;
            case 0x26: fmac(kSub, kSrcI); break;
            case 0x27: fmac(kMsub, kSrcI); break;
            case 0x28: fmac(kAdd, kSrcVec); break;
            case 0x29: fmac(kMadd, kSrcVec); break;
            case 0x2A: fmac(kMul, kSrcVec); break;
            case 0x2B: u.kind = Up::Max; u.src = kSrcVec; break;
            case 0x2C: fmac(kSub, kSrcVec); break;
            case 0x2D: fmac(kMsub, kSrcVec); break;
            case 0x2E: fmac(kOpMsub, kSrcVec); break;
            case 0x2F: u.kind = Up::Mini; u.src = kSrcVec; break;
            default: u.kind = Up::Reserved; break;
            }
            return u;
        }
        const uint32_t special = (w & 3u) | ((w >> 4) & 0x7Cu);
        static const float kScale[4] = {1.0f, 16.0f, 4096.0f, 32768.0f};
        if (special <= 0x0Fu)
        {
            static const int kinds[4] = {kAdd, kSub, kMadd, kMsub};
            fmac(kinds[special >> 2], kSrcBc, static_cast<int>(special & 3u));
            u.toAcc = true;
            return u;
        }
        if (special <= 0x17u)
        {
            u.kind = special <= 0x13u ? Up::Itof : Up::Ftoi;
            u.dreg = u.ft;
            u.scale = kScale[special & 3u];
            return u;
        }
        if (special <= 0x1Bu)
        {
            fmac(kMul, kSrcBc, static_cast<int>(special & 3u));
            u.toAcc = true;
            return u;
        }
        u.toAcc = true;
        switch (special)
        {
        case 0x1C: fmac(kMul, kSrcQ); break;
        case 0x1D: u.kind = Up::Abs; u.toAcc = false; u.dreg = u.ft; break;
        case 0x1E: fmac(kMul, kSrcI); break;
        case 0x1F: u.kind = Up::Clip; u.toAcc = false; break;
        case 0x20: fmac(kAdd, kSrcQ); break;
        case 0x21: fmac(kMadd, kSrcQ); break;
        case 0x22: fmac(kAdd, kSrcI); break;
        case 0x23: fmac(kMadd, kSrcI); break;
        case 0x24: fmac(kSub, kSrcQ); break;
        case 0x25: fmac(kMsub, kSrcQ); break;
        case 0x26: fmac(kSub, kSrcI); break;
        case 0x27: fmac(kMsub, kSrcI); break;
        case 0x28: fmac(kAdd, kSrcVec); break;
        case 0x29: fmac(kMadd, kSrcVec); break;
        case 0x2A: fmac(kMul, kSrcVec); break;
        case 0x2C: fmac(kSub, kSrcVec); break;
        case 0x2D: fmac(kMsub, kSrcVec); break;
        case 0x2E: fmac(kOpMula, kSrcVec); break;
        case 0x2F:
        case 0x30: u.kind = Up::Nop; u.toAcc = false; break;
        default: u.kind = Up::Reserved; u.toAcc = false; break;
        }
        return u;
    }

    enum class Lo
    {
        Nop, Lq, Sq, Ilw, Isw, Iaddiu, Isubiu, Fceq, Fcand, Fcor, Fcget, Fmeq, Fmand, Fmor,
        B, Bal, Jr, Jalr, Ibeq, Ibne, Ibltz, Ibgtz, Iblez, Ibgez,
        Iadd, Isub, Iaddi, Iand, Ior, Move, Mr32, Lqi, Sqi, Lqd, Sqd, Div, Sqrt, Rsqrt, Waitq,
        Mtir, Mfir, Ilwr, Iswr, Xtop, Xitop, Xgkick, Generic, Fcset, Status, Reserved
    };
    struct LowerOp
    {
        Lo kind = Lo::Reserved;
        uint32_t dest = 0, dc = 0, imm24 = 0;
        int ft = 0, fs = 0, it = 0, is = 0, id = 0, fsf = 0, ftf = 0;
        int32_t imm = 0;
        bool isBranch() const { return kind >= Lo::B && kind <= Lo::Ibgez; }
        bool dynamicBranch() const { return kind == Lo::Jr || kind == Lo::Jalr; }
    };

    LowerOp decodeLower(uint32_t w)
    {
        LowerOp l;
        if (w == 0u || w == 0x8000033Cu)
        {
            l.kind = Lo::Nop;
            return l;
        }
        const uint32_t opHi = (w >> 25) & 0x7Fu;
        l.dest = fld(w, 21, 15);
        l.dc = toComp(l.dest);
        l.ft = static_cast<int>(fld(w, 16, 31));
        l.fs = static_cast<int>(fld(w, 11, 31));
        l.it = static_cast<int>(fld(w, 16, 15));
        l.is = static_cast<int>(fld(w, 11, 15));
        l.id = static_cast<int>(fld(w, 6, 15));
        l.imm = imm11(w);
        l.imm24 = w & 0xFFFFFFu;
        l.fsf = static_cast<int>(fld(w, 21, 3));
        l.ftf = static_cast<int>(fld(w, 23, 3));
        const int32_t imm15 = static_cast<int32_t>((w & 0x7FFu) | ((w >> 10) & 0x7800u));
        switch (opHi)
        {
        case 0x00: l.kind = Lo::Lq; break;
        case 0x01: l.kind = Lo::Sq; break;
        case 0x04: l.kind = Lo::Ilw; break;
        case 0x05: l.kind = Lo::Isw; break;
        case 0x08: l.kind = Lo::Iaddiu; l.imm = imm15; break;
        case 0x09: l.kind = Lo::Isubiu; l.imm = imm15; break;
        case 0x10: l.kind = Lo::Fceq; break;
        case 0x11: l.kind = Lo::Fcset; break;
        case 0x12: l.kind = Lo::Fcand; break;
        case 0x13: l.kind = Lo::Fcor; break;
        case 0x14: case 0x15: case 0x16: case 0x17: l.kind = Lo::Status; break;
        case 0x18: l.kind = Lo::Fmeq; break;
        case 0x1A: l.kind = Lo::Fmand; break;
        case 0x1B: l.kind = Lo::Fmor; break;
        case 0x1C: l.kind = Lo::Fcget; break;
        case 0x20: l.kind = Lo::B; break;
        case 0x21: l.kind = Lo::Bal; break;
        case 0x24: l.kind = Lo::Jr; break;
        case 0x25: l.kind = Lo::Jalr; break;
        case 0x28: l.kind = Lo::Ibeq; break;
        case 0x29: l.kind = Lo::Ibne; break;
        case 0x2C: l.kind = Lo::Ibltz; break;
        case 0x2D: l.kind = Lo::Ibgtz; break;
        case 0x2E: l.kind = Lo::Iblez; break;
        case 0x2F: l.kind = Lo::Ibgez; break;
        case 0x40:
        {
            const uint32_t direct = w & 0x3Fu;
            switch (direct)
            {
            case 0x30: l.kind = Lo::Iadd; return l;
            case 0x31: l.kind = Lo::Isub; return l;
            case 0x32: l.kind = Lo::Iaddi; l.imm = static_cast<int32_t>(fld(w, 6, 31) << 27) >> 27; return l;
            case 0x34: l.kind = Lo::Iand; return l;
            case 0x35: l.kind = Lo::Ior; return l;
            default: break;
            }
            if (direct < 0x3Cu)
                return l;
            const uint32_t special = (w & 3u) | ((w >> 4) & 0x7Cu);
            switch (special)
            {
            case 0x30: l.kind = Lo::Move; break;
            case 0x31: l.kind = Lo::Mr32; break;
            case 0x34: l.kind = Lo::Lqi; break;
            case 0x35: l.kind = Lo::Sqi; break;
            case 0x36: l.kind = Lo::Lqd; break;
            case 0x37: l.kind = Lo::Sqd; break;
            case 0x38: l.kind = Lo::Div; break;
            case 0x39: l.kind = Lo::Sqrt; break;
            case 0x3A: l.kind = Lo::Rsqrt; break;
            case 0x3B: l.kind = Lo::Waitq; break;
            case 0x3C: l.kind = Lo::Mtir; break;
            case 0x3D: l.kind = Lo::Mfir; break;
            case 0x3E: l.kind = Lo::Ilwr; break;
            case 0x3F: l.kind = Lo::Iswr; break;
            case 0x68: l.kind = Lo::Xtop; break;
            case 0x69: l.kind = Lo::Xitop; break;
            case 0x6C: l.kind = Lo::Xgkick; break;
            default:
                if ((special >= 0x40u && special <= 0x43u) || special == 0x64u || (special >= 0x70u && special <= 0x7Eu))
                    l.kind = Lo::Generic; // R ops, MFP, EFU, WAITP (the decoder flags the reserved ones)
                break;
            }
            return l;
        }
        default: break;
        }
        return l;
    }

    struct GPair
    {
        VU1Interpreter::AotPairInfo d{};
        UpperOp up;
        LowerOp lo;
        bool ok = false;     // compiled (else the block ends before it and the interpreter runs it)
        bool branch = false; // lower is a branch (delay slot follows)
        uint32_t target = 0; // static branch target
        bool macW = false, macR = false;
        int viWritten = 0;   // the VI the pair writes (fastStep truncates the lowest written one), 0 = none
    };

    std::vector<GPair> analyse(const uint8_t *code)
    {
        static VU1Interpreter decoder(VU1Interpreter::Unit::VU1);
        std::vector<GPair> P(kPairCount);
        for (uint32_t k = 0; k < kPairCount; ++k)
        {
            const uint32_t pc = k * 8u;
            GPair &p = P[k];
            p.d = decoder.aotPairInfo(code, pc);
            p.up = decodeUpper(p.d.upper);
            p.lo = p.d.iBit ? LowerOp{Lo::Nop} : decodeLower(p.d.lower);
            p.branch = p.lo.isBranch();
            p.target = (pc + 8u + static_cast<uint32_t>(p.lo.imm * 8)) & 0x3FFFu;
            p.macW = p.up.kind == Up::Fmac && p.up.dc != 0u;
            p.macR = p.lo.kind == Lo::Fmeq || p.lo.kind == Lo::Fmand || p.lo.kind == Lo::Fmor;
            p.viWritten = p.d.viWriteMask != 0u ? std::countr_zero(static_cast<uint32_t>(p.d.viWriteMask)) : 0;
            bool ok = !p.d.upperReserved && !p.d.lowerReserved && !p.d.eBit && !p.d.dBit && !p.d.tBit &&
                      p.up.kind != Up::Reserved && p.lo.kind != Lo::Status && p.lo.kind != Lo::Reserved;
            // The upper op writing vf0 is visible to the same pair's lower op in the interpreter.
            if (p.up.writesVf() && !p.up.toAcc && p.up.dreg == 0 && p.lo.kind != Lo::Nop)
                ok = false;
            // Two flag writes in one cycle (the FIFO could overflow where the interpreter's would).
            if ((p.macW || p.up.kind == Up::Clip) && p.lo.kind == Lo::Fcset)
                ok = false;
            // All-zero pairs (unused code memory) end a block, so blocks stay within the real code.
            if (p.d.lower == 0u && p.d.upper == 0u)
                ok = false;
            p.ok = ok;
        }
        for (uint32_t k = 0; k < kPairCount; ++k)
            if (P[k].branch && (k + 1u >= kPairCount || !P[k + 1u].ok || P[k + 1u].branch))
                P[k].ok = false; // branch in a delay slot / uncompiled delay slot: interpreter
        return P;
    }

    std::set<uint32_t> leadersOf(const std::vector<GPair> &P, const std::set<uint32_t> &entries)
    {
        std::set<uint32_t> L = entries;
        for (uint32_t a = 0; a < kCodeSize; a += kChunkBytes)
            L.insert(a);
        for (uint32_t k = 0; k < kPairCount; ++k)
        {
            const uint32_t pc = k * 8u;
            if (P[k].branch)
            {
                if (!P[k].lo.dynamicBranch())
                    L.insert(P[k].target);
                L.insert((pc + 16u) & 0x3FFFu);
            }
            if (!P[k].ok)
                L.insert((pc + 8u) & 0x3FFFu);
        }
        return L;
    }

    // End (exclusive) of the code a chunk's blocks can cover: the block holding the chunk's last pair
    // runs to the first branch delay slot or uncompiled pair at or after it.
    uint32_t coverageEnd(const std::vector<GPair> &P, uint32_t A)
    {
        const uint32_t last = A + kChunkBytes - 8u;
        if (last >= 8u && P[(last - 8u) / 8u].ok && P[(last - 8u) / 8u].branch)
            return A + kChunkBytes;
        // At most one more chunk: a longer block is cut there (exit to the interpreter / next chunk).
        const uint32_t cap = std::min(kCodeSize, A + 2u * kChunkBytes);
        for (uint32_t q = last; q < cap; q += 8u)
        {
            if (!P[q / 8u].ok)
                return std::max(q, A + kChunkBytes);
            if (P[q / 8u].branch)
                return q + 16u;
        }
        return cap;
    }

    struct UnitSource
    {
        uint32_t address = 0, end = 0;
        std::vector<uint8_t> image;
        std::set<uint32_t> leaders;
    };

    void collectUnits(const std::vector<uint8_t> &image, const std::set<uint32_t> &entries,
                      std::map<std::tuple<uint32_t, uint32_t, uint64_t>, UnitSource> &out)
    {
        const std::vector<GPair> P = analyse(image.data());
        const std::set<uint32_t> leaders = leadersOf(P, entries);
        for (uint32_t A = 0; A + kChunkBytes <= kCodeSize; A += kChunkBytes)
        {
            bool empty = true;
            for (uint32_t i = 0; i < kChunkBytes && empty; ++i)
                empty = image[A + i] == 0u;
            if (empty)
                continue;
            const uint32_t E = coverageEnd(P, A);
            UnitSource &u = out[{A, E - A, fnv64(image.data() + A, E - A)}];
            if (u.image.empty())
            {
                u.address = A;
                u.end = E;
                u.image = image;
            }
            for (auto it = leaders.lower_bound(A); it != leaders.end() && *it < A + kChunkBytes; ++it)
                u.leaders.insert(*it);
        }
    }

    struct UnitGen
    {
        const std::vector<GPair> &P;
        const UnitSource &src;
        std::string name;
        std::set<uint32_t> labels;
        struct Block
        {
            uint32_t start = 0;
            std::vector<uint32_t> pcs;
            bool cond = false, uncond = false, dyn = false;
            uint32_t fall = 0, taken = 0, branchPc = 0;
            bool needsPre = false, pass = false, liveIn = false, liveOut = false, hasExit = false;
            std::vector<uint32_t> succ;
        };
        std::vector<Block> blocks;
        std::map<uint32_t, size_t> blockAt;
        std::set<uint32_t> liveMac;
        std::string body;
        std::set<int> vfUsed, vfWritten, viUsed, viWritten;
        bool accUsed = false, accWritten = false, iUsed = false, iWritten = false, qUsed = false, clipUsed = false;
        int lvl[33][4]{};
        std::string ntmp[33];
        uint32_t stats[4]{}; // pairs, blocks, live MAC writers, MAC writers

        UnitGen(const std::vector<GPair> &pairs, const UnitSource &s, std::string n) : P(pairs), src(s), name(std::move(n)) {}

        const GPair &at(uint32_t pc) const { return P[(pc & 0x3FFFu) / 8u]; }
        bool isLabel(uint32_t pc) const { return pc < kCodeSize && labels.count(pc) != 0u; }

        void buildBlocks()
        {
            const uint32_t A = src.address;
            for (uint32_t L : src.leaders)
                if (L >= A && L < A + kChunkBytes && P[L / 8u].ok)
                    labels.insert(L);
            for (uint32_t L : labels)
            {
                Block b;
                b.start = L;
                uint32_t p = L;
                for (;;)
                {
                    if (p >= kCodeSize)
                    {
                        b.fall = 0u;
                        break;
                    }
                    if (p >= src.end)
                    {
                        b.fall = p;
                        break;
                    }
                    if (p != L && isLabel(p))
                    {
                        b.fall = p;
                        break;
                    }
                    if (!P[p / 8u].ok)
                    {
                        b.fall = p;
                        break;
                    }
                    b.pcs.push_back(p);
                    if (P[p / 8u].branch)
                    {
                        b.pcs.push_back(p + 8u);
                        b.branchPc = p;
                        const LowerOp &lo = P[p / 8u].lo;
                        b.fall = (p + 16u) & 0x3FFFu;
                        b.taken = P[p / 8u].target;
                        b.dyn = lo.dynamicBranch();
                        b.uncond = lo.kind == Lo::B || lo.kind == Lo::Bal;
                        b.cond = !b.dyn && !b.uncond;
                        break;
                    }
                    p += 8u;
                }
                if (b.pcs.back() + 8u > src.end)
                    throw std::runtime_error("block runs past the unit's coverage");
                if (b.dyn)
                    b.hasExit = true;
                else
                {
                    std::vector<uint32_t> s;
                    if (b.cond || b.uncond)
                        s.push_back(b.taken);
                    if (!b.uncond)
                        s.push_back(b.fall);
                    for (uint32_t x : s)
                    {
                        if (isLabel(x))
                            b.succ.push_back(x);
                        else
                            b.hasExit = true;
                    }
                }
                blockAt[L] = blocks.size();
                blocks.push_back(std::move(b));
            }
        }

        void macLiveness()
        {
            for (Block &b : blocks)
            {
                const int n = static_cast<int>(b.pcs.size());
                bool writerEarly = false;
                for (int i = 0; i < n; ++i)
                {
                    if (at(b.pcs[i]).macR)
                    {
                        bool covered = false;
                        for (int w = 0; w <= i - 4; ++w)
                            covered = covered || at(b.pcs[w]).macW;
                        if (!covered)
                            b.needsPre = true;
                    }
                    if (i <= n - 4 && at(b.pcs[i]).macW)
                        writerEarly = true;
                }
                b.pass = !writerEarly;
                // Every block start can leave the chunk (cycle budget check): the MAC writers a later
                // read could observe must be queued there too.
                b.hasExit = true;
            }
            for (bool changed = true; changed;)
            {
                changed = false;
                for (Block &b : blocks)
                {
                    bool out = b.hasExit;
                    for (uint32_t s : b.succ)
                        out = out || blocks[blockAt[s]].liveIn;
                    const bool in = b.needsPre || (out && b.pass);
                    if (out != b.liveOut || in != b.liveIn)
                    {
                        b.liveOut = out;
                        b.liveIn = in;
                        changed = true;
                    }
                }
            }
            const auto mark = [&](const Block &b, int r)
            {
                // Writers a read before pair r can observe: the newest one at r-4 or earlier, and
                // any in r-3 .. r-1 (stalls can make those ready too).
                for (int w = r - 1; w >= 0; --w)
                {
                    if (!at(b.pcs[w]).macW)
                        continue;
                    liveMac.insert(b.pcs[w]);
                    if (w <= r - 4)
                        break;
                }
            };
            for (const Block &b : blocks)
            {
                const int n = static_cast<int>(b.pcs.size());
                for (int i = 0; i < n; ++i)
                    if (at(b.pcs[i]).macR)
                        mark(b, i);
                if (b.liveOut)
                    mark(b, n);
                for (int i = 0; i < n; ++i)
                    if (at(b.pcs[i]).macW)
                        ++stats[3];
            }
            stats[2] = static_cast<uint32_t>(liveMac.size());
        }

        // ---- emission helpers ----
        void line(const std::string &s) { body += "        " + s + "\n"; }
        std::string vf(int r)
        {
            if (r == 0)
                return "B::vf0()";
            vfUsed.insert(r);
            return "v" + std::to_string(r);
        }
        std::string vi(int r)
        {
            if (r == 0)
                return "0";
            viUsed.insert(r);
            return "i" + std::to_string(r);
        }
        void setVi(int r, const std::string &expr)
        {
            if (r == 0)
                return;
            viUsed.insert(r);
            viWritten.insert(r);
            line("i" + std::to_string(r) + " = static_cast<int32_t>(static_cast<int16_t>(" + expr + "));");
        }
        // Normalized operand (normalizeOperand on every lane) of VF reg (32 = ACC); lanes = lanes read.
        std::string norm(int reg, uint32_t lanes, const std::string &tag)
        {
            if (reg == 0)
                return "B::vf0()";
            bool normal = true;
            for (int c = 0; c < 4; ++c)
                if ((lanes >> c) & 1u)
                    normal = normal && lvl[reg][c] == 2;
            const std::string raw = reg == 32 ? (accUsed = true, std::string("acc")) : vf(reg);
            if (normal)
                return raw;
            if (!ntmp[reg].empty())
                return ntmp[reg];
            bool noInf = true;
            for (int c = 0; c < 4; ++c)
                noInf = noInf && lvl[reg][c] >= 1;
            const std::string n = "n" + (reg == 32 ? std::string("a") : std::to_string(reg)) + "_" + tag;
            line("const __m128 " + n + " = B::" + (noInf ? "nd4(" : "n4(") + raw + ");");
            ntmp[reg] = n;
            return n;
        }
        void setVf(int reg, uint32_t dc, const std::string &value, const int levels[4])
        {
            if (dc == 0u)
                return;
            if (reg == 32)
            {
                accUsed = accWritten = true;
                line("acc = B::blend<" + std::to_string(dc) + ">(acc, " + value + ");");
            }
            else
            {
                if (reg == 0)
                    return;
                vfWritten.insert(reg);
                line(vf(reg) + " = B::blend<" + std::to_string(dc) + ">(" + vf(reg) + ", " + value + ");");
            }
            for (int c = 0; c < 4; ++c)
                if ((dc >> c) & 1u)
                    lvl[reg][c] = levels[c];
            ntmp[reg].clear();
        }
        void setVf(int reg, uint32_t dc, const std::string &value, int level)
        {
            const int levels[4] = {level, level, level, level};
            setVf(reg, dc, value, levels);
        }
        void spillAll() { body += "        /*SPILL*/\n"; }
        void reloadAll(int keepVf) { body += "        /*RELOAD " + std::to_string(keepVf) + "*/\n"; }

        // Value of VI reg r as read by the branch at block index i (readBranchVi: right after a pair
        // that delays branch reads, its VI write is not yet visible).
        std::string branchVi(const Block &b, size_t i, int r)
        {
            if (r == 0)
                return "0";
            if (i == 0)
                return "(bbV && bbR == " + std::to_string(r) + "u ? bbX : " + vi(r) + ")";
            const GPair &prev = at(b.pcs[i - 1]);
            if (prev.d.delaysNextBranchRead && prev.viWritten == r)
                return "o" + hex4(b.pcs[i - 1]);
            return vi(r);
        }

        void emitStall(const Block &b, size_t i)
        {
            const GPair &p = at(b.pcs[i]);
            const uint64_t rlo = p.d.vfReadLo, rhi = p.d.vfReadHi;
            if ((rlo | rhi) != 0u)
            {
                bool inBlock = false;
                for (size_t j = i; j-- > 0 && i - j <= 3u;)
                {
                    const GPair &q = at(b.pcs[j]);
                    if (((q.d.vfWriteLo & rlo) | (q.d.vfWriteHi & rhi)) != 0u)
                    {
                        line("c = std::max<uint64_t>(c, c" + hex4(b.pcs[j]) + " + 4u);");
                        inBlock = true;
                        break;
                    }
                }
                if (!inBlock)
                    for (size_t k = 1; i + k <= 3u; ++k)
                    {
                        const std::string h = "h" + std::to_string(k);
                        line("if (((" + h + "l & " + hexu(rlo) + "ll) | (" + h + "h & " + hexu(rhi) + "ll)) != 0u) c = std::max(c, " + h + "v);");
                    }
            }
            for (uint32_t m = p.d.viReadMask; m != 0u; m &= m - 1u)
            {
                const int v = std::countr_zero(m);
                bool found = false;
                for (size_t j = i; j-- > 0;)
                {
                    const GPair &q = at(b.pcs[j]);
                    if ((q.d.viWriteMask >> v) & 1u)
                    {
                        found = true;
                        if (i - j <= 3u && q.d.viWriteLatency > i - j)
                            line("c = std::max<uint64_t>(c, c" + hex4(b.pcs[j]) + " + " + std::to_string(q.d.viWriteLatency) + "u);");
                        break;
                    }
                }
                if (!found && i < 3u)
                {
                    std::string chain;
                    for (size_t k = 1; i + k <= 3u; ++k)
                    {
                        const std::string h = "h" + std::to_string(k);
                        chain += (k > 1 ? " else if ((" : "if ((") + h + "m & " + hexu(1u << v) + ") != 0u) c = std::max(c, " + h + "i);";
                    }
                    line(chain);
                }
            }
            const uint8_t st = p.d.fastStall;
            if ((st & (VU1Interpreter::kAotStallFdiv | VU1Interpreter::kAotStallWaitQ)) != 0u)
                line("c = B::fdivReady(vu, c);");
            if ((st & VU1Interpreter::kAotStallEfu) != 0u)
                line("c = B::efuReady(vu, c);");
            if ((st & VU1Interpreter::kAotStallWaitP) != 0u)
                line("c = B::waitPReady(vu, c);");
            if ((st & VU1Interpreter::kAotStallXgkick) != 0u)
            {
                // Waits while the previous transfer runs (PATH1 progresses each cycle), then starts.
                line("c = B::xgkick(vu, xc, c, static_cast<uint32_t>(static_cast<uint16_t>(" + vi(p.lo.is) + ")));");
                line("if (B::stopped(vu)) { npc = " + hexu((b.pcs[i] + 8u) & 0x3FFFu) + "; goto X_exit; }");
            }
        }

        std::string operandT(const UpperOp &u, const std::string &tag)
        {
            switch (u.src)
            {
            case kSrcBc: return "B::bc<" + std::to_string(u.bc) + ">(" + norm(u.ft, 1u << u.bc, tag) + ")";
            case kSrcQ: qUsed = true; return "_mm_set1_ps(qn)";
            case kSrcI: iUsed = true; return "_mm_set1_ps(in_)";
            default: return norm(u.ft, u.fkind == kOpMsub || u.fkind == kOpMula ? 7u : u.dc, tag);
            }
        }

        void emitPair(const Block &b, size_t i)
        {
            const uint32_t pc = b.pcs[i];
            const GPair &p = at(pc);
            const std::string T = hex4(pc);
            char cm[96];
            std::snprintf(cm, sizeof(cm), "// %04X: %08X %08X", pc, p.d.upper, p.d.lower);
            line(cm);
            emitStall(b, i);
            line("const uint64_t c" + T + " = c;");
            const UpperOp &u = p.up;
            const LowerOp &lo = p.lo;
            const bool readsQ = (u.kind == Up::Fmac || u.kind == Up::Max || u.kind == Up::Mini) && u.src == kSrcQ;
            if (readsQ || lo.kind == Lo::Div || lo.kind == Lo::Sqrt || lo.kind == Lo::Rsqrt || lo.kind == Lo::Waitq)
            {
                qUsed = true;
                line("B::syncQ(vu, c, q, qn);");
            }
            if (p.d.delaysNextBranchRead && p.viWritten != 0)
                line("const int32_t o" + T + " = " + vi(p.viWritten) + ";");

            // ---- upper: result into u<pc>, committed after the lower op (which sees the old value)
            std::string uval;
            int ulevel = 0;
            int udreg = u.toAcc ? 32 : u.dreg;
            switch (u.kind)
            {
            case Up::Fmac:
            {
                if (u.dc == 0u)
                    break;
                const bool op = u.fkind == kOpMula || u.fkind == kOpMsub;
                std::string s = norm(u.fs, op ? 7u : u.dc, T);
                std::string t = operandT(u, T);
                if (op)
                {
                    s = "_mm_shuffle_ps(" + s + ", " + s + ", 0xC9)"; // yzxw
                    t = "_mm_shuffle_ps(" + t + ", " + t + ", 0xD2)"; // zxyw
                }
                const std::string a = u.productSum() ? norm(32, op ? 7u : u.dc, T) : std::string("_mm_setzero_ps()");
                const bool live = liveMac.count(pc) != 0u;
                line("uint32_t m" + T + " = 0u;");
                line("const __m128 u" + T + " = B::fmac<" + std::to_string(u.fkind) + ", " + std::to_string(u.dc) + ", " +
                     (live ? "true" : "false") + ">(" + s + ", " + t + ", " + a + ", m" + T + ");");
                if (live)
                    line("B::pushFlag(vu, c" + T + ", m" + T + ", 0u, true, false);");
                uval = "u" + T;
                ulevel = u.productSum() ? 1 : 2;
                break;
            }
            case Up::Max:
            case Up::Mini:
                if (u.dc == 0u)
                    break;
                line("const __m128 u" + T + " = " + (u.kind == Up::Max ? "_mm_max_ps(" : "_mm_min_ps(") + norm(u.fs, u.dc, T) + ", " +
                     operandT(u, T) + ");");
                uval = "u" + T;
                ulevel = 2;
                break;
            case Up::Itof:
                if (u.dc == 0u)
                    break;
                line("const __m128 u" + T + " = B::itof(" + vf(u.fs) + ", " + std::to_string(u.scale) + "f);");
                uval = "u" + T;
                ulevel = 2;
                break;
            case Up::Ftoi:
                if (u.dc == 0u)
                    break;
                line("const __m128 u" + T + " = B::ftoi(" + norm(u.fs, u.dc, T) + ", " + std::to_string(u.scale) + "f);");
                uval = "u" + T;
                ulevel = 0;
                break;
            case Up::Abs:
                if (u.dc == 0u)
                    break;
                line("const __m128 u" + T + " = B::absv(" + norm(u.fs, u.dc, T) + ");");
                uval = "u" + T;
                ulevel = 2;
                break;
            case Up::Clip:
                clipUsed = true;
                line("clw = ((clw << 6) | B::clip(" + vf(u.fs) + ", " + vf(u.ft) + ")) & 0xFFFFFFu;");
                line("B::pushFlag(vu, c" + T + ", 0u, clw, false, true);");
                break;
            default:
                break;
            }
            if (p.d.iBit)
            {
                float imm;
                std::memcpy(&imm, &p.d.lower, 4);
                uint32_t bits;
                const float n = vu1fastNormalize(imm);
                std::memcpy(&bits, &n, 4);
                iUsed = iWritten = true;
                line("iv = B::fbits(" + hexu(bits) + "); in_ = iv;");
            }

            // ---- lower
            const int suppressed = p.d.suppressedLowerVf;
            const auto vfDst = [&](int reg) { return reg != 0 && reg != suppressed; };
            const auto addrImm = [&]() { return "static_cast<uint32_t>(" + vi(lo.kind == Lo::Sq ? lo.it : lo.is) + " + (" + std::to_string(lo.imm) + "))"; };
            const std::string dcs = std::to_string(lo.dc);
            switch (lo.kind)
            {
            case Lo::Nop:
            case Lo::Waitq:
            case Lo::Xgkick:
                break;
            case Lo::Lq:
                if (vfDst(lo.ft))
                    setVf(lo.ft, lo.dc, "B::lq(d, " + addrImm() + ")", 0);
                break;
            case Lo::Sq:
                if (lo.dc != 0u)
                {
                    line("B::beforeStore(vu, xc, c" + T + ");");
                    line("B::sq<" + dcs + ">(d, " + addrImm() + ", " + vf(lo.fs) + ");");
                }
                break;
            case Lo::Ilw:
            case Lo::Ilwr:
            {
                const int comp = (lo.dest & 8u) ? 0 : (lo.dest & 4u) ? 1 : (lo.dest & 2u) ? 2 : 3;
                const std::string a = lo.kind == Lo::Ilw ? addrImm() : "static_cast<uint32_t>(static_cast<uint16_t>(" + vi(lo.is) + "))";
                setVi(lo.it, "B::ilw(d, " + a + ", " + std::to_string(comp) + ")");
                break;
            }
            case Lo::Isw:
            case Lo::Iswr:
                if (lo.dc != 0u)
                {
                    const std::string a = lo.kind == Lo::Isw ? addrImm() : "static_cast<uint32_t>(static_cast<uint16_t>(" + vi(lo.is) + "))";
                    line("B::beforeStore(vu, xc, c" + T + ");");
                    line("B::sq<" + dcs + ">(d, " + a + ", B::splatBits(static_cast<int32_t>(static_cast<uint16_t>(" + vi(lo.it) + "))));");
                }
                break;
            case Lo::Iaddiu: setVi(lo.it, vi(lo.is) + " + " + std::to_string(lo.imm)); break;
            case Lo::Isubiu: setVi(lo.it, vi(lo.is) + " - " + std::to_string(lo.imm)); break;
            case Lo::Fceq:
                line("B::retireFlags(vu, c" + T + ");");
                setVi(1, "(B::clipFlags(vu) & 0xFFFFFFu) == " + hexu(lo.imm24) + " ? 1 : 0");
                break;
            case Lo::Fcand:
                line("B::retireFlags(vu, c" + T + ");");
                setVi(1, "(B::clipFlags(vu) & " + hexu(lo.imm24) + ") != 0u ? 1 : 0");
                break;
            case Lo::Fcor:
                line("B::retireFlags(vu, c" + T + ");");
                setVi(1, "(B::clipFlags(vu) | " + hexu(lo.imm24) + ") == 0xFFFFFFu ? 1 : 0");
                break;
            case Lo::Fcget:
                line("B::retireFlags(vu, c" + T + ");");
                setVi(lo.it, "B::clipFlags(vu) & 0xFFFu");
                break;
            case Lo::Fmeq:
                line("B::retireFlags(vu, c" + T + ");");
                setVi(lo.it, "(B::mac(vu) & 0xFFFFu) == static_cast<uint32_t>(static_cast<uint16_t>(" + vi(lo.is) + ")) ? 1 : 0");
                break;
            case Lo::Fmand:
                line("B::retireFlags(vu, c" + T + ");");
                setVi(lo.it, "B::mac(vu) & static_cast<uint32_t>(static_cast<uint16_t>(" + vi(lo.is) + "))");
                break;
            case Lo::Fmor:
                line("B::retireFlags(vu, c" + T + ");");
                setVi(lo.it, "B::mac(vu) | static_cast<uint32_t>(static_cast<uint16_t>(" + vi(lo.is) + "))");
                break;
            case Lo::B:
            case Lo::Bal:
                if (lo.kind == Lo::Bal)
                    setVi(lo.it, std::to_string((pc + 16u) / 8u));
                break;
            case Lo::Jr:
            case Lo::Jalr:
                line("const uint32_t j" + T + " = (static_cast<uint32_t>(static_cast<uint16_t>(" + branchVi(b, i, lo.is) +
                     ")) * 8u) & 0x3FFFu;");
                if (lo.kind == Lo::Jalr)
                    setVi(lo.it, std::to_string((pc + 16u) / 8u));
                break;
            case Lo::Ibeq:
            case Lo::Ibne:
            {
                const std::string a = "static_cast<int16_t>(" + branchVi(b, i, lo.is) + ")";
                const std::string c2 = "static_cast<int16_t>(" + branchVi(b, i, lo.it) + ")";
                line("const bool t" + T + " = " + a + (lo.kind == Lo::Ibeq ? " == " : " != ") + c2 + ";");
                break;
            }
            case Lo::Ibltz:
            case Lo::Ibgtz:
            case Lo::Iblez:
            case Lo::Ibgez:
            {
                static const char *ops[4] = {" < 0", " > 0", " <= 0", " >= 0"};
                line("const bool t" + T + " = static_cast<int16_t>(" + branchVi(b, i, lo.is) + ")" +
                     ops[static_cast<int>(lo.kind) - static_cast<int>(Lo::Ibltz)] + ";");
                break;
            }
            case Lo::Iadd: setVi(lo.id, vi(lo.is) + " + " + vi(lo.it)); break;
            case Lo::Isub: setVi(lo.id, vi(lo.is) + " - " + vi(lo.it)); break;
            case Lo::Iaddi: setVi(lo.it, vi(lo.is) + " + (" + std::to_string(lo.imm) + ")"); break;
            case Lo::Iand: setVi(lo.id, vi(lo.is) + " & " + vi(lo.it)); break;
            case Lo::Ior: setVi(lo.id, vi(lo.is) + " | " + vi(lo.it)); break;
            case Lo::Move:
                if (vfDst(lo.ft))
                {
                    int levels[4];
                    for (int c = 0; c < 4; ++c)
                        levels[c] = lo.fs == 0 ? 2 : lvl[lo.fs][c];
                    setVf(lo.ft, lo.dc, vf(lo.fs), levels);
                }
                break;
            case Lo::Mr32:
                if (vfDst(lo.ft))
                {
                    int levels[4];
                    for (int c = 0; c < 4; ++c)
                        levels[c] = lo.fs == 0 ? 2 : lvl[lo.fs][(c + 1) & 3];
                    const std::string s = vf(lo.fs);
                    setVf(lo.ft, lo.dc, "_mm_shuffle_ps(" + s + ", " + s + ", 0x39)", levels);
                }
                break;
            case Lo::Lqi:
                if (vfDst(lo.ft))
                    setVf(lo.ft, lo.dc, "B::lq(d, static_cast<uint32_t>(static_cast<uint16_t>(" + vi(lo.is) + ")))", 0);
                setVi(lo.is, vi(lo.is) + " + 1");
                break;
            case Lo::Lqd:
                setVi(lo.is, vi(lo.is) + " - 1");
                if (vfDst(lo.ft))
                    setVf(lo.ft, lo.dc, "B::lq(d, static_cast<uint32_t>(static_cast<uint16_t>(" + vi(lo.is) + ")))", 0);
                break;
            case Lo::Sqi:
            case Lo::Sqd:
                if (lo.kind == Lo::Sqd)
                    setVi(lo.it, vi(lo.it) + " - 1");
                if (lo.dc != 0u)
                {
                    line("B::beforeStore(vu, xc, c" + T + ");");
                    line("B::sq<" + dcs + ">(d, static_cast<uint32_t>(static_cast<uint16_t>(" + vi(lo.it) + ")), " + vf(lo.fs) + ");");
                }
                if (lo.kind == Lo::Sqi)
                    setVi(lo.it, vi(lo.it) + " + 1");
                break;
            case Lo::Div:
                line("B::div(vu, c" + T + ", B::n1(B::lane<" + std::to_string(lo.fsf) + ">(" + vf(lo.fs) + ")), B::n1(B::lane<" +
                     std::to_string(lo.ftf) + ">(" + vf(lo.ft) + ")));");
                break;
            case Lo::Sqrt:
                line("B::sqrtq(vu, c" + T + ", B::n1(B::lane<" + std::to_string(lo.ftf) + ">(" + vf(lo.ft) + ")));");
                break;
            case Lo::Rsqrt:
                line("B::rsqrt(vu, c" + T + ", B::n1(B::lane<" + std::to_string(lo.fsf) + ">(" + vf(lo.fs) + ")), B::n1(B::lane<" +
                     std::to_string(lo.ftf) + ">(" + vf(lo.ft) + ")));");
                break;
            case Lo::Mtir:
                setVi(lo.it, "B::laneBits(" + vf(lo.fs) + ", " + std::to_string(lo.fsf) + ") & 0xFFFFu");
                break;
            case Lo::Mfir:
                if (vfDst(lo.ft))
                    setVf(lo.ft, lo.dc, "B::splatBits(static_cast<int32_t>(static_cast<int16_t>(" + vi(lo.is) + ")))", 0);
                break;
            case Lo::Xtop: setVi(lo.it, "B::top(vu) & 0x3FFu"); break;
            case Lo::Xitop: setVi(lo.it, "B::itop(vu) & 0x3FFu"); break;
            case Lo::Generic:
            case Lo::Fcset:
            default:
            {
                // Interpreter fallback: everything cached goes to memory and comes back.
                spillAll();
                line(std::string("if (!B::genericLower(vu, r, ") + hexu(p.d.lower) + ", " + hexu(p.d.upper) + ", c" + T + ", " +
                     (p.d.sync ? "true" : "false") + ")) { npc = " + hexu((pc + 8u) & 0x3FFFu) + "; goto X_exit; }");
                reloadAll(suppressed);
                if (p.viWritten != 0)
                    setVi(p.viWritten, vi(p.viWritten));
                if (lo.kind == Lo::Fcset)
                    clipUsed = true;
                const int w = p.d.lowerWriteReg;
                if (w != 0 && w != suppressed)
                {
                    for (int c = 0; c < 4; ++c)
                        lvl[w][c] = 0;
                    ntmp[w].clear();
                    vfUsed.insert(w);
                    vfWritten.insert(w);
                }
                break;
            }
            }

            // ---- upper commit
            if (!uval.empty())
                setVf(udreg, u.dc, uval, ulevel);
            line("c = c" + T + " + 1u;");
        }

        void emitEdge(const Block &b, uint32_t target)
        {
            const GPair &last = at(b.pcs.back());
            const std::string bb = last.d.delaysNextBranchRead && last.viWritten != 0
                                       ? "bbV = true; bbR = " + std::to_string(last.viWritten) + "u; bbX = o" + hex4(b.pcs.back()) + ";"
                                       : std::string("bbV = false;");
            if (isLabel(target))
            {
                if (at(target).branch)
                    line(bb);
                line("goto L_" + hex4(target) + ";");
            }
            else
            {
                line(bb);
                line("npc = " + hexu(target & 0x3FFFu) + "; goto X_exit;");
            }
        }

        void emitBlock(const Block &b)
        {
            for (auto &l : lvl)
                for (int &x : l)
                    x = 0;
            for (auto &s : ntmp)
                s.clear();
            uint64_t bound = 8u;
            for (uint32_t pc : b.pcs)
            {
                const uint8_t st = at(pc).d.fastStall;
                bound += 4u;
                if ((st & (VU1Interpreter::kAotStallFdiv | VU1Interpreter::kAotStallWaitQ)) != 0u)
                    bound += 16u;
                if ((st & (VU1Interpreter::kAotStallEfu | VU1Interpreter::kAotStallWaitP)) != 0u)
                    bound += 64u;
                if ((st & VU1Interpreter::kAotStallXgkick) != 0u)
                    bound += 8256u;
            }
            const std::string L = hex4(b.start);
            body += "    L_" + L + ":\n    {\n";
            line("if (c + " + std::to_string(bound) + "u > be) { npc = 0x" + L + "u; goto X_exit; }");
            for (size_t i = 0; i < b.pcs.size(); ++i)
                emitPair(b, i);
            // Hazard descriptors for the next block: the last three pairs issued.
            const auto hz = [&](int k, uint32_t pc)
            {
                const GPair &p = at(pc);
                const std::string h = "h" + std::to_string(k), T = hex4(pc);
                line(h + "l = " + hexu(p.d.vfWriteLo) + "ll; " + h + "h = " + hexu(p.d.vfWriteHi) + "ll; " + h + "v = c" + T + " + 4u; " + h +
                     "m = " + hexu(p.d.viWriteMask) + "; " + h + "i = c" + T + " + " + std::to_string(p.d.viWriteLatency) + "u;");
            };
            const size_t n = b.pcs.size();
            if (n >= 3u)
            {
                hz(3, b.pcs[n - 3]);
                hz(2, b.pcs[n - 2]);
                hz(1, b.pcs[n - 1]);
            }
            else if (n == 2u)
            {
                line("h3l = h1l; h3h = h1h; h3v = h1v; h3m = h1m; h3i = h1i;");
                hz(2, b.pcs[0]);
                hz(1, b.pcs[1]);
            }
            else
            {
                line("h3l = h2l; h3h = h2h; h3v = h2v; h3m = h2m; h3i = h2i;");
                line("h2l = h1l; h2h = h1h; h2v = h1v; h2m = h1m; h2i = h1i;");
                hz(1, b.pcs[0]);
            }
            if (b.dyn)
            {
                const GPair &last = at(b.pcs.back());
                line(last.d.delaysNextBranchRead && last.viWritten != 0
                         ? "bbV = true; bbR = " + std::to_string(last.viWritten) + "u; bbX = o" + hex4(b.pcs.back()) + ";"
                         : std::string("bbV = false;"));
                line("npc = j" + hex4(b.branchPc) + "; goto X_exit;");
            }
            else if (b.cond)
            {
                line("if (t" + hex4(b.branchPc) + ")");
                line("{");
                emitEdge(b, b.taken);
                line("}");
                emitEdge(b, b.fall);
            }
            else if (b.uncond)
                emitEdge(b, b.taken);
            else
                emitEdge(b, b.fall);
            body += "    }\n";
            ++stats[1];
            stats[0] += static_cast<uint32_t>(n);
        }

        std::string spillCode() const
        {
            std::string s;
            for (int r : vfUsed)
                s += "B::stvf(vu, " + std::to_string(r) + ", v" + std::to_string(r) + "); ";
            if (accUsed)
                s += "B::stacc(vu, acc); ";
            for (int r : viUsed)
                s += "B::vi(vu, " + std::to_string(r) + ") = i" + std::to_string(r) + "; ";
            s += "B::q(vu) = q; B::i(vu) = iv; B::workingClip(vu) = clw;";
            return s;
        }
        std::string reloadCode(int keepVf) const
        {
            std::string s;
            for (int r : vfUsed)
                if (r != keepVf)
                    s += "v" + std::to_string(r) + " = B::ldvf(vu, " + std::to_string(r) + "); ";
            if (accUsed)
                s += "acc = B::ldacc(vu); ";
            for (int r : viUsed)
                s += "i" + std::to_string(r) + " = B::vi(vu, " + std::to_string(r) + "); ";
            s += "q = B::q(vu); qn = B::n1(q); iv = B::i(vu); in_ = B::n1(iv); clw = B::workingClip(vu);";
            return s;
        }

        std::string generate()
        {
            buildBlocks();
            macLiveness();
            for (const Block &b : blocks)
                emitBlock(b);
            // Spill/reload placeholders (the register sets are only known now).
            for (size_t at = body.find("/*SPILL*/"); at != std::string::npos; at = body.find("/*SPILL*/", at))
                body.replace(at, 9, spillCode());
            for (size_t at = body.find("/*RELOAD "); at != std::string::npos; at = body.find("/*RELOAD ", at))
            {
                const size_t end = body.find("*/", at);
                const int keep = std::atoi(body.c_str() + at + 9);
                body.replace(at, end + 2 - at, reloadCode(keep));
            }
            const uint32_t A = src.address, len = src.end - src.address;
            std::string out;
            char line[256];
            std::snprintf(line, sizeof(line),
                          "// VU1 microcode 0x%04X-0x%04X: %u blocks, %u pairs, MAC queued by %u of %u FMAC ops.\n"
                          "namespace %s\n{\n    using B = VU1Block;\n\n    bool run(VU1Interpreter &vu, VU1Interpreter::FastRun &r)\n    {\n",
                          A, src.end, stats[1], stats[0], stats[2], stats[3], name.c_str());
            out += line;
            out += "        const uint32_t pc0 = B::pc(vu);\n        switch (pc0)\n        {\n";
            for (uint32_t L : labels)
                out += "        case 0x" + hex4(L) + "u:\n";
            out += "            break;\n        default:\n            return true;\n        }\n";
            out += "        if (!B::enterable(vu, r))\n            return true;\n";
            out += "        uint8_t *const d = r.vuData;\n        const uint64_t be = r.budgetEnd;\n";
            out += "        uint64_t c = B::cycle(vu), xc = c;\n";
            for (int v : vfUsed)
                out += "        __m128 v" + std::to_string(v) + " = B::ldvf(vu, " + std::to_string(v) + ");\n";
            out += std::string("        __m128 acc = ") + (accUsed ? "B::ldacc(vu);\n" : "_mm_setzero_ps();\n");
            for (int v : viUsed)
                out += "        int32_t i" + std::to_string(v) + " = B::vi(vu, " + std::to_string(v) + ");\n";
            out += "        float q = B::q(vu), qn = B::n1(q), iv = B::i(vu), in_ = B::n1(iv);\n";
            out += "        uint32_t clw = B::workingClip(vu);\n";
            for (int k = 1; k <= 3; ++k)
            {
                const std::string h = "h" + std::to_string(k);
                out += "        const B::Hazard e" + std::to_string(k) + " = B::ringEntry(vu, " + std::to_string(k) + "u);\n";
                out += "        uint64_t " + h + "l = e" + std::to_string(k) + ".vfLo, " + h + "h = e" + std::to_string(k) + ".vfHi, " + h +
                       "v = e" + std::to_string(k) + ".vfReady, " + h + "i = e" + std::to_string(k) + ".viReady;\n";
                out += "        uint32_t " + h + "m = e" + std::to_string(k) + ".viMask;\n";
            }
            out += "        bool bbV;\n        uint32_t bbR;\n        int32_t bbX;\n        B::loadBranchBackup(vu, bbV, bbR, bbX);\n";
            out += "        uint32_t npc = pc0;\n        (void)d; (void)qn; (void)in_;\n";
            out += "        switch (pc0)\n        {\n";
            for (uint32_t L : labels)
                out += "        case 0x" + hex4(L) + "u: goto L_" + hex4(L) + ";\n";
            out += "        default: goto X_exit;\n        }\n";
            out += body;
            out += "    X_exit:\n";
            out += "        if (B::xgkActive(vu))\n            B::xgkCatchUp(vu, xc, c);\n";
            for (int v : vfWritten)
                out += "        B::stvf(vu, " + std::to_string(v) + ", v" + std::to_string(v) + ");\n";
            if (accWritten)
                out += "        B::stacc(vu, acc);\n";
            for (int v : viWritten)
                out += "        B::vi(vu, " + std::to_string(v) + ") = i" + std::to_string(v) + ";\n";
            if (qUsed)
                out += "        B::q(vu) = q;\n";
            if (iWritten)
                out += "        B::i(vu) = iv;\n";
            if (clipUsed)
                out += "        B::workingClip(vu) = clw;\n";
            out += "        B::storeRing(vu, B::Hazard{h1l, h1h, h1v, h1i, h1m}, B::Hazard{h2l, h2h, h2v, h2i, h2m}, B::Hazard{h3l, h3h, h3v, h3i, h3m});\n";
            out += "        B::storeBranchBackup(vu, bbV, bbR, bbX);\n";
            out += "        B::cycle(vu) = c;\n        B::pc(vu) = npc;\n        r.sequentialRun = 0u;\n";
            out += "        return !B::stopped(vu);\n    }\n\n";
            out += "    const uint8_t kBytes[" + std::to_string(len) + "] = {";
            for (uint32_t k = 0; k < len; ++k)
            {
                if (k % 32u == 0u)
                    out += "\n        ";
                std::snprintf(line, sizeof(line), "0x%02X,", src.image[A + k]);
                out += line;
            }
            std::snprintf(line, sizeof(line),
                          "\n    };\n    const VU1Interpreter::AotChunk kChunk[1] = {{0x%04Xu, kBytes, &run, %uu}};\n"
                          "    const bool kRegistered = (VU1Interpreter::registerAotChunks(kChunk, 1), true);\n}\n\n",
                          A, len);
            out += line;
            return out;
        }

        static float vu1fastNormalize(float value)
        {
            uint32_t bits;
            std::memcpy(&bits, &value, 4);
            const uint32_t exponent = bits & 0x7F800000u;
            if (exponent == 0u)
                bits &= 0x80000000u;
            else if (exponent == 0x7F800000u)
                bits = (bits & 0x80000000u) | 0x7F7FFFFFu;
            std::memcpy(&value, &bits, 4);
            return value;
        }
    };

    // vu1_replay --aot-gen <outDir> <input>...   inputs: snapshot dirs (vu1_*_before.bin), microcode
    //                                             dirs (vu1code_*.bin raw 16 KiB images, entries.txt)
    // vu1_replay --aot-gen-fuzz <outDir> <N>      the code of (STATUS-free) fuzz programs 0..N-1 (tests)
    int aotGenerate(int argc, char **argv)
    {
        const bool fuzzMode = std::strcmp(argv[1], "--aot-gen-fuzz") == 0;
        if (argc < 4)
        {
            std::fprintf(stderr, "usage: vu1_replay --aot-gen <outDir> <input dir>... | --aot-gen-fuzz <outDir> <N>\n");
            return 2;
        }
        const std::filesystem::path outDir = argv[2];
        std::map<std::tuple<uint32_t, uint32_t, uint64_t>, UnitSource> units;
        std::vector<std::pair<std::vector<uint8_t>, std::set<uint32_t>>> images;
        std::set<uint32_t> entries;
        if (fuzzMode)
        {
            const int count = std::atoi(argv[3]);
            for (int i = 0; i < count; ++i)
            {
                Snapshot before, after;
                int32_t pairCount = 0;
                const uint32_t start = buildFuzzProgram(i, before, after, pairCount, true);
                images.push_back({before.code, {start}});
            }
        }
        else
        {
            for (int a = 3; a < argc; ++a)
            {
                for (const auto &entry : std::filesystem::directory_iterator(argv[a]))
                {
                    const std::string name = entry.path().filename().string();
                    if (name.rfind("vu1code_", 0) == 0 && entry.file_size() == kCodeSize)
                    {
                        std::ifstream f(entry.path(), std::ios::binary);
                        std::vector<uint8_t> image(kCodeSize);
                        f.read(reinterpret_cast<char *>(image.data()), kCodeSize);
                        images.push_back({image, {}});
                    }
                    else if (name == "entries.txt")
                    {
                        std::ifstream f(entry.path());
                        std::string text;
                        while (std::getline(f, text))
                        {
                            const size_t at = text.find("pc=");
                            if (at != std::string::npos)
                                entries.insert(static_cast<uint32_t>(std::strtoul(text.c_str() + at + 3, nullptr, 16)));
                        }
                    }
                    else if (name.size() > 11 && name.compare(name.size() - 11, 11, "_before.bin") == 0)
                    {
                        Snapshot snapshot;
                        if (loadSnapshot(entry.path(), snapshot))
                            images.push_back({snapshot.code, {snapshot.startPC}});
                    }
                }
            }
        }
        for (auto &[image, starts] : images)
        {
            std::set<uint32_t> e = entries;
            e.insert(starts.begin(), starts.end());
            collectUnits(image, e, units);
        }
        std::filesystem::create_directories(outDir);
        // Several units per file (fewer, larger translation units for the fuzz set).
        const size_t perFile = fuzzMode ? 24u : 1u;
        std::map<std::string, std::string> files;
        size_t index = 0, pairs = 0, blocks = 0;
        std::string current;
        std::string currentName;
        const auto flush = [&]()
        {
            if (!current.empty())
                files[currentName] = "// Generated by vu1_replay --aot-gen (NOTES item 44). Do not edit.\n#include \"ps2_vu1_block.h\"\n\n" + current;
            current.clear();
        };
        for (const auto &[key, unit] : units)
        {
            char nm[64];
            std::snprintf(nm, sizeof(nm), "u%04x_%04x_%016llx", std::get<0>(key), std::get<1>(key),
                          static_cast<unsigned long long>(std::get<2>(key)));
            const std::vector<GPair> P = analyse(unit.image.data());
            UnitGen gen(P, unit, nm);
            current += gen.generate();
            pairs += gen.stats[0];
            blocks += gen.stats[1];
            if (index % perFile == 0u)
            {
                char fn[96];
                if (fuzzMode)
                    std::snprintf(fn, sizeof(fn), "vu1aot_fuzz_%03zu.cpp", index / perFile);
                else
                    std::snprintf(fn, sizeof(fn), "vu1aot_%s.cpp", nm + 1);
                currentName = fn;
            }
            if (++index % perFile == 0u)
                flush();
        }
        flush();
        size_t changed = 0;
        for (const auto &[fname, text] : files)
        {
            const std::filesystem::path path = outDir / fname;
            std::string existing;
            {
                std::ifstream f(path, std::ios::binary);
                if (f)
                    existing.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
            }
            if (existing != text)
            {
                std::ofstream f(path, std::ios::binary);
                f << text;
                ++changed;
            }
        }
        size_t removed = 0;
        for (const auto &entry : std::filesystem::directory_iterator(outDir))
        {
            const std::string fname = entry.path().filename().string();
            if (fname.rfind("vu1aot_", 0) == 0 && files.count(fname) == 0)
            {
                std::filesystem::remove(entry.path());
                ++removed;
            }
        }
        std::printf("aot: %zu unit(s), %zu blocks, %zu pairs in %zu file(s) in %s (%zu written, %zu removed)\n", units.size(), blocks,
                    pairs, files.size(), outDir.string().c_str(), changed, removed);
        return 0;
    }
}

int main(int argc, char **argv)
{
    if (argc >= 2 && (std::strcmp(argv[1], "--aot-gen") == 0 || std::strcmp(argv[1], "--aot-gen-fuzz") == 0))
        return aotGenerate(argc, argv);
    if (argc >= 2 && std::strcmp(argv[1], "--aot-count") == 0)
    {
        std::printf("aot: %zu compiled chunk(s) linked\n", VU1Interpreter::aotChunkCount());
        return 0;
    }
    if (argc < 2)
    {
        std::fprintf(stderr, "usage: vu1_replay <snapshot dir> [--bench N] [--fast]\n");
        return 2;
    }
    const std::filesystem::path dir = argv[1];
#if defined(_WIN32)
    // Lets MSSAGA_SAMPLE (src/mssaga_sampler.cpp, linked in) profile this thread.
    SetThreadDescription(GetCurrentThread(), L"GameThread");
#endif
    int bench = 0;
    int fuzzIterations = 0;
    bool benchFast = false;
    bool statusFree = false;
    for (int i = 2; i < argc; ++i)
    {
        if (std::strcmp(argv[i], "--bench") == 0 && i + 1 < argc)
            bench = std::atoi(argv[++i]);
        else if (std::strcmp(argv[i], "--fast") == 0)
            benchFast = true;
        else if (std::strcmp(argv[i], "--fuzz") == 0 && i + 1 < argc)
            fuzzIterations = std::atoi(argv[++i]);
        else if (std::strcmp(argv[i], "--nostatus") == 0)
            statusFree = true;
    }

    PS2Memory memory;
    if (!memory.initialize())
    {
        std::fprintf(stderr, "memory init failed\n");
        return 1;
    }
    GS gs;
    gs.init(memory.getGSVRAM(), static_cast<uint32_t>(PS2_GS_VRAM_SIZE), &memory.gs());
    memory.setGifPacketCallback([](const uint8_t *data, uint32_t size)
                                {
                                    if (g_capture)
                                    {
                                        g_capture->insert(g_capture->end(), data, data + size);
                                        ++*g_captureCount;
                                    } });

    {
        const char *aotEnv = std::getenv("PS2X_VU1_AOT");
        g_aotCompare = aotEnv != nullptr && aotEnv[0] == '1' && VU1Interpreter::aotChunkCount() != 0u;
        if (g_aotCompare)
            std::printf("compiled microcode: %zu chunk(s) linked, compared without STATUS\n", VU1Interpreter::aotChunkCount());
    }
    if (fuzzIterations > 0)
        return fuzz(fuzzIterations, gs, memory, statusFree) == 0 ? 0 : 1;

    int programs = 0, failures = 0, coreMismatches = 0;
    uint64_t totalPackets = 0;
    double totalSeconds = 0.0;
    uint64_t totalCycles = 0;
    for (int index = 0;; ++index)
    {
        char name[64];
        std::snprintf(name, sizeof(name), "vu1_%03d_before.bin", index);
        Snapshot before, after;
        if (!loadSnapshot(dir / name, before))
            break;
        std::snprintf(name, sizeof(name), "vu1_%03d_after.bin", index);
        if (!loadSnapshot(dir / name, after))
            break;
        ++programs;

        // Run from the memory object's VU1 code buffer (with PS2Memory passed in) so the interpreter
        // uses its decoded-instruction cache exactly as in the game.
        uint8_t *vuCode = memory.getVU1Code();
        if (std::memcmp(vuCode, before.code.data(), kCodeSize) != 0)
        {
            std::memcpy(vuCode, before.code.data(), kCodeSize);
            memory.markVU1CodeModified();
        }
        const RunResult ref = runOnce(false, before, after, vuCode, gs, memory);
        const RunResult fast = runOnce(true, before, after, vuCode, gs, memory);
        totalPackets += ref.packetCount;
        std::string report;
        const int diffs = compare(after, ref.state, ref.data, report);
        int coreDiffs = compareCores(ref, fast, report);
        if (g_aotCompare)
        {
            const RunResult aot = runOnce(true, before, after, vuCode, gs, memory, true);
            coreDiffs += compareCores(ref, aot, report, false, "compiled");
        }
        std::printf("program %03d pc=%04x cycles=%llu packets=%u %s%s\n", index, before.startPC,
                    static_cast<unsigned long long>(ref.state.cycles), ref.packetCount,
                    diffs == 0 ? "MATCH" : "DIFF", coreDiffs == 0 ? " fast=SAME" : " fast=DIFFERENT");
        if (diffs != 0)
            ++failures;
        if (coreDiffs != 0)
            ++coreMismatches;
        if (!report.empty())
            std::printf("%s", report.c_str());

        if (bench > 0)
        {
            std::vector<uint8_t> data = before.data;
            const auto t0 = std::chrono::steady_clock::now();
            uint64_t runCycles = 0;
            static VU1Interpreter v(VU1Interpreter::Unit::VU1); // reused, like the runtime's m_vu1 (keeps its decode cache)
            static const bool s_init = (v.setFastCore(benchFast), true);
            (void)s_init;
            for (int rep = 0; rep < bench; ++rep)
            {
                v.state() = before.state;
                std::memcpy(data.data(), before.data.data(), kDataSize);
                v.execute(vuCode, kCodeSize, data.data(), kDataSize, gs, &memory,
                          before.startPC, after.state.top, after.state.itop, 65536);
                static uint64_t s_lastCycle = 0; // the reused interpreter's cycle counter keeps running
                runCycles += v.state().cycles - s_lastCycle;
                s_lastCycle = v.state().cycles;
            }
            totalSeconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            totalCycles += runCycles;
        }
    }
    std::printf("%d program(s), %d mismatch(es) vs recorded, %d fast-core mismatch(es), %llu PATH1 packets\n",
                programs, failures, coreMismatches, static_cast<unsigned long long>(totalPackets));
    if (bench > 0 && totalSeconds > 0.0)
        std::printf("bench (%s core): %.2f M VU cycles/s (%llu cycles in %.3f s)\n", benchFast ? "fast" : "reference",
                    totalCycles / totalSeconds / 1e6, static_cast<unsigned long long>(totalCycles), totalSeconds);
    return failures == 0 && coreMismatches == 0 ? 0 : 1;
}
