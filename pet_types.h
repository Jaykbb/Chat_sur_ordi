#pragma once
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <gdiplus.h>
#include <cstdint>

namespace desktop_cat {

constexpr int kPetWidth = 170;
constexpr int kPetHeight = 200;
constexpr int kMarginLeft = 20;
constexpr int kMarginBottom = 50;

constexpr UINT_PTR kTimerId = 1;
constexpr UINT kFrameIntervalMs = 50;

constexpr int kHotkeyToggleClickThrough = 1; // Ctrl + Alt + T
constexpr int kHotkeyPurr = 2;              // Ctrl + Alt + P
constexpr int kHotkeyMeow = 3;              // Ctrl + Alt + M
constexpr int kHotkeyToggleHide = 4;        // Ctrl + Alt + H

struct PetState {
    uint32_t tick = 0;
    int posX = 0;
    int posY = 0;
    bool dragging = false;
    POINT dragOffset{};
    bool clickThrough = false;
    bool purring = false;
    int meowTimerTicks = 0;
    bool hidden = false;
    Gdiplus::Bitmap* sprite = nullptr;
};

} // namespace desktop_cat