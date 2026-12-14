#pragma once
#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wrl/client.h>
#include <nlohmann/json.hpp>
#include <string>
class Renderer {
public:
 bool initialize(HWND); bool load(const std::wstring&); void resize(UINT,UINT); void draw(); void shutdown();
private:
 void drawElement(const nlohmann::json&);
 Microsoft::WRL::ComPtr<ID2D1Factory> factory_;
 Microsoft::WRL::ComPtr<ID2D1HwndRenderTarget> target_;
 Microsoft::WRL::ComPtr<IDWriteFactory> writeFactory_;
 nlohmann::json document_; std::wstring basePath_;
};
