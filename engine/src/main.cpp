#include "rockui/renderer.hpp"
#include <windows.h>
#include <shellapi.h>
#include <filesystem>
static Renderer renderer;
static LRESULT CALLBACK Proc(HWND h,UINT m,WPARAM w,LPARAM l){
 if(m==WM_SIZE){renderer.resize(LOWORD(l),HIWORD(l));return 0;}
 if(m==WM_PAINT){PAINTSTRUCT p{};BeginPaint(h,&p);renderer.draw();EndPaint(h,&p);return 0;}
 if(m==WM_DESTROY){renderer.shutdown();PostQuitMessage(0);return 0;}
 return DefWindowProcW(h,m,w,l);
}
int WINAPI wWinMain(HINSTANCE inst,HINSTANCE, PWSTR cmd,int){
 int argc=0;LPWSTR* argv=CommandLineToArgvW(GetCommandLineW(),&argc);
 if(argc<2){MessageBoxW(nullptr,L"Usage: rockui.exe <file.rockui>",L"RoCk UI",MB_ICONINFORMATION);return 2;}
 auto file=std::filesystem::absolute(argv[1]);LocalFree(argv);
 WNDCLASSEXW wc{sizeof(wc)};wc.lpfnWndProc=Proc;wc.hInstance=inst;wc.lpszClassName=L"RoCkUIRuntime";wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);
 if(!RegisterClassExW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return 3;
 HWND h=CreateWindowExW(0,wc.lpszClassName,L"RoCk UI Runtime",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,760,520,nullptr,nullptr,inst,nullptr);
 if(!h||!renderer.initialize(h)||!renderer.load(file.wstring())){MessageBoxW(h,L"Could not load ROCKUI document.",L"RoCk UI",MB_ICONERROR);return 4;}
 ShowWindow(h,SW_SHOW);MSG msg{};while(GetMessageW(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}return (int)msg.wParam;
}
