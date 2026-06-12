cmake_minimum_required(VERSION 3.20.0)

project(8ledtest)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找Qt4组件
find_package(Qt4 REQUIRED QtCore QtGui)
include(${QT_USE_FILE})
add_definitions(${QT_DEFINITIONS})

include_directories(${QT_INCLUDES})
include_directories(${CMAKE_CURRENT_BINARY_DIR})

# 可执行文件输出到项目根目录
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR})

# MOC处理 (myled.h 包含 Q_OBJECT)
QT4_WRAP_CPP(MOC_SRCS myled.h)

# UIC处理 (myled.ui Qt Designer 表单)
QT4_WRAP_UI(UI_SRCS myled.ui)

# 源文件
set(SRCS
    main.cpp
    myled.cpp
)

# 添加可执行文件
add_executable(8ledtest ${SRCS} ${MOC_SRCS} ${UI_SRCS})

# 链接Qt库
target_link_libraries(8ledtest ${QT_LIBRARIES})
