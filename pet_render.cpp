#include "pet_render.h"
#include <cmath>
#include <cstring>
#include <string>

namespace desktop_cat {
namespace {

std::wstring GetExeDirectory() {
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring full(path);
    size_t pos = full.find_last_of(L"\\/");
    return (pos == std::wstring::npos) ? L"." : full.substr(0, pos);
}

void DrawFallbackProceduralCat(Gdiplus::Graphics& g, float dx, float dy) {
    Gdiplus::SolidBrush tabbyBrush(Gdiplus::Color(255, 118, 106, 94));
    Gdiplus::SolidBrush creamBrush(Gdiplus::Color(255, 226, 214, 198));
    Gdiplus::Pen outlinePen(Gdiplus::Color(255, 42, 38, 35), 2.0f);

    g.FillEllipse(&tabbyBrush, 35.0f + dx, 75.0f + dy, 100.0f, 110.0f);
    g.FillEllipse(&creamBrush, 58.0f + dx, 105.0f + dy, 54.0f, 65.0f);
    g.FillEllipse(&tabbyBrush, 40.0f + dx, 32.0f + dy, 90.0f, 72.0f);

    Gdiplus::Point leftEar[3] = {
        {static_cast<int>(45 + dx), static_cast<int>(42 + dy)},
        {static_cast<int>(42 + dx), static_cast<int>(10 + dy)},
        {static_cast<int>(68 + dx), static_cast<int>(34 + dy)}
    };
    Gdiplus::Point rightEar[3] = {
        {static_cast<int>(125 + dx), static_cast<int>(42 + dy)},
        {static_cast<int>(128 + dx), static_cast<int>(10 + dy)},
        {static_cast<int>(102 + dx), static_cast<int>(34 + dy)}
    };
    g.FillPolygon(&tabbyBrush, leftEar, 3);
    g.DrawPolygon(&outlinePen, leftEar, 3);
    g.FillPolygon(&tabbyBrush, rightEar, 3);
    g.DrawPolygon(&outlinePen, rightEar, 3);

    Gdiplus::SolidBrush greenEye(Gdiplus::Color(255, 130, 205, 155));
    g.FillEllipse(&greenEye, 56.0f + dx, 56.0f + dy, 20.0f, 16.0f);
    g.FillEllipse(&greenEye, 94.0f + dx, 56.0f + dy, 20.0f, 16.0f);

    Gdiplus::SolidBrush tongueBrush(Gdiplus::Color(255, 240, 135, 160));
    g.FillEllipse(&tongueBrush, 80.0f + dx, 83.0f + dy, 10.0f, 10.0f);
}

} // namespace

void LoadCatSprite(PetState& pet) {
    std::wstring spritePath = GetExeDirectory() + L"\\cat.png";
    Gdiplus::Bitmap* bmp = Gdiplus::Bitmap::FromFile(spritePath.c_str(), FALSE);
    if (bmp && bmp->GetLastStatus() == Gdiplus::Ok) {
        pet.sprite = bmp;
    } else {
        delete bmp;
        pet.sprite = nullptr;
    }
}

void ReleaseCatSprite(PetState& pet) {
    if (pet.sprite) {
        delete pet.sprite;
        pet.sprite = nullptr;
    }
}

void RenderFrame(HWND hwnd, const PetState& pet) {
    if (pet.hidden) {
        return;
    }

    HDC hdcScreen = GetDC(nullptr);
    HDC memDC = CreateCompatibleDC(hdcScreen);

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = kPetWidth;
    bmi.bmiHeader.biHeight = -kPetHeight;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ oldBmp = SelectObject(memDC, dib);

    if (bits) {
        std::memset(bits, 0, static_cast<size_t>(kPetWidth) * kPetHeight * 4);
    }

    Gdiplus::Graphics g(memDC);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);

    float breatheY = static_cast<float>(std::sin(pet.tick * 0.12) * 2.0);
    float purrX = 0.0f;
    float purrY = 0.0f;
    if (pet.purring) {
        purrX = static_cast<float>(std::sin(pet.tick * 1.9) * 1.4);
        purrY = static_cast<float>(std::cos(pet.tick * 2.3) * 1.1);
    }

    float dx = purrX;
    float dy = breatheY + purrY;

    if (pet.sprite) {
        g.DrawImage(pet.sprite, 15.0f + dx, 30.0f + dy,
                    static_cast<float>(kPetWidth) - 30.0f,
                    static_cast<float>(kPetHeight) - 34.0f);
    } else {
        DrawFallbackProceduralCat(g, dx, dy);
    }

    if (pet.meowTimerTicks > 0 || pet.purring) {
        Gdiplus::FontFamily fontFamily(L"Segoe UI");
        Gdiplus::Font font(&fontFamily, 11, Gdiplus::FontStyleBold, Gdiplus::UnitPoint);
        Gdiplus::SolidBrush textBrush(Gdiplus::Color(255, 255, 255, 255));
        Gdiplus::SolidBrush pillBrush(Gdiplus::Color(215, 45, 48, 58));

        const wchar_t* label = (pet.meowTimerTicks > 0) ? L"Miaw ♪" : L"Purr ~";
        Gdiplus::RectF pill(38.0f, 4.0f, 94.0f, 22.0f);
        g.FillRectangle(&pillBrush, pill);

        Gdiplus::StringFormat sf;
        sf.SetAlignment(Gdiplus::StringAlignmentCenter);
        sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        g.DrawString(label, -1, &font, pill, &sf, &textBrush);
    }

    POINT ptSrc{0, 0};
    POINT ptDst{pet.posX, pet.posY};
    SIZE szWnd{kPetWidth, kPetHeight};

    BLENDFUNCTION bf{};
    bf.BlendOp = AC_SRC_OVER;
    bf.SourceConstantAlpha = 255;
    bf.AlphaFormat = AC_SRC_ALPHA;

    UpdateLayeredWindow(hwnd, hdcScreen, &ptDst, &szWnd, memDC, &ptSrc, 0, &bf, ULW_ALPHA);

    SelectObject(memDC, oldBmp);
    DeleteObject(dib);
    DeleteDC(memDC);
    ReleaseDC(nullptr, hdcScreen);
}

} // namespace desktop_cat