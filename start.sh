#!/bin/bash
# =============================================
#  课程设计项目 - 总编译入口
#  编译全部三个子项目 + 打包输出
# =============================================
set -e

PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"
OUTPUT_DIR="$PROJECT_DIR/output"
QT_INSTALL_DIR="/usr/local/Trolltech/QtEmbedded-4.7.0-arm"

# --------------------------------------------------
# 环境检查
# --------------------------------------------------
echo "=========================================="
echo "  课程设计项目 - 总编译入口"
echo "=========================================="
echo ""
echo "=========================================="
echo "  检查编译依赖环境"
echo "=========================================="

ALL_OK=0

echo -n "  检查 ARM 交叉编译工具链 ... "
for tool in arm-linux-gcc arm-linux-g++ arm-linux-ar arm-linux-strip; do
    if ! command -v "$tool" &>/dev/null; then
        ALL_OK=1
        break
    fi
done
[ "$ALL_OK" -eq 0 ] && echo "已就绪" || echo "未安装"

echo -n "  检查 Qt Embedded SDK ... "
if [ -f "$QT_INSTALL_DIR/bin/qmake" ] && [ -d "$QT_INSTALL_DIR/lib" ]; then
    echo "已就绪 ($QT_INSTALL_DIR)"
else
    echo "未安装"
    ALL_OK=1
fi

echo ""
if [ "$ALL_OK" -ne 0 ]; then
    echo "部分依赖缺失，请先运行: bash deploy_install.sh"
    exit 1
fi
echo "所有依赖已就绪"
echo ""

# 创建输出目录
mkdir -p "$OUTPUT_DIR/8led" "$OUTPUT_DIR/sqlite" "$OUTPUT_DIR/qt"

# 记录开始时间
START_TIME=$(date +%s)

# --------------------------------------------------
# [1/3] 编译 8段逆序流水灯
# --------------------------------------------------
echo "=========================================="
echo "  [1/3] 8段逆序流水灯"
echo "=========================================="
cd "$PROJECT_DIR/8led"
arm-linux-gcc -o led7 led7.c -Wall -O2
cp -f led7 "$OUTPUT_DIR/8led/"
rm -f led7
echo "编译完成: led7"
echo ""
echo "===== 8段逆序流水灯 编译输出 ====="
ls -lh "$OUTPUT_DIR/8led/"
echo "===== 完成 ====="
echo ""

# --------------------------------------------------
# [2/3] 编译 SQLite数据库演示程序
# --------------------------------------------------
echo "=========================================="
echo "  [2/3] SQLite数据库演示程序"
echo "=========================================="
cd "$PROJECT_DIR/sqlite"
arm-linux-gcc -o sqlite_demo \
    sqlite_demo.c main.c sqlite3.c \
    -I. -Wall -O2 -lpthread -ldl
cp -f sqlite_demo "$OUTPUT_DIR/sqlite/"
rm -f sqlite_demo
echo "编译完成: sqlite_demo (ARM)"
echo ""
echo "===== SQLite 编译输出 ====="
ls -lh "$OUTPUT_DIR/sqlite/"
echo "===== 完成 ====="
echo ""

# --------------------------------------------------
# [3/3] 编译 Qt嵌入式LED控制程序
# --------------------------------------------------
echo "=========================================="
echo "  [3/3] Qt嵌入式LED控制程序"
echo "=========================================="
cd "$PROJECT_DIR/qt/8ledtest"
rm -rf build
mkdir -p build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=../../env/toolchain-arm.cmake
make -j4
cd "$PROJECT_DIR/qt/8ledtest"
cp -f 8ledtest "$OUTPUT_DIR/qt/"
rm -rf build
echo "编译完成: 8ledtest"

# 复制驱动到 qt 输出目录
cp -f "$PROJECT_DIR/env/drive/BQA8_leds.ko" "$OUTPUT_DIR/qt/"

# 生成 Qt 板端运行脚本
cat > "$OUTPUT_DIR/qt/qt_run_board.sh" << 'EOF'
#!/bin/sh
# Qt嵌入式LED控制程序 - 开发板运行脚本
echo "===== Qt LED 控制程序 - 开发板启动 ====="

# 1. 加载驱动
DRIVER="./BQA8_leds.ko"
if [ -f "$DRIVER" ]; then
    echo "加载LED驱动: $DRIVER"
    insmod "$DRIVER" 2>/dev/null || echo "  驱动已加载，跳过"
else
    echo "警告: 驱动文件 $DRIVER 未找到"
fi

# 2. 设置 Qt Embedded 环境变量
export USER=root
export TSLIB_TSDEVICE=/dev/touchscreen-1wire
export TSLIB_PLUGINDIR=/usr/lib/ts
export TSLIB_CONFFILE=/etc/ts-mt.conf
export TSLIB_CALIBFILE=/etc/pointercal
export QWS_KEYBOARD=TTY:/dev/tty1
export QWS_MOUSE_PROTO="Tslib MouseMan:/dev/input/mice"
export QWS_DISPLAY=:1
export LD_LIBRARY_PATH=/usr/local/Trolltech/QtEmbedded-4.8.5-arm/lib:/usr/local/lib:$LD_LIBRARY_PATH
export PATH=/bin:/sbin:/usr/bin/:/usr/sbin:/usr/local/bin:$PATH
export HOME=/ TERM=vt102 LANG=zh_CN.UTF-8 LC_CTYPE=zh_CN.utf8

# 3. 运行 Qt 程序（-qws 启动 QWS 服务器）
APP="./8ledtest"
if [ -f "$APP" ]; then
    echo "启动 Qt LED 控制程序..."
    chmod +x "$APP"
    "$APP" -qws
else
    echo "错误: 程序 $APP 未找到"
    exit 1
fi
EOF
chmod +x "$OUTPUT_DIR/qt/qt_run_board.sh"
echo ""
echo "===== Qt 编译输出 ====="
ls -lh "$OUTPUT_DIR/qt/"
echo "===== 完成 ====="
echo ""

# --------------------------------------------------
# 完成：统计耗时 + 生成板端部署脚本 + 打包
# --------------------------------------------------
END_TIME=$(date +%s)
DURATION=$((END_TIME - START_TIME))

echo "=========================================="
echo "  全部编译完成! 耗时: ${DURATION}秒"
echo "=========================================="
echo ""

# 生成板端部署脚本
cat > "$OUTPUT_DIR/deploy_board.sh" << 'EOF'
#!/bin/sh
# A8 试验箱部署脚本 - 加载驱动 + 设置环境
# 将 output/ 目录传到开发板后执行: sh deploy_board.sh
echo "============================================"
echo "  A8 试验箱 - 环境部署"
echo "============================================"

echo "[1/2] 加载 LED 驱动 ..."
insmod ./BQA8_leds.ko 2>/dev/null && echo "  驱动加载完成" || echo "  驱动已加载，跳过"

echo "[2/2] 设置环境变量 ..."
export USER=root
export TSLIB_TSDEVICE=/dev/touchscreen-1wire
export TSLIB_PLUGINDIR=/usr/lib/ts
export TSLIB_CONFFILE=/etc/ts-mt.conf
export TSLIB_CALIBFILE=/etc/pointercal
export QWS_KEYBOARD=TTY:/dev/tty1
export QWS_MOUSE_PROTO="Tslib MouseMan:/dev/input/mice"
export QWS_DISPLAY=:1
export LD_LIBRARY_PATH=/usr/local/Trolltech/QtEmbedded-4.8.5-arm/lib:/usr/local/lib:$LD_LIBRARY_PATH
export PATH=/bin:/sbin:/usr/bin/:/usr/sbin:/usr/local/bin:$PATH
export HOME=/ TERM=vt102 LANG=zh_CN.UTF-8 LC_CTYPE=zh_CN.utf8

echo ""
echo "============================================"
echo "  部署完成！可用程序:"
echo "    8段逆序流水灯:  cd 8led    && ./led7"
echo "    SQLite数据库:    cd sqlite && ./sqlite_demo"
echo "    Qt LED控制:      cd qt     && sh qt_run_board.sh"
echo "============================================"
EOF
chmod +x "$OUTPUT_DIR/deploy_board.sh"

# 显示输出目录
echo "===== 输出目录结构 (output/) ====="
find "$OUTPUT_DIR" -type f | sed "s|$PROJECT_DIR/||"
echo ""

# 打包
cd "$PROJECT_DIR"
tar -czf output.tar.gz -C "$(dirname "$OUTPUT_DIR")" "$(basename "$OUTPUT_DIR")"
echo "打包完成: output.tar.gz ($(ls -lh output.tar.gz | awk '{print $5}'))"
echo ""
echo "===== 所有任务完成! ====="
