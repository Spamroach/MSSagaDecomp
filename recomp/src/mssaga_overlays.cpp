// MS Saga: A New Dawn (SLUS-212.70): swaps recompiled SNR1 overlay code in and out of the runtime's
// function table when the game's SN DLL loader loads or unloads a module.
//
// The game's own loader still runs unchanged on the guest side (decompress into dll_buf, relocate in
// place, link imports, call __do_global_ctors), so overlay *data* is the real relocated data. Only the
// code is replaced: before snDllLoaded runs, the module is identified by its SNR1 name string
// (header +0x14) and load address, and the matching precompiled function table is registered, so the
// init call inside snDllLoaded already lands in recompiled code.
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "game_overrides.h"
#include <ps2_recompiled_functions.h>

#include "overlay_index.generated.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace
{
    constexpr uint32_t kSnDllLoaded = 0x00132318u;
    constexpr uint32_t kSnDllUnload = 0x001323F0u;
    constexpr uint32_t kSnDllMove = 0x001324E0u;

    struct Resident
    {
        const mssaga::OverlayInfo *info;
        uint32_t base;
        std::vector<uint32_t> slots;
    };
    std::vector<Resident> g_resident;

    std::string readGuestString(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t addr, size_t max = 96)
    {
        std::string s;
        for (size_t i = 0; i < max; ++i)
        {
            const char c = static_cast<char>(READ8(addr + static_cast<uint32_t>(i)));
            if (c == '\0')
                break;
            s.push_back(c);
        }
        return s;
    }

    void unregister(PS2Runtime *runtime, Resident &r)
    {
        for (uint32_t a : r.slots)
            runtime->replaceFunction(a, nullptr);
        std::printf("[mssaga-ovl] unloaded %s @0x%08x (%zu slots cleared)\n", r.info->module, r.base, r.slots.size());
    }

    // Unregister whatever overlaps [base, base+size) so stale code from a previous module never runs.
    void evictOverlapping(PS2Runtime *runtime, uint32_t base, uint32_t size)
    {
        for (auto it = g_resident.begin(); it != g_resident.end();)
        {
            const uint32_t b = it->base, e = it->base + it->info->size;
            if (b < base + size && base < e)
            {
                unregister(runtime, *it);
                it = g_resident.erase(it);
            }
            else
                ++it;
        }
    }

    const mssaga::OverlayInfo *findOverlay(const std::string &snrName, uint32_t base, bool &nameKnown)
    {
        nameKnown = false;
        for (const auto &o : mssaga::kOverlays)
        {
            if (snrName != o.snrName)
                continue;
            nameKnown = true;
            if (o.base == base)
                return &o;
        }
        return nullptr;
    }

    void hook_snDllLoaded(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t module = getRegU32(ctx, 4); // a0 = SNR1 header in guest RAM, not yet relocated
        const uint32_t nameField = READ32(module + 0x14u);
        const uint32_t size = READ32(module + 0x2Cu);
        // Before relocation the field is module-relative; tolerate an already-absolute pointer too.
        const uint32_t nameAddr = (nameField >= module) ? nameField : module + nameField;
        const std::string name = readGuestString(rdram, ctx, runtime, nameAddr);

        bool nameKnown = false;
        const mssaga::OverlayInfo *info = findOverlay(name, module, nameKnown);
        evictOverlapping(runtime, module, size);
        if (info)
        {
            std::size_t count = 0;
            const ps2ovl::FunctionEntry *entries = info->functions(&count);
            Resident r{info, module, {}};
            r.slots.reserve(count);
            for (std::size_t i = 0; i < count; ++i)
            {
                if (runtime->replaceFunction(entries[i].address, entries[i].function))
                    r.slots.push_back(entries[i].address);
            }
            std::printf("[mssaga-ovl] loading %s (%s) @0x%08x size=0x%x: registered %zu/%zu slots\n",
                        info->module, name.c_str(), module, size, r.slots.size(), count);
            g_resident.push_back(std::move(r));
        }
        else
        {
            std::fprintf(stderr,
                         "[mssaga-ovl] ERROR: no recompiled code for module \"%s\" at 0x%08x (size 0x%x)%s\n",
                         name.c_str(), module, size,
                         nameKnown ? " - module is known but was compiled for a different base; "
                                     "update tools/build_overlays.py and rerun tools/recomp_overlays.py"
                                   : " - unknown module");
        }

        // A guest call can yield to the EE scheduler partway through and resume later through the
        // function table (mid-function entries map to the original). Only a real return leaves
        // ctx->pc == $ra; otherwise skip the post-call bookkeeping.
        const uint32_t returnPc = getRegU32(ctx, 31);
        snDllLoaded_0x132318(rdram, ctx, runtime);
        if (ctx->pc != returnPc)
            return;

        const uint32_t result = getRegU32(ctx, 2); // v0: 0 = success
        if (result != 0u)
        {
            std::fprintf(stderr, "[mssaga-ovl] snDllLoaded(0x%08x) failed with %u\n", module, result);
            evictOverlapping(runtime, module, size);
        }
    }

    void hook_snDllUnload(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t module = getRegU32(ctx, 4);
        const uint32_t returnPc = getRegU32(ctx, 31);
        // Unload may still run module code (destructors), so unregister only after it really returns.
        // If it yields instead, the next load at this address evicts the stale slots anyway.
        snDllUnload_0x1323f0(rdram, ctx, runtime);
        if (ctx->pc != returnPc)
            return;
        for (auto it = g_resident.begin(); it != g_resident.end(); ++it)
        {
            if (it->base == module)
            {
                unregister(runtime, *it);
                g_resident.erase(it);
                break;
            }
        }
    }

    void hook_snDllMove(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        // Not used by this game's loader (SYS_DLLMain only calls snDllLoaded). Moving a module would
        // invalidate its recompiled code, so make it loud if it ever happens.
        std::fprintf(stderr, "[mssaga-ovl] WARNING: snDllMove(dst=0x%08x, src=0x%08x) - recompiled code does not follow moved modules\n",
                     getRegU32(ctx, 4), getRegU32(ctx, 5));
        snDllMove_0x1324e0(rdram, ctx, runtime);
    }

    void applyMsSagaOverlays(PS2Runtime &runtime)
    {
        const bool ok = runtime.replaceFunction(kSnDllLoaded, &hook_snDllLoaded) &&
                        runtime.replaceFunction(kSnDllUnload, &hook_snDllUnload) &&
                        runtime.replaceFunction(kSnDllMove, &hook_snDllMove);
        std::printf("[mssaga-ovl] overlay hooks %s (%zu recompiled overlays available)\n",
                    ok ? "installed" : "FAILED", std::size(mssaga::kOverlays));
    }
}

PS2_REGISTER_GAME_OVERRIDE("MS Saga: A New Dawn overlays", "SLUS_212.70", 0x00100008u, 0u, &applyMsSagaOverlays)
