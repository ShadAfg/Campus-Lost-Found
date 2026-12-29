@echo off
setlocal
cd /d "%~dp0"

if not exist "campus_lost_found_web.exe" (
  where g++ >nul 2>nul
  if errorlevel 1 (
    if exist "C:\Program Files (x86)\Embarcadero\Dev-Cpp\TDM-GCC-64\bin\g++.exe" (
      set "CXX=C:\Program Files (x86)\Embarcadero\Dev-Cpp\TDM-GCC-64\bin\g++.exe"
    ) else (
      echo No C++ compiler found. Install MinGW or build with CMake; see README.md.
      pause
      exit /b 1
    )
  ) else (
    set "CXX=g++"
  )
  echo Building the C++ web server...
  "%CXX%" -std=c++17 -O2 web_server.cpp Core.cpp -lws2_32 -o campus_lost_found_web.exe
  if errorlevel 1 (
    echo Build failed. See the compiler output above.
    pause
    exit /b 1
  )
)

start "Campus Return Desk" /D "%CD%" "campus_lost_found_web.exe"
timeout /t 2 /nobreak >nul
start "" "http://127.0.0.1:8080"
echo Campus Return Desk is open at http://127.0.0.1:8080
echo Close the server window when you are finished.
