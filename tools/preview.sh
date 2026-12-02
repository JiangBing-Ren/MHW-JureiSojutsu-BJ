#!/bin/sh
# 编译并运行设置面板预览，图片输出到 out/preview_*.png。  sh tools/preview.sh [宽 高]
set -e
export PATH="/d/w64devkit/bin:$PATH"
cd "$(dirname "$0")/.."
IM=third_party/imgui
IMCFG="-Isrc -DIMGUI_USER_CONFIG=\"imgui_user.h\""
mkdir -p out/obj
# ImGui 本体和 build.sh 共用编好的 .o（同样的编译配置）
for f in imgui imgui_draw imgui_tables imgui_widgets; do
    [ out/obj/$f.o -nt $IM/$f.cpp ] && [ out/obj/$f.o -nt src/imgui_user.h ] || g++ -c -O2 -std=c++17 $IMCFG -I$IM -o out/obj/$f.o $IM/$f.cpp
done
[ out/obj/imgui_impl_dx11.o -nt $IM/backends/imgui_impl_dx11.cpp ] ||
    g++ -c -O2 -std=c++17 $IMCFG -DWIDL_EXPLICIT_AGGREGATE_RETURNS -I$IM -o out/obj/imgui_impl_dx11.o $IM/backends/imgui_impl_dx11.cpp
g++ -O2 -std=c++17 -municode -Wall -Wno-unused-function $IMCFG -I$IM -o out/panel_preview.exe \
    tools/panel_preview.cpp src/ui.cpp src/config.cpp src/keys.cpp \
    out/obj/imgui.o out/obj/imgui_draw.o out/obj/imgui_tables.o out/obj/imgui_widgets.o out/obj/imgui_impl_dx11.o \
    -static -ld3d11 -ld3dcompiler -lole32 -lwindowscodecs -luuid
./out/panel_preview.exe "$(cygpath -w "$PWD/out")" ${1:-1920} ${2:-1080}
