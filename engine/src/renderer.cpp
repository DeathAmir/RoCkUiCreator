#include "rockui/renderer.hpp"
#include <d2d1helper.h>
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <windows.h>
using Microsoft::WRL::ComPtr;
static std::wstring widen(const std::string&s){if(s.empty())return {};int n=MultiByteToWideChar(CP_UTF8,0,s.data(),(int)s.size(),nullptr,0);std::wstring o(n,L' ');MultiByteToWideChar(CP_UTF8,0,s.data(),(int)s.size(),o.data(),n);return o;}
static D2D1_COLOR_F color(const std::string&s){if(s.size()!=7||s[0]!='#')return D2D1::ColorF(1,1,1,1);auto v=[](char c){return c<='9'?c-'0':(c|32)-'a'+10;};unsigned n=0;for(int i=1;i<7;i++)n=(n<<4)|v(s[i]);return D2D1::ColorF(((n>>16)&255)/255.f,((n>>8)&255)/255.f,(n&255)/255.f,1);}
bool Renderer::initialize(HWND h){
 auto dir=std::filesystem::current_path()/L"assets"/L"fonts";
 if(std::filesystem::exists(dir))for(auto&e:std::filesystem::directory_iterator(dir))if(e.path().extension()==L".ttf"||e.path().extension()==L".otf")AddFontResourceExW(e.path().c_str(),FR_PRIVATE,nullptr);
 if(FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,factory_.GetAddressOf())))return false;
 if(FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),(IUnknown**)writeFactory_.GetAddressOf())))return false;
 RECT r{};GetClientRect(h,&r);return SUCCEEDED(factory_->CreateHwndRenderTarget(D2D1::RenderTargetProperties(),D2D1::HwndRenderTargetProperties(h,D2D1::SizeU(r.right,r.bottom)),target_.GetAddressOf()));
}
bool Renderer::load(const std::wstring&p){try{std::ifstream f(p,std::ios::binary);if(!f)return false;f>>document_;if(document_.at("format")!="ROCKUI"||document_.at("version")!=1)return false;auto&d=document_.at("document");if(!d.at("elements").is_array())return false;basePath_=std::filesystem::path(p).parent_path();return true;}catch(...){return false;}}
void Renderer::resize(UINT w,UINT h){if(target_&&w&&h)target_->Resize(D2D1::SizeU(w,h));}
void Renderer::draw(){if(!target_)return;target_->BeginDraw();target_->Clear(D2D1::ColorF(0.055f,0.063f,0.075f));try{auto&c=document_.at("document").at("canvas");float sx=target_->GetSize().width/std::max(1.0f,c.value("width",520.0f)),sy=target_->GetSize().height/std::max(1.0f,c.value("height",235.0f));target_->SetTransform(D2D1::Matrix3x2F::Scale(sx,sy));for(auto&e:document_.at("document").at("elements"))drawElement(e);target_->SetTransform(D2D1::Matrix3x2F::Identity());}catch(...){}target_->EndDraw();}
void Renderer::drawElement(const nlohmann::json&e){
 if(!e.contains("rect")||!e["rect"].is_array()||e["rect"].size()!=4)return;auto&r=e["rect"];float x=r[0],y=r[1],w=r[2],h=r[3],rad=e.value("radius",0.f);auto type=e.value("type",std::string{});
 if(type=="panel"||type=="notice"){std::string fill=type=="notice"?"#25292d":"#303336";if(e.contains("fill")&&e["fill"].is_object()&&e["fill"].contains("stops"))fill=e["fill"]["stops"][0][1];else if(e.contains("fill")&&e["fill"].is_string())fill=e["fill"];ComPtr<ID2D1SolidColorBrush>b;target_->CreateSolidColorBrush(color(fill),b.GetAddressOf());target_->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x,y,x+w,y+h),rad,rad),b.Get());if(type=="notice"){ComPtr<ID2D1SolidColorBrush>s;target_->CreateSolidColorBrush(color(e.value("stripe",std::string("#777f88"))),s.GetAddressOf());target_->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x,y,x+3,y+h),2,2),s.Get());}return;}
 if(type!="text")return;auto f=e.value("font",nlohmann::json::object());auto family=widen(f.value("family",std::string("Inter")));auto text=widen(e.value("text",std::string{}));auto weight=f.value("weight",400);DWRITE_FONT_WEIGHT fw=(DWRITE_FONT_WEIGHT)std::clamp(weight,100,900);ComPtr<IDWriteTextFormat>fmt;if(FAILED(writeFactory_->CreateTextFormat(family.c_str(),nullptr,fw,f.value("italic",false)?DWRITE_FONT_STYLE_ITALIC:DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,f.value("size",12.f),L"en-us",fmt.GetAddressOf())))return;fmt->SetWordWrapping(e.value("wrap",false)?DWRITE_WORD_WRAPPING_WRAP:DWRITE_WORD_WRAPPING_NO_WRAP);ComPtr<ID2D1SolidColorBrush>b;target_->CreateSolidColorBrush(color(e.value("color",std::string("#ffffff"))),b.GetAddressOf());target_->DrawText(text.c_str(),(UINT32)text.size(),fmt.Get(),D2D1::RectF(x,y,x+w,y+h),b.Get());
}
void Renderer::shutdown(){auto dir=std::filesystem::current_path()/L"assets"/L"fonts";if(std::filesystem::exists(dir))for(auto&e:std::filesystem::directory_iterator(dir))if(e.path().extension()==L".ttf"||e.path().extension()==L".otf")RemoveFontResourceExW(e.path().c_str(),FR_PRIVATE,nullptr);target_.Reset();writeFactory_.Reset();factory_.Reset();}
