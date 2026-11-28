// MS Saga: A New Dawn (SLUS-212.70): present complete frames only.
//
// The runtime normally latches the display buffer whenever the host window refreshes. That is not
// synchronised with the game, so it sometimes caught the buffer while the next frame was being drawn
// into it (title screen: background drawn, bright overlay pass not yet) - a visible flicker. The game
// (RenderWare) calls sceGsPutDispEnv once per finished frame to show the buffer it just completed, so
// latch exactly there instead. MSSAGA_LATCH=host restores the runtime's own timing.
#include "ps2_runtime.h"
#include "game_overrides.h"
#include <ps2_recompiled_stubs.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <string>

extern std::atomic<bool> g_ps2xLatchOnDisplayFlip; // defined in ps2xRuntime/src/lib/ps2_runtime.cpp

namespace
{
    constexpr uint32_t kSceGsPutDispEnv = 0x0025B6A0u;

    void hook_sceGsPutDispEnv(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        sceGsPutDispEnv_0x25b6a0(rdram, ctx, runtime); // runtime stub: applies PMODE/DISPFB/DISPLAY...
        runtime->gs().latchHostPresentationFrame();    // the newly displayed buffer is complete now
    }

    void applyMsSagaPresent(PS2Runtime &runtime)
    {
        const char *mode = std::getenv("MSSAGA_LATCH");
        if (mode && std::string(mode) == "host")
            return;
        if (runtime.replaceFunction(kSceGsPutDispEnv, &hook_sceGsPutDispEnv))
        {
            g_ps2xLatchOnDisplayFlip.store(true, std::memory_order_release);
            std::printf("[mssaga-present] latching frames on display flips (sceGsPutDispEnv)\n");
        }
    }
}

PS2_REGISTER_GAME_OVERRIDE("MS Saga: A New Dawn presentation", "SLUS_212.70", 0x00100008u, 0u, &applyMsSagaPresent)
