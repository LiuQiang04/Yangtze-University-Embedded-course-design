#!/bin/bash
# =============================================
#  项目依赖部署脚本
#  安装 ARM 交叉编译工具链 + Qt Embedded SDK
#  在 Docker 或 Linux 交叉编译环境中运行
#  从 env/ 中的压缩包提取，而非复制已解压的文件夹
# =============================================
set -e

PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"
ENV_DIR="$PROJECT_DIR/env"
QT_INSTALL_DIR="/usr/local/Trolltech/QtEmbedded-4.7.0-arm"
TOOLCHAIN_INSTALL_DIR="/opt"

# 压缩包路径
TOOLCHAIN_TGZ="$ENV_DIR/arm-linux-gcc-4.5.1-v6-vfp-20120301.tgz"
QT_TGZ="$ENV_DIR/QT4.7.0.tar.gz"

echo "=========================================="
echo "  课程设计项目 - 依赖部署"
echo "=========================================="
echo ""

# --------------------------------------------------
# 1. 部署 ARM 交叉编译工具链
# --------------------------------------------------
echo "[1/3] 部署 ARM 交叉编译工具链 ..."
if [ -f "$TOOLCHAIN_TGZ" ]; then
    echo "  从压缩包提取: $TOOLCHAIN_TGZ"
    tar -xzf "$TOOLCHAIN_TGZ" -C /
    TOOLCHAIN_DIR="$TOOLCHAIN_INSTALL_DIR/FriendlyARM/toolschain/4.5.1"
    echo "  工具链目录: $TOOLCHAIN_DIR"

    for tool in gcc g++ ar strip ld objcopy objdump nm ranlib size strings c++ cpp addr2line; do
        src="$TOOLCHAIN_DIR/bin/arm-linux-$tool"
        dst="/usr/local/bin/arm-linux-$tool"
        if [ -f "$src" ]; then
            ln -sf "$src" "$dst"
        fi
    done
    echo "  ARM 交叉编译工具链部署完成"
else
    echo "  WARNING: $TOOLCHAIN_TGZ 不存在，跳过工具链部署"
    echo "  请确保 env/arm-linux-gcc-4.5.1-v6-vfp-20120301.tgz 存在"
fi

# --------------------------------------------------
# 2. 部署 Qt Embedded SDK
# --------------------------------------------------
echo ""
echo "[2/3] 部署 Qt Embedded 4.7.0 ARM SDK ..."
if [ -f "$QT_TGZ" ]; then
    echo "  从压缩包提取: $QT_TGZ"
    rm -rf "$QT_INSTALL_DIR"
    mkdir -p "$QT_INSTALL_DIR"
    tar -xzf "$QT_TGZ" --strip-components=1 -C "$QT_INSTALL_DIR"
    # 确保 Qt 工具可执行（tar 可能丢失执行权限）
    chmod +x "$QT_INSTALL_DIR/bin/"*
    echo "  Qt SDK -> $QT_INSTALL_DIR"
    echo "  qmake: $QT_INSTALL_DIR/bin/qmake"
    echo "  mkspecs: $QT_INSTALL_DIR/mkspecs (已包含)"
else
    echo "  WARNING: $QT_TGZ 不存在，跳过 Qt SDK 部署"
    echo "  请确保 env/QT4.7.0.tar.gz 存在"
fi

# --------------------------------------------------
# 3. 验证部署结果
# --------------------------------------------------
echo ""
echo "[3/3] 验证部署结果 ..."
echo ""

check_ok=0

echo -n "  arm-linux-gcc  ... "
if command -v arm-linux-gcc &>/dev/null; then
    echo "OK ($(arm-linux-gcc --version 2>&1 | head -1))"
else
    echo "FAIL"
    check_ok=1
fi

echo -n "  arm-linux-g++  ... "
if command -v arm-linux-g++ &>/dev/null; then
    echo "OK ($(arm-linux-g++ --version 2>&1 | head -1))"
else
    echo "FAIL"
    check_ok=1
fi

echo -n "  Qt qmake      ... "
if command -v "$QT_INSTALL_DIR/bin/qmake" &>/dev/null; then
    echo "OK ($($QT_INSTALL_DIR/bin/qmake --version 2>&1 | head -1))"
else
    echo "FAIL"
    check_ok=1
fi

echo -n "  Qt mkspecs    ... "
if [ -d "$QT_INSTALL_DIR/mkspecs/qws/linux-arm-g++" ]; then
    echo "OK"
else
    echo "WARNING (CMake 方式不受影响)"
fi

echo ""
if [ "$check_ok" -eq 0 ]; then
    echo "=========================================="
    echo "  所有依赖部署完成!"
    echo "  现在可以运行 bash start.sh 编译项目"
    echo "=========================================="
else
    echo "=========================================="
    echo "  部分依赖部署失败，请检查 env/ 目录"
    echo "=========================================="
    exit 1
fi
