#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "encode/EncodingGpu.h"

#include <objbase.h>

#include <thread>
#include <vector>

#include "deskhubp/diag/Log.h"
#include "encode/IVideoEncoder.h"

namespace {

constexpr uint32_t kProbeWidth = 1280;
constexpr uint32_t kProbeHeight = 720;
constexpr uint32_t kProbeFps = 30;
constexpr uint32_t kProbeBitrateBps = 4'000'000;

const std::vector<GpuVendor>& EncodingPreference() {
    static const std::vector<GpuVendor> preference{
        GpuVendor::Nvidia, GpuVendor::Intel, GpuVendor::Amd};
    return preference;
}

class MultithreadedCom {
public:
    MultithreadedCom() : result_(CoInitializeEx(nullptr, COINIT_MULTITHREADED)) {}
    ~MultithreadedCom() {
        if (SUCCEEDED(result_)) CoUninitialize();
    }
    MultithreadedCom(const MultithreadedCom&) = delete;
    MultithreadedCom& operator=(const MultithreadedCom&) = delete;

private:
    HRESULT result_;
};

bool CanEncodeOn(const GpuChoice& gpu) {
    EncoderConfig probe;
    probe.width = kProbeWidth;
    probe.height = kProbeHeight;
    probe.srcWidth = kProbeWidth;
    probe.srcHeight = kProbeHeight;
    probe.fps = kProbeFps;
    probe.bitrateBps = kProbeBitrateBps;
    probe.onPacket = [](auto&&...) {};
    if (CreateEncoder(gpu.device.Get(), probe)) return true;
    LOGW("[Encoder] %ls cannot encode H.264 - trying the next GPU.", gpu.description.c_str());
    return false;
}

}

bool ChooseEncodingGpu(GpuChoice& out) {
    bool chosen = false;
    std::thread probe([&] {
        const MultithreadedCom com;
        chosen = CreateAcceptedDevice(EncodingPreference(), CanEncodeOn, out);
    });
    probe.join();
    if (chosen) return true;
    LOGW("[Encoder] No GPU in this machine opened an H.264 encoder.");
    return CreateBestDevice(EncodingPreference(), out);
}

bool OpenSameGpu(const GpuChoice& chosen, GpuChoice& out) {
    if (!chosen.hardware) return CreateBestDevice(EncodingPreference(), out);
    return CreateAcceptedDevice(EncodingPreference(), [&](const GpuChoice& candidate) { return SameAdapter(candidate.adapterLuid, chosen.adapterLuid); }, out);
}
