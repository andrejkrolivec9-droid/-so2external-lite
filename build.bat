@echo off
set IMGUI=imgui
set IMGUI_BACKENDS=%IMGUI%\backends
set IMGUI_SRC=%IMGUI%\imgui.cpp %IMGUI%\imgui_draw.cpp %IMGUI%\imgui_tables.cpp %IMGUI%\imgui_widgets.cpp

cl /EHsc /O2 /std:c++20 /W3 ^
   /I%IMGUI% /I%IMGUI_BACKENDS ^
   main.cpp mem.cpp overlay.cpp esp.cpp aimbot.cpp ^
   %IMGUI_SRC% ^
   %IMGUI_BACKENDS%\imgui_impl_win32.cpp ^
   %IMGUI_BACKENDS%\imgui_impl_dx11.cpp ^
   /Fe:so2external.exe /link d3d11.lib dxgi.lib user32.lib gdi32.lib
if errorlevel 1 ( echo BUILD FAILED & exit /b 1 )
echo BUILD OK: so2external.exe
