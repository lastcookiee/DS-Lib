@echo off
REM DS-Lib Build Script for Windows
REM Custom Data Structure Library

echo.
echo DS-Lib Build System (Windows)
echo =====================================
echo.

REM Check if g++ is available
g++ --version >nul 2>&1
if errorlevel 1 (
    echo Error: g++ compiler not found!
    echo Please install MinGW or another C++ compiler and add it to PATH.
    pause
    exit /b 1
)

REM Display help if requested
if "%1"=="help" (
    echo Available commands:
    echo   build.bat          - Build release version
    echo   build.bat debug    - Build debug version
    echo   build.bat clean    - Clean build files
    echo   build.bat run      - Build and run demo
    echo   build.bat test     - Test compilation of headers
    echo   build.bat help     - Show this help
    echo.
    pause
    exit /b 0
)

REM Clean build files
if "%1"=="clean" (
    echo Cleaning build files...
    if exist demo.exe del demo.exe
    if exist demo_debug.exe del demo_debug.exe
    if exist *.o del *.o
    echo Clean complete!
    pause
    exit /b 0
)

REM Test header compilation
if "%1"=="test" (
    echo Testing header compilation...
    echo Testing main demo compilation...
    g++ -std=c++11 -Wall -Wextra -I. -fsyntax-only src\main.cpp
    if errorlevel 1 (
        echo Header compilation test failed!
        pause
        exit /b 1
    )
    echo All headers compile successfully!
    pause
    exit /b 0
)

REM Build debug version
if "%1"=="debug" (
    echo Building DS-Lib Demo Application (Debug)...
    echo Compiler: g++
    echo Flags: -std=c++11 -Wall -Wextra -g -DDEBUG -I.
    g++ -std=c++11 -Wall -Wextra -g -DDEBUG -I. -o demo_debug.exe src\main.cpp
    if errorlevel 1 (
        echo Build failed!
        pause
        exit /b 1
    )
    echo Debug build complete! Run 'demo_debug.exe' to start the demo.
    pause
    exit /b 0
)

REM Build and run
if "%1"=="run" (
    echo Building and running DS-Lib Demo...
    g++ -std=c++11 -Wall -Wextra -O2 -I. -o demo.exe src\main.cpp
    if errorlevel 1 (
        echo Build failed!
        pause
        exit /b 1
    )
    echo Build complete! Starting demo...
    echo.
    demo.exe
    pause
    exit /b 0
)

REM Default: build release version
echo Building DS-Lib Demo Application (Release)...
echo Compiler: g++
echo Flags: -std=c++11 -Wall -Wextra -O2 -I.
g++ -std=c++11 -Wall -Wextra -O2 -I. -o demo.exe src\main.cpp

if errorlevel 1 (
    echo.
    echo Build failed! Please check the error messages above.
    pause
    exit /b 1
)

echo.
echo Build complete! 
echo.
echo You can now run:
echo   demo.exe              - Run the interactive demo
echo   build.bat run         - Build and run immediately
echo   build.bat debug       - Build debug version
echo   build.bat clean       - Clean build files
echo   build.bat help        - Show help
echo.
pause