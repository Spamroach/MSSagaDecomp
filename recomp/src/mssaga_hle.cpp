// MS Saga: A New Dawn (SLUS-212.70): small HLE bindings for SDK functions the runtime does not
// handle by name.
#include "ps2_runtime.h"
#include "ps2_stubs.h"
#include "ps2_runtime_macros.h"
#include "game_overrides.h"
#include <ps2_recompiled_functions.h>

#include <cstdio>
#include <cstdlib>

namespace
{
    constexpr uint32_t kSceCdLayerSearchFile = 0x0013AEA8u;

    // int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer)
    // CRI's DVCI file layer locates AFSLIST0.AFS through this. The real code issues a CDVDFSV RPC
    // the emulated IOP never answers (boot hung at 0x13AF60). The disc is single-layer, so the layer
    // argument is irrelevant: forward to the runtime's sceCdSearchFile (same a0/a1).
    void hle_sceCdLayerSearchFile(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t layer = getRegU32(ctx, 6);
        if (layer != 0u)
            std::fprintf(stderr, "[mssaga-hle] sceCdLayerSearchFile: layer %u requested, using layer 0\n", layer);
        ctx->pc = getRegU32(ctx, 31);
        ps2_stubs::sceCdSearchFile(rdram, ctx, runtime);
    }

    // ---- Movies (Sofdec) ----------------------------------------------------------------------------
    // The runtime cannot play Sofdec movies yet (MPEG via the IPU): a started movie never shows a
    // picture and never reaches "finished", and title_dll waits on it forever after the player is
    // named (black screen; only pressing Start skipped it). Until movie playback works, skip movies:
    // MOVIE_PlayStart returns a sentinel handle without touching the player, MOVIE_GetStat reports
    // 3 (finished) for it and MOVIE_Stop ignores it - exactly what the game sees at the end of a
    // movie. Set MSSAGA_PLAY_MOVIES=1 to call the real player instead.
    constexpr uint32_t kMoviePlayStart = 0x001283F8u;
    constexpr uint32_t kMovieGetStat = 0x00128E78u;
    constexpr uint32_t kMovieStop = 0x00128DC8u;
    constexpr uint32_t kSkippedMovieHandle = 0xEEu;
    constexpr uint32_t kMovieStatFinished = 3u;

    void returnTo(R5900Context *ctx, uint32_t v0)
    {
        SET_GPR_U32(ctx, 2, v0);
        ctx->pc = getRegU32(ctx, 31);
    }

    void hle_MOVIE_PlayStart(uint8_t *, R5900Context *ctx, PS2Runtime *)
    {
        // a0 = AFS file index of the .sfd (e.g. 0x6499 = gto_op.sfd)
        std::printf("[mssaga-hle] skipping movie (AFS #%u); set MSSAGA_PLAY_MOVIES=1 to play it\n", getRegU32(ctx, 4));
        std::fflush(stdout);
        returnTo(ctx, kSkippedMovieHandle);
    }

    void hle_MOVIE_GetStat(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if ((getRegU32(ctx, 4) & 0xFFu) == kSkippedMovieHandle)
            return returnTo(ctx, kMovieStatFinished);
        MOVIE_GetStat_0x128e78(rdram, ctx, runtime);
    }

    void hle_MOVIE_Stop(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if ((getRegU32(ctx, 4) & 0xFFu) == kSkippedMovieHandle)
            return returnTo(ctx, 0u);
        MOVIE_Stop_0x128dc8(rdram, ctx, runtime);
    }

    void applyMsSagaHle(PS2Runtime &runtime)
    {
        const bool ok = runtime.replaceFunction(kSceCdLayerSearchFile, &hle_sceCdLayerSearchFile);
        std::printf("[mssaga-hle] sceCdLayerSearchFile -> sceCdSearchFile %s\n", ok ? "bound" : "FAILED");
        const char *playMovies = std::getenv("MSSAGA_PLAY_MOVIES");
        if (!(playMovies && playMovies[0] == '1'))
        {
            const bool movieOk = runtime.replaceFunction(kMoviePlayStart, &hle_MOVIE_PlayStart) &&
                                 runtime.replaceFunction(kMovieGetStat, &hle_MOVIE_GetStat) &&
                                 runtime.replaceFunction(kMovieStop, &hle_MOVIE_Stop);
            std::printf("[mssaga-hle] movie skipping %s (Sofdec playback not supported yet)\n", movieOk ? "on" : "FAILED");
        }
    }
}

PS2_REGISTER_GAME_OVERRIDE("MS Saga: A New Dawn HLE", "SLUS_212.70", 0x00100008u, 0u, &applyMsSagaHle)
