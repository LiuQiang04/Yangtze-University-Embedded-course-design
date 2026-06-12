# 用于ARM交叉编译Qt 4.7.0的CMake工具链文件

# 1. CMAKE_SYSTEM_NAME是目标系统的名称
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR arm)

# 2. CMAKE_C_COMPILER和CMAKE_CXX_COMPILER是交叉编译器
#    工具链提取自 arm-linux-gcc-4.5.1-v6-vfp-20120301.tgz，解压到 /
set(TOOLCHAIN_PATH /opt/FriendlyARM/toolschain/4.5.1)
set(CMAKE_C_COMPILER ${TOOLCHAIN_PATH}/bin/arm-linux-gcc)
set(CMAKE_CXX_COMPILER ${TOOLCHAIN_PATH}/bin/arm-linux-g++)

# 3. CMAKE_FIND_ROOT_PATH指定目标环境的根目录
#    Qt SDK 提取自 QT4.7.0.tar.gz，部署在 /usr/local/Trolltech/QtEmbedded-4.7.0-arm/
set(QT_SRC_PATH /usr/local/Trolltech/QtEmbedded-4.7.0-arm)
set(CMAKE_FIND_ROOT_PATH ${QT_SRC_PATH})

# 4. CMAKE_FIND_ROOT_PATH_MODE_*控制CMAKE_FIND_ROOT_PATH的使用方式
#    这里强制CMake仅在目标环境中搜索库/头文件
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

# 5. 设置Qt特定变量，为FindQt4.cmake提供明确的提示
set(QT_QMAKE_EXECUTABLE ${QT_SRC_PATH}/bin/qmake)
set(QT_MOC_EXECUTABLE ${QT_SRC_PATH}/bin/moc)
set(QT_RCC_EXECUTABLE ${QT_SRC_PATH}/bin/rcc)
set(QT_UIC_EXECUTABLE ${QT_SRC_PATH}/bin/uic)

# 设置Qt组件的明确路径以帮助FindQt4.cmake
set(QT_INCLUDE_DIR ${QT_SRC_PATH}/include)
set(QT_QTCORE_INCLUDE_DIR ${QT_SRC_PATH}/include/QtCore)
set(QT_QTGUI_INCLUDE_DIR ${QT_SRC_PATH}/include/QtGui)
set(QT_LIBRARY_DIR ${QT_SRC_PATH}/lib)
set(QT_MKSPECS_DIR ${QT_SRC_PATH}/mkspecs/qws/linux-arm-g++)

# 设置一个变量，如果需要可以在主CMakeLists.txt中使用
set(CROSS_COMPILE_ARM_QT_CONFIGURED TRUE)
