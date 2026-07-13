#pragma once
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <cstdint>

namespace rendering {

class D3D11Renderer final {
public:
    D3D11Renderer() = default;
    ~D3D11Renderer() noexcept { Cleanup(); }

    D3D11Renderer(const D3D11Renderer&) = delete;
    D3D11Renderer& operator=(const D3D11Renderer&) = delete;

    [[nodiscard]] bool Initialize(HWND hwnd) noexcept {
        DXGI_SWAP_CHAIN_DESC sd{};
        sd.BufferCount = 2;
        sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        sd.BufferDesc.RefreshRate.Numerator = 60;
        sd.BufferDesc.RefreshRate.Denominator = 1;
        sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
        sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        sd.OutputWindow = hwnd;
        sd.SampleDesc.Count = 1;
        sd.SampleDesc.Quality = 0;
        sd.Windowed = TRUE;
        sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

        const D3D_FEATURE_LEVEL levels[] = {
            D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_0
        };

        HRESULT hr = D3D11CreateDeviceAndSwapChain(
            nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
            levels, ARRAYSIZE(levels),
            D3D11_SDK_VERSION, &sd,
            &swapChain_, &device_, &featureLevel_, &context_
        );

        if (hr == DXGI_ERROR_UNSUPPORTED) {
            hr = D3D11CreateDeviceAndSwapChain(
                nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0,
                levels, ARRAYSIZE(levels),
                D3D11_SDK_VERSION, &sd,
                &swapChain_, &device_, &featureLevel_, &context_
            );
        }

        if (FAILED(hr))
            return false;

        return CreateRT();
    }

    void Cleanup() noexcept {
        ReleaseRT();
        if (swapChain_) { swapChain_->Release(); swapChain_ = nullptr; }
        if (context_)   { context_->Release();   context_ = nullptr; }
        if (device_)    { device_->Release();    device_ = nullptr; }
    }

    void BeginFrame() noexcept {
        const float clear[] = { 0.0f, 0.0f, 0.0f, 0.0f };
        context_->ClearRenderTargetView(rtView_, clear);
        context_->OMSetRenderTargets(1, &rtView_, nullptr);
    }

    void EndFrame() noexcept {
        swapChain_->Present(1, 0);
    }

    bool Resize(uint32_t w, uint32_t h) noexcept {
        ReleaseRT();
        const HRESULT hr = swapChain_->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0);
        return SUCCEEDED(hr) && CreateRT();
    }

    [[nodiscard]] ID3D11Device* GetDevice() const noexcept { return device_; }
    [[nodiscard]] ID3D11DeviceContext* GetContext() const noexcept { return context_; }

private:
    ID3D11Device* device_ = nullptr;
    ID3D11DeviceContext* context_ = nullptr;
    IDXGISwapChain* swapChain_ = nullptr;
    ID3D11RenderTargetView* rtView_ = nullptr;
    D3D_FEATURE_LEVEL featureLevel_ = D3D_FEATURE_LEVEL_10_0;

    bool CreateRT() noexcept {
        ID3D11Texture2D* backBuffer = nullptr;
        HRESULT hr = swapChain_->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
        if (FAILED(hr)) return false;
        hr = device_->CreateRenderTargetView(backBuffer, nullptr, &rtView_);
        backBuffer->Release();
        return SUCCEEDED(hr);
    }

    void ReleaseRT() noexcept {
        if (rtView_) { rtView_->Release(); rtView_ = nullptr; }
    }
};

} // namespace rendering
