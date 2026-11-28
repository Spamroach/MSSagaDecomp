// MS Saga: A New Dawn (SLUS-212.70): unattended test mode. Nothing here is active unless its
// environment variable is set.
//
// MSSAGA_INPUT  - scripted pad presses, injected into scePadRead (port 0) so no window focus is needed.
//                 Comma-separated "seconds:button[:frames]" (seconds since start, frames held,
//                 default 10). Buttons: start select up down left right cross circle square triangle
//                 l1 r1 l2 r2. Example: MSSAGA_INPUT=75:start,80:start,85:cross,90:start
// MSSAGA_FRAMES - directory; every MSSAGA_FRAMES_EVERY seconds (default 3) the frame the runtime is
//                 presenting is written there as frame_<seconds>s.png.
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "game_overrides.h"
#include "ps2_host_backend.h"
#include <ps2_recompiled_functions.h>
#include <ps2_recompiled_stubs.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

extern unsigned char *g_mssagaRdramBase; // mssaga_sampler.cpp
extern unsigned char *g_mssagaSprBase;

namespace
{
    using Clock = std::chrono::steady_clock;
    const Clock::time_point g_start = Clock::now();

    double secondsSinceStart() { return std::chrono::duration<double>(Clock::now() - g_start).count(); }

    struct Press
    {
        double at;
        int byteIndex; // 2 or 3 in the pad data
        uint8_t mask;  // active-low bit
        int frames;
        int done = 0;
        bool announced = false;
    };
    std::vector<Press> g_presses;

    bool buttonBits(const std::string &name, int &byteIndex, uint8_t &mask)
    {
        struct B { const char *n; int b; uint8_t m; };
        static const B table[] = {
            {"select", 2, 0x01}, {"start", 2, 0x08}, {"up", 2, 0x10}, {"right", 2, 0x20}, {"down", 2, 0x40},
            {"left", 2, 0x80}, {"l2", 3, 0x01}, {"r2", 3, 0x02}, {"l1", 3, 0x04}, {"r1", 3, 0x08},
            {"triangle", 3, 0x10}, {"circle", 3, 0x20}, {"cross", 3, 0x40}, {"square", 3, 0x80}};
        for (const B &e : table)
            if (name == e.n)
            {
                byteIndex = e.b;
                mask = e.m;
                return true;
            }
        return false;
    }

    void parseInputScript(const char *spec)
    {
        std::string s(spec);
        size_t pos = 0;
        while (pos <= s.size())
        {
            size_t comma = s.find(',', pos);
            std::string item = s.substr(pos, comma == std::string::npos ? std::string::npos : comma - pos);
            pos = comma == std::string::npos ? s.size() + 1 : comma + 1;
            if (item.empty())
                continue;
            const size_t c1 = item.find(':');
            const size_t c2 = c1 == std::string::npos ? std::string::npos : item.find(':', c1 + 1);
            if (c1 == std::string::npos)
                continue;
            Press p{};
            p.at = std::atof(item.substr(0, c1).c_str());
            const std::string button = item.substr(c1 + 1, c2 == std::string::npos ? std::string::npos : c2 - c1 - 1);
            p.frames = c2 == std::string::npos ? 10 : std::atoi(item.substr(c2 + 1).c_str());
            if (!buttonBits(button, p.byteIndex, p.mask))
            {
                std::fprintf(stderr, "[mssaga-test] unknown button '%s' in MSSAGA_INPUT\n", button.c_str());
                continue;
            }
            g_presses.push_back(p);
        }
        std::printf("[mssaga-test] %zu scripted pad presses\n", g_presses.size());
    }

    // scePadRead(port, slot, data): after the runtime fills data (keyboard/gamepad), clear the bits of
    // any scripted press that is due. Buttons are active-low in bytes 2 and 3.
    void hook_scePadRead(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const int port = static_cast<int>(getRegU32(ctx, 4));
        const uint32_t data = getRegU32(ctx, 6);
        scePadRead_0x132f70(rdram, ctx, runtime);
        if (port != 0 || g_presses.empty())
            return;
        const double now = secondsSinceStart();
        for (Press &p : g_presses)
        {
            if (now < p.at || p.done >= p.frames)
                continue;
            if (!p.announced)
            {
                std::printf("[mssaga-test] t=%.1fs pressing (byte %d mask 0x%02x) for %d reads\n", now, p.byteIndex, p.mask, p.frames);
                std::fflush(stdout);
                p.announced = true;
            }
            const uint32_t addr = data + static_cast<uint32_t>(p.byteIndex);
            WRITE8(addr, static_cast<uint8_t>(READ8(addr) & ~p.mask));
            ++p.done;
        }
    }

    void startFrameDumper(PS2Runtime &runtime, const std::string &dir, int everySeconds)
    {
        PS2Runtime *rt = &runtime;
        std::thread([rt, dir, everySeconds]()
                    {
                        std::vector<uint8_t> pixels;
                        for (int t = everySeconds;; t += everySeconds)
                        {
                            std::this_thread::sleep_until(g_start + std::chrono::seconds(t));
                            uint32_t w = 0, h = 0;
                            if (!rt->gs().copyLatchedHostPresentationFrame(pixels, w, h) || w == 0 || h == 0 ||
                                pixels.size() < static_cast<size_t>(w) * h * 4u)
                                continue;
                            Image img{};
                            img.data = pixels.data();
                            img.width = static_cast<int>(w);
                            img.height = static_cast<int>(h);
                            img.mipmaps = 1;
                            img.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
                            // Present frames carry PS2 alpha; force opaque for viewing.
                            for (size_t i = 3; i < static_cast<size_t>(w) * h * 4u; i += 4)
                                pixels[i] = 0xFF;
                            const std::string path = dir + "/frame_" + std::to_string(t) + "s.png";
                            ExportImage(img, path.c_str());
                        }
                    })
            .detach();
        std::printf("[mssaga-test] dumping frames to %s every %d s\n", dir.c_str(), everySeconds);
    }

    // MSSAGA_FRAMES_BURST=secs:count - at <secs>, save the next <count> distinct presented frames
    // (back to back) as burst_<n>.png into MSSAGA_FRAMES, for frame-to-frame comparisons.
    void startBurst(PS2Runtime &runtime, const std::string &dir, double at, int count)
    {
        PS2Runtime *rt = &runtime;
        std::thread([rt, dir, at, count]()
                    {
                        std::this_thread::sleep_until(g_start + std::chrono::milliseconds(static_cast<int64_t>(at * 1000.0)));
                        std::vector<uint8_t> pixels, last;
                        int saved = 0;
                        while (saved < count)
                        {
                            uint32_t w = 0, h = 0, displayFbp = 0, sourceFbp = 0;
                            if (rt->gs().copyLatchedHostPresentationFrame(pixels, w, h, &displayFbp, &sourceFbp) && w && h &&
                                pixels != last)
                            {
                                last = pixels;
                                for (size_t i = 3; i < pixels.size(); i += 4)
                                    pixels[i] = 0xFF;
                                Image img{pixels.data(), static_cast<int>(w), static_cast<int>(h), 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
                                const std::string path = dir + "/burst_" + std::to_string(saved) + "_fbp" + std::to_string(displayFbp) + ".png";
                                ExportImage(img, path.c_str());
                                ++saved;
                            }
                            std::this_thread::sleep_for(std::chrono::milliseconds(2));
                        }
                        std::printf("[mssaga-test] burst: saved %d frames\n", saved);
                        std::fflush(stdout);
                    })
            .detach();
    }

    void applyMsSagaAutotest(PS2Runtime &runtime)
    {
        g_mssagaRdramBase = runtime.memory().getRDRAM();
        g_mssagaSprBase = runtime.memory().getScratchpad();
        if (const char *burst = std::getenv("MSSAGA_FRAMES_BURST"))
        {
            const char *frames = std::getenv("MSSAGA_FRAMES");
            const char *colon = std::strchr(burst, ':');
            if (frames && colon)
                startBurst(runtime, frames, std::atof(burst), std::atoi(colon + 1));
        }
        if (const char *input = std::getenv("MSSAGA_INPUT"))
        {
            parseInputScript(input);
            runtime.replaceFunction(0x00132F70u, &hook_scePadRead);
        }
        if (const char *frames = std::getenv("MSSAGA_FRAMES"))
        {
            const char *every = std::getenv("MSSAGA_FRAMES_EVERY");
            startFrameDumper(runtime, frames, every ? std::max(1, std::atoi(every)) : 3);
        }
        std::fflush(stdout);
    }
}

PS2_REGISTER_GAME_OVERRIDE("MS Saga: A New Dawn test mode", "SLUS_212.70", 0x00100008u, 0u, &applyMsSagaAutotest)
