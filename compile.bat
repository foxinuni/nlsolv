@echo off
setlocal enabledelayedexpansion

:: Check for available compilers
set "COMPILER="
set "COMPILER_FLAGS="
set "OUTPUT_FLAG="
set "OBJ_EXT="

:: Check for MSVC (cl.exe)
where cl.exe >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    set "COMPILER=cl.exe"
    set "COMPILER_FLAGS=/std:c++17 /EHsc /Od /Zi /MDd"
    set "OUTPUT_FLAG=/Fe:"
    set "OBJ_EXT=obj"
    goto :found_compiler
)

:: Check for g++
where g++ >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    set "COMPILER=g++"
    set "COMPILER_FLAGS=-std=c++17 -g -O0"
    set "OUTPUT_FLAG=-o "
    set "OBJ_EXT=o"
    goto :found_compiler
)

:: Check for clang++
where clang++ >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    set "COMPILER=clang++"
    set "COMPILER_FLAGS=-std=c++17 -g -O0"
    set "OUTPUT_FLAG=-o "
    set "OBJ_EXT=o"
    goto :found_compiler
)

echo No suitable C++ compiler found. Please install MSVC, G++, or Clang++.
exit /b 1

:found_compiler
echo Using compiler: %COMPILER%

:: Create obj directory if it doesn't exist
if not exist obj mkdir obj

:: Compile all source files
set "SOURCES="
set "OBJECTS="
for /r src %%f in (*.cpp) do (
    set "SOURCES=!SOURCES! "%%f""
    set "OBJ_FILE=obj\%%~nf.!OBJ_EXT!"
    set "OBJECTS=!OBJECTS! "!OBJ_FILE!""
    echo Compiling: %%~nxf
    %COMPILER% %COMPILER_FLAGS% -I"src" -c "%%f" %OUTPUT_FLAG%"!OBJ_FILE!"
    if !ERRORLEVEL! neq 0 goto :error
)

:: Link everything
echo Linking...
%COMPILER% %COMPILER_FLAGS% %OBJECTS% %OUTPUT_FLAG%nlsolv.exe
if %ERRORLEVEL% neq 0 goto :error

echo Build successful!
exit /b 0

:error
echo Build failed!
exit /b 1
