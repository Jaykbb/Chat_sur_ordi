#include "pet_types.h"
#include "pet_audio.h"
#include "pet_render.h"

namespace {

desktop_cat::PetState g_pet;
ULONG_PTR g_gdiplusToken = 0;

void PositionInitialBottomLeft(HWND hwnd) {
    RECT workArea{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);
    g_pet.posX = workArea.left + desktop_cat::kMarginLeft;
    g_pet.posY = workArea.bottom - desktop_cat::kPetHeight - desktop_cat::kMarginBottom;
    SetWindowPos(hwnd, HWND_TOPMOST, g_pet.posX, g_pet.posY,
                 desktop_cat::kPetWidth, desktop_cat::kPetHeight,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

void SetClickThrough(HWND hwnd, bool enable) {
    g_pet.clickThrough = enable;
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (enable) {
        exStyle |= WS_EX_TRANSPARENT;
    } else {
        exStyle &= ~WS_EX_TRANSPARENT;
    }
    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle);
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

void TriggerMeow(HWND hwnd) {
    g_pet.meowTimerTicks = 30;
    desktop_cat::PlayMeowSound();
    desktop_cat::RenderFrame(hwnd, g_pet);
}

void TogglePurr(HWND hwnd) {
    g_pet.purring = !g_pet.purring;
    if (g_pet.purring) {
        desktop_cat::StartPurrSound();
    } else if (g_pet.meowTimerTicks <= 0) {
        desktop_cat::StopAllSound();
    }
    desktop_cat::RenderFrame(hwnd, g_pet);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            desktop_cat::LoadCatSprite(g_pet);
            PositionInitialBottomLeft(hwnd);
            SetTimer(hwnd, desktop_cat::kTimerId, desktop_cat::kFrameIntervalMs, nullptr);

            RegisterHotKey(hwnd, desktop_cat::kHotkeyToggleClickThrough, MOD_CONTROL | MOD_ALT, 'T');
            RegisterHotKey(hwnd, desktop_cat::kHotkeyPurr, MOD_CONTROL | MOD_ALT, 'P');
            RegisterHotKey(hwnd, desktop_cat::kHotkeyMeow, MOD_CONTROL | MOD_ALT, 'M');
            RegisterHotKey(hwnd, desktop_cat::kHotkeyToggleHide, MOD_CONTROL | MOD_ALT, 'H');

            desktop_cat::RenderFrame(hwnd, g_pet);
            return 0;
        }
        case WM_HOTKEY: {
            if (wParam == desktop_cat::kHotkeyToggleClickThrough) {
                SetClickThrough(hwnd, !g_pet.clickThrough);
            } else if (wParam == desktop_cat::kHotkeyPurr) {
                TogglePurr(hwnd);
            } else if (wParam == desktop_cat::kHotkeyMeow) {
                TriggerMeow(hwnd);
            } else if (wParam == desktop_cat::kHotkeyToggleHide) {
                g_pet.hidden = !g_pet.hidden;
                ShowWindow(hwnd, g_pet.hidden ? SW_HIDE : SW_SHOWNOACTIVATE);
                if (!g_pet.hidden) {
                    desktop_cat::RenderFrame(hwnd, g_pet);
                }
            }
            return 0;
        }
        case WM_TIMER: {
            if (wParam == desktop_cat::kTimerId) {
                ++g_pet.tick;
                if (g_pet.meowTimerTicks > 0) {
                    --g_pet.meowTimerTicks;
                }
                desktop_cat::RenderFrame(hwnd, g_pet);
            }
            return 0;
        }
        case WM_LBUTTONDOWN: {
            if (!g_pet.clickThrough) {
                g_pet.dragging = true;
                SetCapture(hwnd);
                POINT cursor{};
                GetCursorPos(&cursor);
                g_pet.dragOffset.x = cursor.x - g_pet.posX;
                g_pet.dragOffset.y = cursor.y - g_pet.posY;
            }
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (g_pet.dragging && !g_pet.clickThrough) {
                POINT cursor{};
                GetCursorPos(&cursor);
                g_pet.posX = cursor.x - g_pet.dragOffset.x;
                g_pet.posY = cursor.y - g_pet.dragOffset.y;
                SetWindowPos(hwnd, HWND_TOPMOST, g_pet.posX, g_pet.posY, 0, 0,
                             SWP_NOSIZE | SWP_NOACTIVATE);
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (g_pet.dragging) {
                g_pet.dragging = false;
                ReleaseCapture();
            }
            return 0;
        }
        case WM_KEYDOWN: {
            if (wParam == VK_ESCAPE) {
                DestroyWindow(hwnd);
            }
            return 0;
        }
        case WM_DESTROY: {
            desktop_cat::StopAllSound();
            UnregisterHotKey(hwnd, desktop_cat::kHotkeyToggleClickThrough);
            UnregisterHotKey(hwnd, desktop_cat::kHotkeyPurr);
            UnregisterHotKey(hwnd, desktop_cat::kHotkeyMeow);
            UnregisterHotKey(hwnd, desktop_cat::kHotkeyToggleHide);
            KillTimer(hwnd, desktop_cat::kTimerId);
            desktop_cat::ReleaseCatSprite(g_pet);
            PostQuitMessage(0);
            return 0;
        }
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

} // namespace

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int) {
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &gdiplusStartupInput, nullptr) != Gdiplus::Ok) {
        return 1;
    }

    const wchar_t kClassName[] = L"DesktopCatOverlayClass";

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = kClassName;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);

    if (!RegisterClassExW(&wc)) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        return 1;
    }

    DWORD exStyle = WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TOOLWINDOW;
    HWND hwnd = CreateWindowExW(
        exStyle,
        kClassName,
        L"Desktop Cat",
        WS_POPUP,
        0, 0, desktop_cat::kPetWidth, desktop_cat::kPetHeight,
        nullptr, nullptr, hInstance, nullptr
    );

    if (!hwnd) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        return 1;
    }

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    Gdiplus::GdiplusShutdown(g_gdiplusToken);
    return static_cast<int>(msg.wParam);
}