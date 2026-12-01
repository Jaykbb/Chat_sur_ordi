#include "pet_audio.h"
#include <mmsystem.h>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
#include <cstring>

namespace desktop_cat {
namespace {

std::wstring GetExeDirectory() {
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring full(path);
    size_t pos = full.find_last_of(L"\\/");
    return (pos == std::wstring::npos) ? L"." : full.substr(0, pos);
}

bool PlayWavIfExists(const wchar_t* filename, bool loop) {
    std::wstring fullPath = GetExeDirectory() + L"\\" + filename;
    DWORD attr = GetFileAttributesW(fullPath.c_str());
    if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY)) {
        return false;
    }
    DWORD flags = SND_FILENAME | SND_ASYNC | SND_NODEFAULT;
    if (loop) {
        flags |= SND_LOOP;
    }
    return PlaySoundW(fullPath.c_str(), nullptr, flags) != FALSE;
}

// Construit un buffer RIFF WAV 16-bit mono en mémoire pour jouer sans fichier externe
std::vector<uint8_t> BuildPcmWav(const std::vector<int16_t>& samples, uint32_t sampleRate) {
    const uint16_t numChannels = 1;
    const uint16_t bitsPerSample = 16;
    const uint32_t byteRate = sampleRate * numChannels * (bitsPerSample / 8);
    const uint16_t blockAlign = numChannels * (bitsPerSample / 8);
    const uint32_t dataSize = static_cast<uint32_t>(samples.size() * sizeof(int16_t));
    const uint32_t riffSize = 36 + dataSize;

    std::vector<uint8_t> wav(44 + dataSize);
    auto writeStr = [&](size_t offset, const char* s) {
        for (int i = 0; i < 4; ++i) wav[offset + i] = static_cast<uint8_t>(s[i]);
    };
    auto writeU32 = [&](size_t offset, uint32_t v) {
        wav[offset + 0] = static_cast<uint8_t>(v & 0xFF);
        wav[offset + 1] = static_cast<uint8_t>((v >> 8) & 0xFF);
        wav[offset + 2] = static_cast<uint8_t>((v >> 16) & 0xFF);
        wav[offset + 3] = static_cast<uint8_t>((v >> 24) & 0xFF);
    };
    auto writeU16 = [&](size_t offset, uint16_t v) {
        wav[offset + 0] = static_cast<uint8_t>(v & 0xFF);
        wav[offset + 1] = static_cast<uint8_t>((v >> 8) & 0xFF);
    };

    writeStr(0, "RIFF");
    writeU32(4, riffSize);
    writeStr(8, "WAVE");
    writeStr(12, "fmt ");
    writeU32(16, 16);
    writeU16(20, 1); // PCM
    writeU16(22, numChannels);
    writeU32(24, sampleRate);
    writeU32(28, byteRate);
    writeU16(32, blockAlign);
    writeU16(34, bitsPerSample);
    writeStr(36, "data");
    writeU32(40, dataSize);

    std::memcpy(wav.data() + 44, samples.data(), dataSize);
    return wav;
}

std::vector<uint8_t> g_meowWav;
std::vector<uint8_t> g_purrWav;

void EnsureSynthBuffers() {
    constexpr uint32_t kRate = 22050;
    constexpr double kPi = 3.14159265358979323846;

    if (g_meowWav.empty()) {
        // ~0.45s : montée de fréquence (420 -> 720 Hz) puis descente douce (720 -> 460 Hz)
        const size_t n = static_cast<size_t>(kRate * 0.45);
        std::vector<int16_t> samples(n, 0);
        double phase = 0.0;
        for (size_t i = 0; i < n; ++i) {
            double t = static_cast<double>(i) / n;
            double env = std::sin(kPi * t);
            env = env * env;
            double freq = (t < 0.45)
                ? (420.0 + (720.0 - 420.0) * (t / 0.45))
                : (720.0 - (720.0 - 460.0) * ((t - 0.45) / 0.55));
            phase += 2.0 * kPi * freq / kRate;
            double wave = 0.7 * std::sin(phase) + 0.2 * std::sin(2.0 * phase) + 0.1 * std::sin(3.0 * phase);
            samples[i] = static_cast<int16_t>(wave * env * 14000.0);
        }
        g_meowWav = BuildPcmWav(samples, kRate);
    }

    if (g_purrWav.empty()) {
        // ~1.0s bouclable : ronronnement basse fréquence (~26 Hz) modulé à ~7 Hz
        const size_t n = kRate;
        std::vector<int16_t> samples(n, 0);
        double phase = 0.0;
        for (size_t i = 0; i < n; ++i) {
            double t = static_cast<double>(i) / kRate;
            double mod = 0.65 + 0.35 * std::sin(2.0 * kPi * 7.0 * t);
            phase += 2.0 * kPi * 26.0 / kRate;
            double rumble = 0.75 * std::sin(phase) + 0.25 * std::sin(2.0 * phase);
            samples[i] = static_cast<int16_t>(rumble * mod * 15000.0);
        }
        g_purrWav = BuildPcmWav(samples, kRate);
    }
}

} // namespace

void PlayMeowSound() {
    if (PlayWavIfExists(L"meow.wav", false)) {
        return;
    }
    EnsureSynthBuffers();
    PlaySoundW(reinterpret_cast<LPCWSTR>(g_meowWav.data()), nullptr,
               SND_MEMORY | SND_ASYNC | SND_NODEFAULT);
}

void StartPurrSound() {
    if (PlayWavIfExists(L"purr.wav", true)) {
        return;
    }
    EnsureSynthBuffers();
    PlaySoundW(reinterpret_cast<LPCWSTR>(g_purrWav.data()), nullptr,
               SND_MEMORY | SND_ASYNC | SND_LOOP | SND_NODEFAULT);
}

void StopAllSound() {
    PlaySoundW(nullptr, nullptr, 0);
}

} // namespace desktop_cat