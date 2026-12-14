# RoCk UI Creator

Browser-based item-plate editor + native C++20 Windows renderer. The web editor exports a versioned UTF-8 JSON document with the `.rockui` extension. The runtime validates and renders the same element tree using Direct2D and DirectWrite.

## Web creator
Open `web/index.html` locally or publish the `web/` directory using GitHub Pages. Edit content and colors, then export JSON or `.rockui`.

## Native engine
Requires Windows 10/11, Visual Studio 2022 C++ workload, CMake 3.20+ and internet on first configure.

```powershell
cmake -S engine -B build -A x64
cmake --build build --config Release
.\build\Release\rockui.exe .\item.rockui
```

Fonts are bundled under `engine/assets/fonts`, registered privately to the process, and not installed system-wide. Barlow Condensed is the title family (weights 500–900); Inter is used for body and metadata. Font licenses are included.

## Format
ROCKUI v1 includes engine metadata, logical canvas dimensions, theme tokens, font manifests, embedded assets, and ordered element nodes with stable IDs. Rectangles are `[x,y,width,height]` in logical pixels.

## Renderer scope
The current native renderer supports solid panels, notice stripes, and text nodes. The schema preserves gradient, shadow, and embedded image metadata, but advanced gradient/shadow and image decoding are not yet rendered natively. These require follow-up renderer work for pixel-identical parity.
