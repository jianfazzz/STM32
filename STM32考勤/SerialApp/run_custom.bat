@echo off
chcp 65001 >nul
title 串口数据采集软件 V3.0 - 自定义数据列

echo ========================================
echo     串口数据采集软件 V3.0
echo ========================================
echo 特点：用户可自定义数据列
echo 固定列：序号、时间
echo 数据列：用户自定义
echo 格式示例: $值1,值2,值3,...#
echo ========================================
echo.

REM 检查Python
python --version >nul 2>&1
if errorlevel 1 (
    echo 错误: 未找到Python!
    echo 请安装Python 3.6或更高版本
    pause
    exit
)

REM 检查库
echo 检查必要的Python库...

python -c "import serial" 2>nul
if errorlevel 1 (
    echo 安装pyserial库...
    pip install pyserial
)

echo.
echo 启动应用程序...
echo ========================================
echo.

python serial_app_custom.py

if errorlevel 1 (
    echo.
    echo 应用程序启动失败!
    pause
)