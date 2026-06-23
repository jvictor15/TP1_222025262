@echo off
chcp 65001 > nul
setlocal enabledelayedexpansion

:menu
cls
echo ==================================================
echo   ScrumDesk - Gerenciador de Execução (Windows)
echo ==================================================
echo 1) Abrir Interface Web (Frontend)
echo 2) Compilar e Rodar Backend (Release)
echo 3) Compilar e Rodar Backend (Debug)
echo 4) Compilar e Rodar Testes Unitários
echo 5) Gerar Documentação Doxygen
echo 6) Limpar Arquivos Temporários (Clean)
echo 7) Sair
echo ==================================================
set /p opcao="Selecione uma opção (1-7): "

if "%opcao%"=="1" goto frontend
if "%opcao%"=="2" goto backend_release
if "%opcao%"=="3" goto backend_debug
if "%opcao%"=="4" goto testes
if "%opcao%"=="5" goto docs
if "%opcao%"=="6" goto clean
if "%opcao%"=="7" exit
goto menu

:frontend
echo [INFO] Abrindo o Frontend no navegador...
start "" "%~dp0frontend\index.html"
pause
goto menu

:backend_release
echo [BUILD] Compilando Backend (Release)...
cd /d "%~dp0backend"
if not exist "bin\Release" mkdir "bin\Release"
g++ -std=c++14 -Wall -O2 -o bin\Release\app.exe src\dominios.cpp src\entidades.cpp src\servicos.cpp src\apresentacao.cpp src\main.cpp
if %errorlevel% equ 0 (
    echo [OK] Executando backend...
    .\bin\Release\app.exe
) else (
    echo [ERROR] Falha na compilação!
)
pause
goto menu

:backend_debug
echo [BUILD] Compilando Backend (Debug)...
cd /d "%~dp0backend"
if not exist "bin\Debug" mkdir "bin\Debug"
g++ -std=c++14 -Wall -g -o bin\Debug\app.exe src\dominios.cpp src\entidades.cpp src\servicos.cpp src\apresentacao.cpp src\main.cpp
if %errorlevel% equ 0 (
    echo [OK] Executando backend (Debug)...
    .\bin\Debug\app.exe
) else (
    echo [ERROR] Falha na compilação!
)
pause
goto menu

:testes
echo [BUILD] Compilando Testes Unitários...
cd /d "%~dp0backend"
if not exist "bin\Testes" mkdir "bin\Testes"
g++ -std=c++14 -Wall -g -o bin\Testes\testes.exe src\dominios.cpp src\entidades.cpp src\testes.cpp
if %errorlevel% equ 0 (
    echo [OK] Executando testes...
    .\bin\Testes\testes.exe
) else (
    echo [ERROR] Falha na compilação dos testes!
)
pause
goto menu

:docs
echo [DOCS] Gerando documentação Doxygen...
cd /d "%~dp0backend"
if not exist "..\docs\doxygen" mkdir "..\docs\doxygen"
doxygen ..\configs\Doxyfile
echo [OK] Documentação gerada em docs/doxygen/html/index.html
pause
goto menu

:clean
echo [CLEAN] Limpando artefatos...
cd /d "%~dp0backend"
if exist "bin\Release" rmdir /s /q "bin\Release"
if exist "bin\Debug" rmdir /s /q "bin\Debug"
if exist "bin\Testes" rmdir /s /q "bin\Testes"
if exist "obj" rmdir /s /q "obj"
echo [OK] Limpeza completa!
pause
goto menu
