#pragma once
// Shared types between the recompiled overlay libraries and the MS Saga runtime glue.
#include <cstddef>
#include <cstdint>

struct R5900Context;
class PS2Runtime;

namespace ps2ovl {
using Function = void (*)(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
struct FunctionEntry {
    uint32_t address;
    Function function;
};
}

namespace mssaga {
using OverlayAccessor = const ps2ovl::FunctionEntry *(*)(std::size_t *count);

struct OverlayInfo {
    const char *module;     // short name: title, fmap, sub, ...
    const char *snrName;    // string at SNR1 header +0x14, e.g. "PS2_EE_Release_SCEA/TITLE_DLL.elf"
    uint32_t base;          // guest address the overlay was relocated and recompiled for
    uint32_t size;          // SNR1 header +0x2C
    OverlayAccessor functions;
};
}
