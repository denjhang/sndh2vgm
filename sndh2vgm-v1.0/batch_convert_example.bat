@echo off
REM Batch conversion example for Windows
REM Convert all SNDH/SND files in current directory

echo SNDH to VGM Batch Converter
echo =============================
echo.

set count=0
for %%f in (*.snd *.sndh) do (
    set /a count+=1
    echo Converting: %%f
    sndh2vgm.exe "%%f" "%%~nf.vgm"
    echo.
)

echo.
echo Conversion complete! Converted %count% files.
pause
