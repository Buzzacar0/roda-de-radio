// Spotify na Roda de Radio (Buzzacaro Menu).
// Ideia do gta6-spotify-radio de dazacode (GPL-3.0-or-later): controlar o app do Spotify pelos controles de midia do
// Windows (GlobalSystemMediaTransportControls), sem login, sem chave e sem rede. Codigo proprio, feito para o ViceHook.
#include "spotify.h"
#include <cmath>

#include <windows.h>
#include <wincodec.h>
#include <vector>

#include <atomic>
#include <mutex>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>

using namespace winrt;
using namespace Windows::Media::Control;
using namespace Windows::Storage::Streams;

namespace {
std::mutex g_mx;
SpInfo g_info;
std::atomic<int> g_cmd{0};  // 1 play, 2 pause, 3 next, 4 prev, 5 toggle
std::atomic<bool> g_stop{false};
HANDLE g_thread = nullptr;
std::atomic<unsigned long long> g_beat{0};  // a ultima vez que o script do plugin rodou
std::string g_dir;

// A capa quadrada vira um circulo (o resto transparente), como as logos redondas da roda. PNG com alpha via WIC.
bool salvarRedonda(const uint8_t* data, uint32_t size, const std::string& path) {
    IWICImagingFactory* f = nullptr;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f)))) return false;
    bool ok = false;
    IWICStream* in = nullptr; IWICBitmapDecoder* dec = nullptr; IWICBitmapFrameDecode* fr = nullptr;
    IWICFormatConverter* cv = nullptr; IWICStream* out = nullptr; IWICBitmapEncoder* enc = nullptr; IWICBitmapFrameEncode* fe = nullptr;
    UINT w = 0, h = 0;
    std::vector<uint8_t> px;
    if (SUCCEEDED(f->CreateStream(&in)) && SUCCEEDED(in->InitializeFromMemory(const_cast<BYTE*>(data), size)) &&
        SUCCEEDED(f->CreateDecoderFromStream(in, nullptr, WICDecodeMetadataCacheOnLoad, &dec)) &&
        SUCCEEDED(dec->GetFrame(0, &fr)) && SUCCEEDED(f->CreateFormatConverter(&cv)) &&
        SUCCEEDED(cv->Initialize(fr, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)) &&
        SUCCEEDED(cv->GetSize(&w, &h)) && w > 0 && h > 0) {
        px.resize(size_t(w) * h * 4);
        if (SUCCEEDED(cv->CopyPixels(nullptr, w * 4, UINT(px.size()), px.data()))) {
            const float cx = w / 2.f, cy = h / 2.f, r = (w < h ? w : h) / 2.f;
            for (UINT y = 0; y < h; ++y)
                for (UINT x = 0; x < w; ++x) {
                    const float dx = x + 0.5f - cx, dy = y + 0.5f - cy;
                    const float d = sqrtf(dx * dx + dy * dy);
                    float a = r - d;  // borda suave de 1 px
                    a = a < 0 ? 0 : a > 1 ? 1 : a;
                    px[(size_t(y) * w + x) * 4 + 3] = uint8_t(px[(size_t(y) * w + x) * 4 + 3] * a);
                }
            const std::wstring wp(path.begin(), path.end());
            WICPixelFormatGUID fmt = GUID_WICPixelFormat32bppBGRA;
            if (SUCCEEDED(f->CreateStream(&out)) && SUCCEEDED(out->InitializeFromFilename(wp.c_str(), GENERIC_WRITE)) &&
                SUCCEEDED(f->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc)) && SUCCEEDED(enc->Initialize(out, WICBitmapEncoderNoCache)) &&
                SUCCEEDED(enc->CreateNewFrame(&fe, nullptr)) && SUCCEEDED(fe->Initialize(nullptr)) && SUCCEEDED(fe->SetSize(w, h)) &&
                SUCCEEDED(fe->SetPixelFormat(&fmt)) && SUCCEEDED(fe->WritePixels(h, w * 4, UINT(px.size()), px.data())) &&
                SUCCEEDED(fe->Commit()) && SUCCEEDED(enc->Commit()))
                ok = true;
        }
    }
    for (IUnknown* u : {(IUnknown*)fe, (IUnknown*)enc, (IUnknown*)out, (IUnknown*)cv, (IUnknown*)fr, (IUnknown*)dec, (IUnknown*)in, (IUnknown*)f})
        if (u) u->Release();
    return ok;
}

std::string utf8(const hstring& h) {
    const std::wstring_view w = h;
    if (w.empty()) return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), nullptr, 0, nullptr, nullptr);
    std::string s(size_t(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), s.data(), n, nullptr, nullptr);
    return s;
}

GlobalSystemMediaTransportControlsSession findSpotify(const GlobalSystemMediaTransportControlsSessionManager& m) {
    for (const auto& s : m.GetSessions()) {
        std::wstring id = std::wstring(s.SourceAppUserModelId());
        for (auto& c : id) c = wchar_t(towlower(c));
        if (id.find(L"spotify") != std::wstring::npos) return s;
    }
    return nullptr;
}

void loop() {
    try { init_apartment(apartment_type::multi_threaded); } catch (...) {}
    GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};
    std::string lastKey;
    int coverN = 0;
    while (!g_stop && GetTickCount64() - g_beat.load() < 3000) {  // o plugin foi descarregado: para sozinho
        try {
            if (!mgr) mgr = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
            auto s = findSpotify(mgr);
            const int cmd = g_cmd.exchange(0);
            if (s && cmd) {
                if (cmd == 1) s.TryPlayAsync().get();
                else if (cmd == 2) s.TryPauseAsync().get();
                else if (cmd == 3) s.TrySkipNextAsync().get();
                else if (cmd == 4) s.TrySkipPreviousAsync().get();
                else if (cmd == 5) s.TryTogglePlayPauseAsync().get();
            }
            SpInfo in;
            if (s) {
                in.found = true;
                const auto pb = s.GetPlaybackInfo();
                in.playing = pb.PlaybackStatus() == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                const auto props = s.TryGetMediaPropertiesAsync().get();
                in.title = utf8(props.Title());
                in.artist = utf8(props.Artist());
                in.album = utf8(props.AlbumTitle());
                const std::string key = in.title + "|" + in.artist;
                {
                    std::lock_guard<std::mutex> l(g_mx);
                    in.cover = g_info.cover;
                    in.coverVersion = g_info.coverVersion;
                }
                if (key != lastKey && props.Thumbnail()) {
                    lastKey = key;
                    // a capa do album num arquivo (nome alternado: o jogo pode estar lendo o anterior)
                    auto stream = props.Thumbnail().OpenReadAsync().get();
                    const uint32_t size = uint32_t(stream.Size());
                    if (size > 0 && size < 8u * 1024 * 1024) {
                        Buffer buf(size);
                        auto got = stream.ReadAsync(buf, size, InputStreamOptions::None).get();
                        const std::string path = g_dir + "RodaDeRadio\\spotify_capa_" + std::to_string(coverN ^= 1) + ".png";
                        if (salvarRedonda(got.data(), got.Length(), path)) {
                            in.cover = path;
                            in.coverVersion++;
                        }
                    }
                }
            }
            {
                std::lock_guard<std::mutex> l(g_mx);
                g_info = in;
            }
        } catch (...) {
            mgr = nullptr;  // o Spotify fechou ou o Windows reiniciou o servico: tenta de novo
        }
        for (int i = 0; i < 8 && !g_stop && !g_cmd; ++i) Sleep(100);
    }
}
}  // namespace

DWORD WINAPI threadMain(LPVOID mod) {
    loop();
    // a thread segura uma referencia do proprio .asi: o Windows so tira ele da memoria depois que ela sai
    FreeLibraryAndExitThread(static_cast<HMODULE>(mod), 0);
}
void spStart(const std::string& dir) {
    if (g_thread) return;
    g_dir = dir;
    g_stop = false;
    g_beat = GetTickCount64();
    HMODULE self = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&threadMain), &self)) return;
    g_thread = CreateThread(nullptr, 0, threadMain, self, 0, nullptr);
    if (!g_thread) FreeLibrary(self);
}
void spBeat() { g_beat = GetTickCount64(); }
void spStop() { g_stop = true; }
SpInfo spGet() {
    std::lock_guard<std::mutex> l(g_mx);
    return g_info;
}
void spCommand(int c) { g_cmd = c; }
