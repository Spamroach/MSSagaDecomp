#include "title.h"
#include "assets.h"
#include "name_entry.h"
#include "opening.h"
#include "field.h"
#include <optional>
#include <SDL3/SDL.h>
#include <algorithm>
#include <array>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace {
using s32 = int;
struct B3d2DDrawPrim {
    int unk8, unkC, unkD, unkE, unkF, unk28, unk2A, unk2C, unk2E, unk30, unk32, unk34;
    float unk38, unk3C, x, y, unk48;
    struct { int r, g, b, a; } color;
};
struct TitleWork { int step = 10, unkC = 0, unk10 = 0; };
struct TitleBlinkWork { int alpha = 0x60, dir = 0; };
struct Task { TitleBlinkWork* state; };

void check(bool ok) {
    if (!ok) throw std::runtime_error(SDL_GetError());
}

// Only the visible properties of title-overlay primitives cross into SDL.
struct Title {
    Title(SDL_Renderer* r, std::filesystem::path source, std::filesystem::path overrides)
        : renderer(r), archive(std::move(source)), mods(std::move(overrides)) {}
    std::array<B3d2DDrawPrim, 14> pictures{};
    SDL_Renderer* renderer;
    std::filesystem::path archive, mods;
    std::optional<NameEntry> name;
    TitleWork state;
    TitleBlinkWork blink;
    Task blink_task{&blink};
    uint16_t sys_padTrig[1]{}, sys_padRepeat[1]{};
    int fade = 255, fade_delta = -15;

    B3d2DDrawPrim* B3D_Get2DDrawPrim(int id) { return &pictures.at(id - 0x5E5); }
    void B3D_Link2DDrawPrim(int) {} // All title pictures live in the fixed display list.
    void func_0052C950(int id, int show) {
        auto& flags = B3D_Get2DDrawPrim(id)->unk8;
        flags = (flags & ~1) | show;
    }
    void func_0052CA50(int fade_in) {
        fade = fade_in ? 255 : 0;
        fade_delta = fade_in ? -15 : 15;
    }
    int func_0052CBF8() const { return fade_delta == 0; }
    void SNDDRV_StartSound(int) {} // Sound bank playback is outside the title renderer.
    // Save loading still has a returnable boundary.
    void SL_StartGameDataLoad() {}
    void SL_GameDataLoadPadOn() {}
    void INPUTCHARANAME_Start(int) {
        if (name) name->reset();
        else name.emplace(renderer,archive,mods);
    }

#include "title_recovered.inl"

    void show_prompt() {
        state = {};
        setup_pictures();
        for (int id = 0x5E8; id <= 0x5EA; ++id) func_0052C950(id, 1);
        func_0052CA50(1);
    }
    bool handoff() const { return state.step == 18; }

    void tick(uint16_t pressed, uint16_t repeat, bool back) {
        fade = std::clamp(fade + fade_delta, 0, 255);
        if (fade == 0 || fade == 255) fade_delta = 0;
        func_0052C998(&blink_task);
        if (state.step == 12) {
            // Resume the prompt at the attract-movie boundary.
            if (!fade_delta) show_prompt();
        } else if (state.step == 19) {
            int result = name->tick(pressed | (back ? 0x20 : 0), repeat);
            if (result == 1) state.step = 20;
            if (result == 2) {
                state.step = 16;
                func_0052C950(0x5E8, 1);
                func_0052CA50(1);
                sys_padTrig[0] = sys_padRepeat[0] = 0;
                interactive_step(&state);
            }
        } else if (handoff()) {
            if (back || (pressed & 0x840)) {
                state.step = 16;
                func_0052C950(0x5E8, 1);
                func_0052CA50(1);
                sys_padTrig[0] = sys_padRepeat[0] = 0;
                interactive_step(&state);
            }
        } else {
            sys_padTrig[0] = pressed;
            sys_padRepeat[0] = repeat;
            interactive_step(&state);
        }
    }
};

uint16_t key_mask(SDL_Keycode key) {
    switch (key) {
    case SDLK_UP: case SDLK_W: return 0x1000;
    case SDLK_DOWN: case SDLK_S: return 0x4000;
    case SDLK_RETURN: case SDLK_SPACE: case SDLK_X: return 0x40;
    case SDLK_Z: return 0x80;
    case SDLK_C: return 0x20;
    case SDLK_TAB: return 0x100;
    default: return 0;
    }
}

using Texture = std::unique_ptr<SDL_Texture, decltype(&SDL_DestroyTexture)>;
void draw(SDL_Renderer* r, const Title& title, const std::vector<Texture>& textures) {
    check(SDL_SetRenderDrawColor(r, 0, 0, 0, 255));
    check(SDL_RenderClear(r));
    if (title.state.step == 19) {
        title.name->draw();
    } else if (title.handoff()) {
        const char* name = "Load Game";
        const char* status = "Save loading is not yet available.";
        check(SDL_SetRenderDrawColor(r, 255, 255, 255, 255));
        check(SDL_RenderDebugText(r, 80, 190, name));
        check(SDL_RenderDebugText(r, 80, 220, status));
        check(SDL_RenderDebugText(r, 80, 258, "Enter or Esc to return to the title menu"));
    } else {
        // Priority order is stable for primitives sharing a layer.
        for (int priority : {5, 6, 7, 10, 15, 20}) {
            for (const auto& p : title.pictures) {
                if (!(p.unk8 & 1) || p.unkE != priority) continue;
                auto* tex = textures.at(p.unk28 - 0xA5).get();
                SDL_FRect src{float(p.unk2A), float(p.unk2C), float(p.unk2E), float(p.unk30)};
                // 512x448 retail display viewed on a 4:3 screen.
                SDL_FRect dst{p.x * 1.25f, p.y * (480.f/448), src.w * 1.25f, src.h * (480.f/448)};
                check(SDL_SetTextureAlphaMod(tex, static_cast<Uint8>(p.color.a)));
                check(SDL_RenderTexture(r, tex, &src, &dst));
            }
        }
        if (title.fade) {
            check(SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND));
            check(SDL_SetRenderDrawColor(r, 0, 0, 0, static_cast<Uint8>(title.fade)));
            check(SDL_RenderFillRect(r, nullptr));
        }
    }
    check(SDL_RenderPresent(r));
}
}

int run_title(SDL_Renderer* r, const std::filesystem::path& disc, const std::filesystem::path& mods, bool smoke) {
    auto pack = load_asset(disc / "AFSLIST0.AFS", mods, 0x6498);
    std::vector<Texture> textures;
    for (const auto& image : read_title_pack(pack.bytes)) {
        Texture tex(SDL_CreateTexture(r, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC,
                                      image.width, image.height), SDL_DestroyTexture);
        check(bool(tex));
        check(SDL_UpdateTexture(tex.get(), nullptr, image.rgba.data(), image.width * 4));
        check(SDL_SetTextureBlendMode(tex.get(), SDL_BLENDMODE_BLEND));
        check(SDL_SetTextureScaleMode(tex.get(), SDL_SCALEMODE_LINEAR));
        textures.push_back(std::move(tex));
    }
    std::cout << "Title textures: " << textures.size() << (pack.modded ? " (mod)\n" : " (disc)\n");
    check(SDL_SetRenderLogicalPresentation(r, 640, 480, SDL_LOGICAL_PRESENTATION_LETTERBOX));
    Title title{r, disc / "AFSLIST0.AFS", mods};
    title.show_prompt();
    if (smoke) {
        auto expect = [&](int step, int selected) {
            if (title.state.step != step || title.state.unk10 != selected)
                throw std::runtime_error("Unexpected recovered title menu state");
            draw(r, title, textures);
        };
        auto settle = [&] { for (int i = 0; i < 18; ++i) title.tick(0, 0, false); };
        settle();
        expect(11, 0);
        title.tick(0x40, 0, false);
        expect(16, 0);
        title.tick(0x1000, 0x1000, false);
        expect(16, 1);
        title.tick(0x40, 0, false);
        settle();
        expect(19, 1);
        title.tick(0,0,true);
        settle();
        expect(16,1);
        title.tick(0x40,0,false);
        settle();
        expect(19,1);
        // Replace the first letter, reject the first confirmation, then accept.
        title.tick(0x40,0,false);
        title.tick(0x800,0,false);
        title.tick(0x20,0,false);
        title.tick(0x800,0,false);
        title.tick(0x40,0,false);
        settle();
        if (title.state.step != 20 || title.name->accepted != "Aristan")
            throw std::runtime_error("Name confirmation did not preserve edited name");
        play_opening(r,title.archive,mods,true);
        explore_starting_room(r,title.archive,mods,title.name->accepted,title.name->font_atlas(),true);
        title.show_prompt();
        settle();
        title.tick(0x40,0,false);
        settle();
        expect(16, 0);
        title.tick(0x40, 0, false);
        settle();
        expect(18, 0);
        title.tick(0, 0, true);
        settle();
        expect(16, 0);
        std::cout << "Presented title prompt, both selections and both return paths\n";
        return 0;
    }
    constexpr Uint64 frame = 1000000000 / 60;
    Uint64 deadline = SDL_GetTicksNS();
    for (;;) {
        uint16_t pressed = 0, repeat = 0;
        bool back = false;
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) return 0;
            if (event.type != SDL_EVENT_KEY_DOWN) continue;
            if (event.key.key == SDLK_ESCAPE && !event.key.repeat) {
                if (!title.handoff() && title.state.step != 19) return 0;
                back = true;
            }
            auto mask = key_mask(event.key.key);
            if (title.state.step == 19) {
                switch (event.key.key) {
                case SDLK_LEFT: mask = 0x8000; break;
                case SDLK_RIGHT: mask = 0x2000; break;
                case SDLK_BACKSPACE: mask = 0x80; break;
                case SDLK_TAB: mask = 2; break;
                case SDLK_LEFTBRACKET: mask = 4; break;
                case SDLK_RIGHTBRACKET: mask = 8; break;
                case SDLK_F2: mask = 0x800; break;
                }
            }
            repeat |= mask;
            if (!event.key.repeat) pressed |= mask;
        }
        title.tick(pressed, repeat, back);
        if (title.state.step == 20) {
            if (!play_opening(r,title.archive,mods,false)) return 0;
            if (!explore_starting_room(r,title.archive,mods,title.name->accepted,title.name->font_atlas(),false)) return 0;
            title.show_prompt();
            deadline = SDL_GetTicksNS();
        }
        draw(r, title, textures);
        deadline += frame;
        auto now = SDL_GetTicksNS();
        if (deadline > now) SDL_DelayPrecise(deadline - now);
        else if (now - deadline > frame) deadline = now;
    }
}
