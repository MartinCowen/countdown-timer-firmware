echo off
rem Checks to prevent accidentally running inside Cube where it would delete critical files requiring a reinstall
rem deletes files which are generated in the build reducing Cube folder to 5% of their size
set /A found=0
where /q /r %cd% crt0.o && set found=1 || set found=0
if %found%==0 (
del /s /q *.o
del /s /q *.d
del /s /q *.su
del /s /q *.map
del /s /q *.list
del /s /q *.mk
del /s /q makefile
del /s /q *.bin
del /s /q *.elf
del /s /q *.cyclo
) else (
echo on
echo Do not run inside Cube, only in Windows Explorer! No files were deleted.
)
pause