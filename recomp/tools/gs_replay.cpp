// Offline GS rasteriser replay (NOTES item 39).
//
// Replays a stream recorded in game with PS2X_GS_RECORD=<file>:<startSec>:<frames> (every
// GSCpuBackend call between presentations, plus the VRAM image and backend state at the start and
// the VRAM image at the end) through a fresh GSCpuBackend, then checks that the result is identical
// to what the game produced: every presented frame (hash), every local->host read-back (hash) and
// the final 4 MiB of VRAM byte for byte.
//
// Usage: gs_replay <file> [--bench N] [--hires-compare]
//   PS2X_GS_THREADS=1 rasterises on the calling thread only (for MSSAGA_SAMPLE profiles).
//   PS2X_UPSCALE=N: presentations come from the high-resolution surfaces; the check then compares
//   the native presentation (GSCpuBackend::PresentNative) with the recording and prints a hash of
//   every high-resolution frame. --hires-compare also replays unbatched (PS2X_GS_BATCH=0) and
//   requires identical high-resolution frames, surfaces and VRAM.
// Exit code: 0 when everything matches.

#include "runtime/gs/gs_cpu_backend.h"
#include "runtime/gs/gs_record_format.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <map>
#include <string>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace
{
    struct Record
    {
        uint32_t kind = 0;
        const uint8_t *data = nullptr;
        uint32_t size = 0;
    };

    struct Stream
    {
        std::vector<uint8_t> bytes;
        std::vector<Record> records;
        const uint8_t *beginState = nullptr;
        uint32_t beginStateSize = 0;
        const uint8_t *beginVram = nullptr;
        uint32_t vramSize = 0;
        const uint8_t *endVram = nullptr;
        uint64_t submits = 0, presents = 0, uploads = 0, uploadBytes = 0, transfers = 0;
    };

    bool parseStream(Stream &stream);

    bool loadStream(const char *path, Stream &stream)
    {
        std::ifstream file(path, std::ios::binary);
        if (!file)
            return false;
        stream.bytes.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
        return parseStream(stream);
    }

    bool parseStream(Stream &stream)
    {
        stream.records.clear();
        const uint8_t *p = stream.bytes.data();
        const uint8_t *end = p + stream.bytes.size();
        uint32_t header[2]{};
        if (end - p < 8)
            return false;
        std::memcpy(header, p, 8);
        p += 8;
        if (header[0] != GSRecord::kMagic || header[1] != GSRecord::kVersion)
            return false;
        while (end - p >= 8)
        {
            Record record;
            std::memcpy(&record.kind, p, 4);
            std::memcpy(&record.size, p + 4, 4);
            p += 8;
            if (static_cast<size_t>(end - p) < record.size)
                return false;
            record.data = p;
            p += record.size;
            switch (record.kind)
            {
            case GSRecord::Begin:
                std::memcpy(&stream.beginStateSize, record.data, 4);
                stream.beginState = record.data + 4;
                stream.beginVram = stream.beginState + stream.beginStateSize;
                stream.vramSize = record.size - 4u - stream.beginStateSize;
                continue;
            case GSRecord::End:
                stream.endVram = record.data;
                continue;
            case GSRecord::Submit: ++stream.submits; break;
            case GSRecord::Present: ++stream.presents; break;
            case GSRecord::UploadImage: ++stream.uploads; stream.uploadBytes += record.size; break;
            case GSRecord::BeginTransfer: ++stream.transfers; break;
            default: break;
            }
            stream.records.push_back(record);
        }
        return stream.beginVram != nullptr && stream.endVram != nullptr;
    }

    template <typename T>
    T readAt(const uint8_t *&p)
    {
        T value;
        std::memcpy(&value, p, sizeof(T));
        p += sizeof(T);
        return value;
    }

    // High-resolution results of a replay (PS2X_UPSCALE > 1).
    struct HiresResult
    {
        std::vector<uint64_t> frames; // hash of every presented high-resolution frame (with its size)
        uint64_t surfaces = 0;        // GSCpuBackend::HashHiresSurfaces at the end
    };

    // Replays the stream into vram; returns the number of mismatches (frames, read-backs, final VRAM).
    int replay(const Stream &stream, std::vector<uint8_t> &vram, bool report, HiresResult *hires = nullptr)
    {
        vram.assign(stream.beginVram, stream.beginVram + stream.vramSize);
        GSCpuBackend backend;
        backend.Initialize(vram.data(), static_cast<uint32_t>(vram.size()));
        backend.LoadReplayState(stream.beginState, stream.beginStateSize);

        int mismatches = 0;
        uint32_t presentIndex = 0;
        std::vector<uint8_t> scratch;
        for (const Record &record : stream.records)
        {
            const uint8_t *p = record.data;
            switch (record.kind)
            {
            case GSRecord::Submit:
            {
                GSPrimitiveBatch batch;
                std::memcpy(&batch, p, sizeof(batch));
                backend.Submit(batch);
                break;
            }
            case GSRecord::LoadClut:
            {
                const GSTex0Reg tex0 = readAt<GSTex0Reg>(p);
                const GSTexClutReg texclut = readAt<GSTexClutReg>(p);
                backend.LoadClut(tex0, texclut);
                break;
            }
            case GSRecord::BeginTransfer:
                backend.BeginTransfer(readAt<GSTransferCommand>(p));
                break;
            case GSRecord::UploadImage:
                backend.UploadImage(record.data, record.size);
                break;
            case GSRecord::TextureFlush:
                backend.TextureFlush();
                break;
            case GSRecord::Clear:
            {
                const GSContext context = readAt<GSContext>(p);
                const uint32_t rgba = readAt<uint32_t>(p);
                backend.ClearFramebuffer(context, rgba);
                break;
            }
            case GSRecord::WriteVram:
            {
                uint32_t a[6];
                std::memcpy(a, p, sizeof(a));
                backend.WriteVram(a[0], a[1], a[2], a[3], a[4], a[5]);
                break;
            }
            case GSRecord::ConsumeL2H:
            {
                const uint32_t maxBytes = readAt<uint32_t>(p);
                const uint32_t expected = readAt<uint32_t>(p);
                const uint64_t expectedHash = readAt<uint64_t>(p);
                scratch.resize(maxBytes);
                const uint32_t got = backend.ConsumeLocalToHostBytes(scratch.data(), maxBytes);
                if (got != expected || GSRecord::fnv1a(scratch.data(), got) != expectedHash)
                {
                    ++mismatches;
                    if (report)
                        std::printf("local->host read-back differs (%u vs %u bytes)\n", got, expected);
                }
                break;
            }
            case GSRecord::Reset:
                backend.Reset();
                break;
            case GSRecord::Present:
            {
                const GSPresentationRequest request = readAt<GSPresentationRequest>(p);
                const uint32_t width = readAt<uint32_t>(p);
                const uint32_t height = readAt<uint32_t>(p);
                const uint32_t displayFbp = readAt<uint32_t>(p);
                const uint32_t sourceFbp = readAt<uint32_t>(p);
                const uint8_t usedPreferred = readAt<uint8_t>(p);
                const uint64_t hash = readAt<uint64_t>(p);
                const PresentationFrame frame = backend.Present(request);
                const uint32_t scale = static_cast<uint32_t>(backend.UpscaleFactor());
                if (scale > 1u && frame.width == width * scale && frame.height == height * scale)
                {
                    // Upscaled frame: hash it, and check the native presentation instead (only
                    // when reporting, so --bench times what the game does).
                    if (hires)
                    {
                        uint64_t h = GSRecord::fnv1a(frame.pixels.data(), frame.pixels.size());
                        h ^= (static_cast<uint64_t>(frame.width) << 32) ^ frame.height;
                        hires->frames.push_back(h);
                    }
                    if (!report)
                    {
                        ++presentIndex;
                        break;
                    }
                    const PresentationFrame native = backend.PresentNative(request);
                    const bool same = native.width == width && native.height == height &&
                                      GSRecord::fnv1a(native.pixels.data(), native.pixels.size()) == hash;
                    if (!same)
                    {
                        ++mismatches;
                        std::printf("presentation %u differs (native %ux%u)\n", presentIndex, native.width, native.height);
                    }
                    ++presentIndex;
                    break;
                }
                if (hires && scale > 1u)
                    hires->frames.push_back(0u); // presented at native resolution
                const bool same = frame.width == width && frame.height == height && frame.displayFbp == displayFbp &&
                                  frame.sourceFbp == sourceFbp && (frame.usedPreferred ? 1u : 0u) == usedPreferred &&
                                  GSRecord::fnv1a(frame.pixels.data(), frame.pixels.size()) == hash;
                if (!same)
                {
                    ++mismatches;
                    if (report)
                        std::printf("presentation %u differs (%ux%u)\n", presentIndex, frame.width, frame.height);
                }
                ++presentIndex;
                break;
            }
            default:
                break;
            }
        }

        // The recorded End image was taken after a presentation (which flushes queued draws); the
        // fuzz streams end on arbitrary draws, so flush explicitly.
        backend.Flush();
        if (hires)
            hires->surfaces = backend.HashHiresSurfaces();
        size_t differingBytes = 0, first = vram.size();
        for (size_t i = 0; i < vram.size(); ++i)
        {
            if (vram[i] != stream.endVram[i])
            {
                if (differingBytes == 0)
                    first = i;
                ++differingBytes;
            }
        }
        if (differingBytes != 0)
        {
            ++mismatches;
            if (report)
                std::printf("final VRAM differs in %zu bytes (first at 0x%zx)\n", differingBytes, first);
        }
        return mismatches;
    }
}

namespace
{
    // Random GS streams that stress the batched band rasteriser: frame, Z and texture buffers drawn
    // from a few overlapping page bases (render-to-texture, aliasing buffers of different formats),
    // CLUT reloads between draws, texture flushes, all primitive types, large and small. Each stream
    // runs serially (PS2X_GS_BATCH=0) and batched; the final VRAM must be identical.
    class GsFuzzer
    {
    public:
        explicit GsFuzzer(uint32_t seed, bool texflushAlways = true)
            : m_state(seed * 2654435761u + 0x9E3779B9u), m_texflushAlways(texflushAlways) {}

        void build(Stream &stream)
        {
            std::vector<uint8_t> &out = stream.bytes;
            out.clear();
            put32(out, GSRecord::kMagic);
            put32(out, GSRecord::kVersion);

            // Begin: empty backend state (zero CLUT, idle transfer) + random VRAM.
            std::vector<uint8_t> state;
            {
                GSCpuBackend backend;
                std::vector<uint8_t> dummy(4u << 20);
                backend.Initialize(dummy.data(), static_cast<uint32_t>(dummy.size()));
                backend.SaveReplayState(state);
            }
            const uint32_t vramSize = 4u << 20;
            put32(out, GSRecord::Begin);
            put32(out, 4u + static_cast<uint32_t>(state.size()) + vramSize);
            put32(out, static_cast<uint32_t>(state.size()));
            out.insert(out.end(), state.begin(), state.end());
            const size_t vramAt = out.size();
            out.resize(out.size() + vramSize);
            for (uint32_t i = 0; i < vramSize; i += 4)
            {
                const uint32_t v = next();
                std::memcpy(out.data() + vramAt + i, &v, 4);
            }

            const uint32_t draws = 40u + next() % 200u;
            for (uint32_t d = 0; d < draws; ++d)
            {
                const uint32_t roll = next() % 100u;
                if (roll < 6u)
                {
                    GSTex0Reg tex0 = randomTex0();
                    tex0.cld = static_cast<uint8_t>(1u + next() % 5u);
                    GSTexClutReg texclut{static_cast<uint8_t>(1u + next() % 4u), static_cast<uint8_t>(next() % 4u),
                                         static_cast<uint16_t>(next() % 64u)};
                    record(out, GSRecord::LoadClut, &tex0, sizeof(tex0), &texclut, sizeof(texclut));
                    continue;
                }
                if (roll < 9u)
                {
                    record(out, GSRecord::TextureFlush, nullptr, 0u);
                    continue;
                }
                GSPrimitiveBatch batch = randomBatch();
                record(out, GSRecord::Submit, &batch, sizeof(batch));
                // Games TEXFLUSH before sampling what they drew; without it the serial rasteriser's
                // one-page texture cache may return stale texels (not reproduced by batching).
                if (m_texflushAlways)
                    record(out, GSRecord::TextureFlush, nullptr, 0u);
            }
            // End: placeholder (the fuzzer compares the two runs with each other).
            put32(out, GSRecord::End);
            put32(out, vramSize);
            out.insert(out.end(), out.begin() + static_cast<std::ptrdiff_t>(vramAt),
                       out.begin() + static_cast<std::ptrdiff_t>(vramAt + vramSize));
            parseStream(stream);
        }

    private:
        uint32_t m_state;
        bool m_texflushAlways;
        uint32_t next()
        {
            m_state ^= m_state << 13;
            m_state ^= m_state >> 17;
            m_state ^= m_state << 5;
            return m_state;
        }
        float frand(float lo, float hi) { return lo + (hi - lo) * static_cast<float>(next() % 65536u) / 65535.0f; }
        static void put32(std::vector<uint8_t> &out, uint32_t v)
        {
            const uint8_t *p = reinterpret_cast<const uint8_t *>(&v);
            out.insert(out.end(), p, p + 4);
        }
        static void record(std::vector<uint8_t> &out, uint32_t kind, const void *a, size_t an, const void *b = nullptr, size_t bn = 0)
        {
            put32(out, kind);
            put32(out, static_cast<uint32_t>(an + bn));
            if (an)
                out.insert(out.end(), static_cast<const uint8_t *>(a), static_cast<const uint8_t *>(a) + an);
            if (bn)
                out.insert(out.end(), static_cast<const uint8_t *>(b), static_cast<const uint8_t *>(b) + bn);
        }

        uint32_t pageBase() { static const uint32_t bases[] = {0u, 20u, 40u, 70u, 100u, 150u}; return bases[next() % 6u]; }

        GSTex0Reg randomTex0()
        {
            static const uint8_t psms[] = {GS_PSM_CT32, GS_PSM_CT16, GS_PSM_T8, GS_PSM_T4, GS_PSM_CT24, GS_PSM_T8H};
            GSTex0Reg t{};
            t.tbp0 = pageBase() * 32u + ((next() % 4u) == 0u ? (next() % 32u) : 0u);
            t.tbw = static_cast<uint8_t>(2u + next() % 9u);
            t.psm = psms[next() % 6u];
            t.tw = static_cast<uint8_t>(4u + next() % 5u);
            t.th = static_cast<uint8_t>(4u + next() % 5u);
            t.tcc = static_cast<uint8_t>(next() % 2u);
            t.tfx = static_cast<uint8_t>(next() % 4u);
            t.cbp = pageBase() * 32u + next() % 32u;
            t.cpsm = (next() % 2u) ? GS_PSM_CT32 : GS_PSM_CT16;
            t.csm = static_cast<uint8_t>(next() % 4u == 0u ? 1u : 0u);
            t.csa = static_cast<uint8_t>(next() % 32u);
            t.cld = 0;
            return t;
        }

        GSPrimitiveBatch randomBatch()
        {
            static const uint8_t framePsms[] = {GS_PSM_CT32, GS_PSM_CT32, GS_PSM_CT24, GS_PSM_CT16, GS_PSM_CT16S};
            static const uint8_t zPsms[] = {GS_PSM_Z32, GS_PSM_Z24, GS_PSM_Z16, GS_PSM_Z16S};
            static const GSPrimType types[] = {GS_PRIM_TRIANGLE, GS_PRIM_TRISTRIP, GS_PRIM_TRIANGLE, GS_PRIM_SPRITE,
                                               GS_PRIM_SPRITE, GS_PRIM_LINE, GS_PRIM_POINT, GS_PRIM_TRIFAN};
            GSPrimitiveBatch b{};
            GSDrawState &st = b.state;
            st.prim.type = types[next() % 8u];
            st.prim.iip = next() % 2u;
            st.prim.tme = next() % 3u != 0u;
            st.prim.fge = next() % 4u == 0u;
            st.prim.abe = next() % 2u;
            st.prim.fst = next() % 3u == 0u;
            GSContext &c = st.context;
            c.frame.fbp = pageBase();
            c.frame.fbw = 4u + next() % 7u;
            c.frame.psm = framePsms[next() % 5u];
            c.frame.fbmsk = next() % 6u == 0u ? next() : 0u;
            c.zbuf.zbp = pageBase();
            c.zbuf.psm = zPsms[next() % 4u];
            c.zbuf.zmask = next() % 4u == 0u;
            c.scissor.x0 = static_cast<uint16_t>(next() % 64u);
            c.scissor.y0 = static_cast<uint16_t>(next() % 64u);
            c.scissor.x1 = static_cast<uint16_t>(c.scissor.x0 + 64u + next() % 576u);
            c.scissor.y1 = static_cast<uint16_t>(c.scissor.y0 + 64u + next() % 384u);
            c.xyoffset.ofx = static_cast<uint16_t>((next() % 4u) * 16u * 16u);
            c.xyoffset.ofy = static_cast<uint16_t>((next() % 4u) * 16u * 16u);
            c.tex0 = randomTex0();
            c.tex1 = static_cast<uint64_t>(next() % 2u) |                  // LCM
                     (static_cast<uint64_t>(next() % 8u == 0u ? 1u + next() % 2u : 0u) << 2) | // MXL
                     (static_cast<uint64_t>(next() % 2u) << 5) |          // MMAG
                     (static_cast<uint64_t>(next() % 6u) << 6) |          // MMIN
                     (static_cast<uint64_t>(next() % 4u) << 19) |         // L
                     (static_cast<uint64_t>(next() % 4096u) << 32);       // K
            c.miptbp1 = (static_cast<uint64_t>(pageBase() * 32u) | (4ull << 14)) * 0x0000010000100001ull & 0x3FFFFFFFFFFFFull;
            c.clamp = static_cast<uint64_t>(next() % 4u) | (static_cast<uint64_t>(next() % 4u) << 2) |
                      (static_cast<uint64_t>(next() % 64u) << 4) | (static_cast<uint64_t>(64u + next() % 256u) << 14) |
                      (static_cast<uint64_t>(next() % 64u) << 24) | (static_cast<uint64_t>(64u + next() % 256u) << 34);
            c.alpha = static_cast<uint64_t>(next() % 256u) | (static_cast<uint64_t>(next() % 256u) << 32);
            c.test = static_cast<uint64_t>(next() % 2u) | (static_cast<uint64_t>(next() % 8u) << 1) |
                     (static_cast<uint64_t>(next() % 256u) << 4) | (static_cast<uint64_t>(next() % 4u) << 12) |
                     (static_cast<uint64_t>(next() % 4u == 0u) << 14) | (static_cast<uint64_t>(next() % 2u) << 15) |
                     (1ull << 16) | (static_cast<uint64_t>(next() % 4u) << 17);
            c.fba = next() % 4u == 0u;
            st.texa = GSTexaReg{static_cast<uint8_t>(next() % 256u), next() % 2u != 0u, static_cast<uint8_t>(next() % 256u)};
            st.pabe = next() % 4u == 0u;
            st.fogR = static_cast<uint8_t>(next());
            st.fogG = static_cast<uint8_t>(next());
            st.fogB = static_cast<uint8_t>(next());
            st.textureWidth = static_cast<uint16_t>(1u << c.tex0.tw);
            st.textureHeight = static_cast<uint16_t>(1u << c.tex0.th);

            const bool big = next() % 4u == 0u;
            const float cx = frand(0.0f, 640.0f) + c.xyoffset.ofx / 16.0f;
            const float cy = frand(0.0f, 448.0f) + c.xyoffset.ofy / 16.0f;
            const float radius = big ? frand(60.0f, 400.0f) : frand(1.0f, 40.0f);
            b.vertexCount = st.prim.type == GS_PRIM_POINT ? 1u : (st.prim.type == GS_PRIM_SPRITE || st.prim.type == GS_PRIM_LINE) ? 2u : 3u;
            for (uint32_t v = 0; v < b.vertexCount; ++v)
            {
                GSVertex &vx = b.vertices[v];
                vx.x = std::floor((cx + frand(-radius, radius)) * 16.0f) / 16.0f;
                vx.y = std::floor((cy + frand(-radius, radius)) * 16.0f) / 16.0f;
                vx.z = static_cast<double>(next() % 0x1000000u);
                vx.r = static_cast<uint8_t>(next());
                vx.g = static_cast<uint8_t>(next());
                vx.b = static_cast<uint8_t>(next());
                vx.a = static_cast<uint8_t>(next());
                vx.q = frand(0.25f, 2.0f);
                vx.s = frand(-0.5f, 1.5f) * vx.q;
                vx.t = frand(-0.5f, 1.5f) * vx.q;
                vx.u = static_cast<uint16_t>(next() % 8192u);
                vx.v = static_cast<uint16_t>(next() % 8192u);
                vx.fog = static_cast<uint8_t>(next());
            }
            return b;
        }
    };

    int runFuzz(int iterations)
    {
        int failures = 0, serialUnstable = 0;
        uint64_t prims = 0;
        std::vector<uint8_t> serial, serial2, batched;
        HiresResult serialHires, serialHires2, batchedHires;
        // GS_FUZZ_START=k runs streams k .. k+N-1 (shards of one long run in parallel processes).
        const int start = std::getenv("GS_FUZZ_START") ? std::atoi(std::getenv("GS_FUZZ_START")) : 0;
        for (int i = start; i < start + iterations; ++i)
        {
            Stream stream;
            GsFuzzer(0x6500u + static_cast<uint32_t>(i)).build(stream);
            prims += stream.submits;
            // Rows of one primitive are not split across threads on either side, so the unbatched
            // result is deterministic; the batched run's bands are the only parallelism.
            _putenv_s("PS2X_GS_THREADS", "1");
            _putenv_s("PS2X_GS_BATCH", "0");
            serialHires = {};
            serialHires2 = {};
            batchedHires = {};
            replay(stream, serial, false, &serialHires);
            replay(stream, serial2, false, &serialHires2);
            if (serial != serial2 || serialHires.surfaces != serialHires2.surfaces)
            {
                // The unbatched rasteriser itself is not deterministic here (a large primitive that
                // samples its own render target, rows split across threads): nothing to compare.
                ++serialUnstable;
                continue;
            }
            _putenv_s("PS2X_GS_BATCH", "2");
            replay(stream, batched, false, &batchedHires);
            if (serialHires.surfaces != batchedHires.surfaces)
            {
                std::printf("fuzz %d: batched high-resolution surfaces differ from serial\n", i);
                if (++failures >= 5)
                    break;
                continue;
            }
            if (std::getenv("GS_FUZZ_BATCH_TWICE"))
            {
                std::vector<uint8_t> batched2;
                replay(stream, batched2, false);
                if (batched2 != batched)
                    std::printf("fuzz %d: batched run not deterministic (serial %s)\n", i,
                                serial == batched ? "matched first run" : "differs");
            }
            if (serial != batched)
            {
                size_t diff = 0;
                for (size_t k = 0; k < serial.size(); ++k)
                    diff += serial[k] != batched[k];
                std::printf("fuzz %d: batched VRAM differs from serial in %zu bytes\n", i, diff);
                if (++failures >= 5)
                    break;
            }
        }
        _putenv_s("PS2X_GS_BATCH", "");
        _putenv_s("PS2X_GS_THREADS", "");
        const char *upscale = std::getenv("PS2X_UPSCALE");
        std::printf("gs fuzz: %d stream(s), %llu primitives, %d mismatch(es), %d serially non-deterministic (skipped)%s%s\n",
                    iterations, static_cast<unsigned long long>(prims), failures, serialUnstable,
                    upscale ? ", high-resolution surfaces compared at PS2X_UPSCALE=" : "", upscale ? upscale : "");
        return failures;
    }
}

namespace
{
    void describeBatch(const char *tag, const GSPrimitiveBatch &b)
    {
        const GSDrawState &st = b.state;
        const GSContext &c = st.context;
        std::printf("%s prim=%d tme=%d fst=%d abe=%d | frame fbp=%u fbw=%u psm=%u | z zbp=%u psm=%u ztst=%d zmsk=%d | tex tbp0=%u tbw=%u psm=%u tw=%u th=%u mxl=%d clamp=%d/%d | scissor %u-%u,%u-%u ofs %u,%u\n",
                    tag, static_cast<int>(st.prim.type), st.prim.tme, st.prim.fst, st.prim.abe,
                    c.frame.fbp, c.frame.fbw, c.frame.psm, c.zbuf.zbp, c.zbuf.psm, static_cast<int>((c.test >> 17) & 3u), c.zbuf.zmask,
                    c.tex0.tbp0, c.tex0.tbw, c.tex0.psm, c.tex0.tw, c.tex0.th, static_cast<int>((c.tex1 >> 2) & 7u),
                    static_cast<int>(c.clamp & 3u), static_cast<int>((c.clamp >> 2) & 3u),
                    c.scissor.x0, c.scissor.x1, c.scissor.y0, c.scissor.y1, c.xyoffset.ofx >> 4, c.xyoffset.ofy >> 4);
        for (uint32_t v = 0; v < b.vertexCount; ++v)
            std::printf("    v%u %.2f,%.2f\n", v, b.vertices[v].x, b.vertices[v].y);
    }

    // Shortest prefix of fuzz stream <index> where batched and serial VRAM differ.
    int debugFuzz(int index)
    {
        Stream full;
        GsFuzzer(0x6500u + static_cast<uint32_t>(index)).build(full);
        auto differs = [&](size_t count)
        {
            Stream prefix = full;
            prefix.records.resize(count);
            std::vector<uint8_t> a, b;
            HiresResult ha, hb;
            _putenv_s("PS2X_GS_THREADS", "1");
            _putenv_s("PS2X_GS_BATCH", "0");
            replay(prefix, a, false, &ha);
            _putenv_s("PS2X_GS_BATCH", "2");
            replay(prefix, b, false, &hb);
            return a != b || ha.surfaces != hb.surfaces;
        };
        size_t lo = 0, hi = full.records.size();
        if (!differs(hi))
        {
            std::printf("fuzz %d: no difference\n", index);
            return 0;
        }
        while (lo + 1 < hi)
        {
            const size_t mid = (lo + hi) / 2;
            if (differs(mid))
                hi = mid;
            else
                lo = mid;
        }
        std::printf("fuzz %d: first difference after record %zu of %zu\n", index, hi, full.records.size());
        // Greedy reduction: drop every record whose removal keeps the difference.
        full.records.resize(hi);
        for (size_t k = full.records.size(); k-- > 0;)
        {
            Stream trial = full;
            trial.records.erase(trial.records.begin() + static_cast<std::ptrdiff_t>(k));
            auto differsFull = [&](Stream &s)
            {
                std::vector<uint8_t> a, b;
                HiresResult ha, hb;
                _putenv_s("PS2X_GS_BATCH", "0");
                replay(s, a, false, &ha);
                _putenv_s("PS2X_GS_BATCH", "2");
                replay(s, b, false, &hb);
                return a != b || ha.surfaces != hb.surfaces;
            };
            if (differsFull(trial))
                full = trial;
        }
        hi = full.records.size();
        std::printf("reduced to %zu record(s):\n", hi);
        // Print the submits since the last record that cannot be batched over, newest last.
        size_t from = hi;
        int shown = 0;
        while (from > 0 && shown < 12)
        {
            --from;
            if (full.records[from].kind == GSRecord::Submit)
                ++shown;
        }
        for (size_t k = from; k < hi; ++k)
        {
            const Record &r = full.records[k];
            if (r.kind == GSRecord::Submit)
            {
                GSPrimitiveBatch b;
                std::memcpy(&b, r.data, sizeof(b));
                char tag[32];
                std::snprintf(tag, sizeof(tag), "[%zu]%s", k, k + 1 == hi ? " LAST" : "");
                describeBatch(tag, b);
            }
            else if (r.kind == GSRecord::LoadClut)
            {
                GSTex0Reg t;
                std::memcpy(&t, r.data, sizeof(t));
                std::printf("[%zu] LoadClut cbp=%u cpsm=%u csm=%u cld=%u psm=%u\n", k, t.cbp, t.cpsm, t.csm, t.cld, t.psm);
            }
            else
                std::printf("[%zu] kind %u\n", k, r.kind);
        }
        _putenv_s("PS2X_GS_BATCH", "");
        return 1;
    }
}

int main(int argc, char **argv)
{
    for (int i = 1; i + 1 < argc; ++i)
    {
        if (std::strcmp(argv[i], "--fuzz") == 0)
            return runFuzz(std::atoi(argv[i + 1])) == 0 ? 0 : 1;
        if (std::strcmp(argv[i], "--fuzz-debug") == 0)
            return debugFuzz(std::atoi(argv[i + 1]));
    }

#ifdef _WIN32
    // Lets MSSAGA_SAMPLE (src/mssaga_sampler.cpp, linked in) profile this thread.
    SetThreadDescription(GetCurrentThread(), L"GameThread");
#endif
    if (argc < 2)
    {
        std::printf("usage: gs_replay <file> [--bench N]\n");
        return 2;
    }
    int bench = 0;
    for (int i = 2; i < argc; ++i)
        if (std::strcmp(argv[i], "--bench") == 0 && i + 1 < argc)
            bench = std::atoi(argv[++i]);

    Stream stream;
    if (!loadStream(argv[1], stream))
    {
        std::printf("cannot read %s\n", argv[1]);
        return 2;
    }
    std::printf("%s: %llu submits, %llu presentations, %llu uploads (%llu bytes), %llu transfers\n", argv[1],
                static_cast<unsigned long long>(stream.submits), static_cast<unsigned long long>(stream.presents),
                static_cast<unsigned long long>(stream.uploads), static_cast<unsigned long long>(stream.uploadBytes),
                static_cast<unsigned long long>(stream.transfers));

    for (int i = 2; i < argc; ++i)
    {
        if (std::strcmp(argv[i], "--stats") != 0)
            continue;
        // Draw modes weighted by bounding-box area (a rough pixel count).
        std::map<std::string, std::pair<uint64_t, uint64_t>> modes;
        uint64_t totalArea = 0;
        for (const Record &record : stream.records)
        {
            if (record.kind != GSRecord::Submit)
                continue;
            GSPrimitiveBatch b;
            std::memcpy(&b, record.data, sizeof(b));
            const GSDrawState &st = b.state;
            float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
            for (uint32_t v = 0; v < b.vertexCount && v < 3u; ++v)
            {
                x0 = std::min(x0, b.vertices[v].x); x1 = std::max(x1, b.vertices[v].x);
                y0 = std::min(y0, b.vertices[v].y); y1 = std::max(y1, b.vertices[v].y);
            }
            const uint64_t area = static_cast<uint64_t>(std::max(0.0f, x1 - x0 + 1.0f) * std::max(0.0f, y1 - y0 + 1.0f));
            const uint64_t tex1 = st.context.tex1;
            char key[256];
            std::snprintf(key, sizeof(key),
                          "prim=%d tme=%d fst=%d iip=%d abe=%d fge=%d tpsm=0x%x cpsm=%d tfx=%d lcm=%d mxl=%d mmag=%d mmin=%d clamp=%d/%d fpsm=0x%x zpsm=0x%x ztst=%d atst=%d zmsk=%d fbmsk=%d",
                          static_cast<int>(st.prim.type), st.prim.tme, st.prim.fst, st.prim.iip, st.prim.abe, st.prim.fge,
                          st.context.tex0.psm, st.context.tex0.cpsm, st.context.tex0.tfx,
                          static_cast<int>(tex1 & 1u), static_cast<int>((tex1 >> 2) & 7u), static_cast<int>((tex1 >> 5) & 1u),
                          static_cast<int>((tex1 >> 6) & 7u), static_cast<int>(st.context.clamp & 3u),
                          static_cast<int>((st.context.clamp >> 2) & 3u), st.context.frame.psm, st.context.zbuf.psm,
                          static_cast<int>((st.context.test >> 17) & 3u), static_cast<int>(st.context.test & 1u),
                          st.context.zbuf.zmask ? 1 : 0, st.context.frame.fbmsk != 0u ? 1 : 0);
            if (std::getenv("GS_STATS_BUFFERS"))
                std::snprintf(key, sizeof(key), "fbp=%u fbw=%u fpsm=0x%x zbp=%u zpsm=0x%x ztst=%d scissor=%u-%u,%u-%u tme=%d tbp0=%u tbw=%u tpsm=0x%x tw=%u th=%u",
                              st.context.frame.fbp, st.context.frame.fbw, st.context.frame.psm, st.context.zbuf.zbp, st.context.zbuf.psm,
                              static_cast<int>((st.context.test >> 17) & 3u), st.context.scissor.x0, st.context.scissor.x1,
                              st.context.scissor.y0, st.context.scissor.y1, st.prim.tme, st.context.tex0.tbp0, st.context.tex0.tbw,
                              st.context.tex0.psm, st.context.tex0.tw, st.context.tex0.th);
            auto &entry = modes[key];
            ++entry.first;
            entry.second += area;
            totalArea += area;
        }
        std::vector<std::pair<uint64_t, std::string>> sorted;
        for (const auto &[key, value] : modes)
            sorted.emplace_back(value.second, key + "  prims=" + std::to_string(value.first));
        std::sort(sorted.rbegin(), sorted.rend());
        for (size_t i2 = 0; i2 < sorted.size() && i2 < 15u; ++i2)
            std::printf("%5.1f%% %s\n", 100.0 * static_cast<double>(sorted[i2].first) / static_cast<double>(std::max<uint64_t>(totalArea, 1u)),
                        sorted[i2].second.c_str());
    }

    std::vector<uint8_t> vram;
    HiresResult hires;
    int mismatches = replay(stream, vram, true, &hires);
    std::printf("check: %s (%d mismatch(es))\n", mismatches == 0 ? "MATCH" : "DIFFERS", mismatches);
    if (!hires.frames.empty())
    {
        std::printf("high-resolution frames (PS2X_UPSCALE=%s):", std::getenv("PS2X_UPSCALE"));
        for (const uint64_t h : hires.frames)
            std::printf(" %016llx", static_cast<unsigned long long>(h));
        std::printf("\nhigh-resolution surfaces: %016llx\n", static_cast<unsigned long long>(hires.surfaces));
    }
    bool hiresCompare = false;
    for (int i = 2; i < argc; ++i)
        hiresCompare = hiresCompare || std::strcmp(argv[i], "--hires-compare") == 0;
    if (hiresCompare)
    {
        const char *batchEnv = std::getenv("PS2X_GS_BATCH");
        const std::string savedBatch = batchEnv ? batchEnv : "";
        _putenv_s("PS2X_GS_BATCH", "0");
        std::vector<uint8_t> unbatchedVram;
        HiresResult unbatched;
        replay(stream, unbatchedVram, false, &unbatched);
        _putenv_s("PS2X_GS_BATCH", savedBatch.c_str());
        size_t differing = 0;
        for (size_t i = 0; i < hires.frames.size() && i < unbatched.frames.size(); ++i)
            differing += hires.frames[i] != unbatched.frames[i];
        const bool same = hires.frames.size() == unbatched.frames.size() && differing == 0 &&
                          hires.surfaces == unbatched.surfaces && vram == unbatchedVram;
        std::printf("hires-compare vs PS2X_GS_BATCH=0: %s (%zu of %zu frame(s) differ, surfaces %s, VRAM %s)\n",
                    same ? "MATCH" : "DIFFERS", differing, hires.frames.size(),
                    hires.surfaces == unbatched.surfaces ? "same" : "differ", vram == unbatchedVram ? "same" : "differs");
        if (!same)
            ++mismatches;
    }

    if (bench > 0)
    {
        double best = 1e30, total = 0.0;
        for (int i = 0; i < bench; ++i)
        {
            const auto t0 = std::chrono::steady_clock::now();
            replay(stream, vram, false);
            const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            best = std::min(best, s);
            total += s;
        }
        std::printf("bench: %d run(s), best %.1f ms, mean %.1f ms per replay (%.1f ms per presentation)\n", bench,
                    best * 1e3, total / bench * 1e3, total / bench * 1e3 / std::max<uint64_t>(stream.presents, 1u));
    }
    return mismatches == 0 ? 0 : 1;
}
