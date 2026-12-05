#pragma once
#include <filesystem>
struct SDL_Renderer;
// Returns false when the window is closed. Smoke playback decodes without real-time waits.
bool play_opening(SDL_Renderer* renderer, const std::filesystem::path& archive,
                  const std::filesystem::path& mods, bool smoke);
