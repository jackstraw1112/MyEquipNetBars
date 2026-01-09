# 设置项目所需的最低CMake版本要求
cmake_minimum_required(VERSION 3.20)

# 设置C++标准版本
set(CMAKE_CXX_STANDARD 20)

# 设置CMake项目的名称
project(MyEquipNetBars)

# 设置C++编译器标志，添加UTF-8编码支持
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /utf-8")

# 根据操作系统平台设置Qt目录路径
if(WIN32)
    set(QT_DIR "C:/Qt/Qt5.12.12/5.12.12/msvc2017_64")
else ()
    set(QT_DIR "/usr/local/bin/Qt5.9.0/bin/gcc_64")
endif ()

# 用于指定CMake查找包和库的前缀路径
set(CMAKE_PREFIX_PATH ${QT_DIR})

# 设置Qt关联编译
set(CMAKE_AUTOMOC ON)   # 启用CMake的自动MOC（Meta-Object Compiler）功能
set(CMAKE_AUTORCC ON)   # 启用CMake的自动RCC（Resource Compiler）功能
set(CMAKE_AUTOUIC ON)   # 启用CMake的自动UIC（User Interface Compiler）功能

# 将当前源码目录添加到头文件搜索路径中
include_directories(${CMAKE_CURRENT_SOURCE_DIR}
)

# 查找并加载Qt5框架的指定组件
find_package(Qt5 COMPONENTS
        Core
        Gui
        Widgets
        Charts
        PrintSupport
        REQUIRED)

# 收集当前源码目录下的所有类型文件
file(GLOB all_type_files
        ${CMAKE_CURRENT_SOURCE_DIR}/*.h     # 筛选头文件
        ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp   # 筛选源文件
        ${CMAKE_CURRENT_SOURCE_DIR}/*.ui    # 筛选Qt界面
)

# 测试-打印对象值
# message(${all_type_files})

# 创建名为MyEquipNetBars的可执行文件目
add_executable(MyEquipNetBars ${all_type_files}
)

# 为目标可执行文件链接Qt5库
target_link_libraries(MyEquipNetBars
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::Charts
        Qt5::PrintSupport
)

# 根据不同操作系统和处理器架构设置目标库的输出目录
if (${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    if (${CMAKE_HOST_SYSTEM_PROCESSOR} STREQUAL "x86_64")
        set_target_properties(${PROJECT_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../../../bin_linux_x86_64/lib")
    elseif (${CMAKE_HOST_SYSTEM_PROCESSOR} STREQUAL "AMD64")
        set_target_properties(${PROJECT_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../../../bin_linux_x86_64/lib")
    elseif (${CMAKE_HOST_SYSTEM_PROCESSOR} STREQUAL "ARM64")
        set_target_properties(${PROJECT_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../../../bin_linux_arm64/lib")
    else ()
        set_target_properties(${PROJECT_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../../../bin_linux_loongarch64/lib")
    endif ()
elseif (${CMAKE_SYSTEM_NAME} STREQUAL "Windows")
    # Windows系统下，可执行文件和动态库的输出设置
    set_target_properties(${PROJECT_NAME} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../bin"               # EXE和DLL输出目录
    )
    # 如果是静态库，才设置lib输出目录
    if(TARGET MyEquipNetBars)
        get_target_property(current_target_type MyEquipNetBars TYPE)
        if(current_target_type STREQUAL "STATIC_LIBRARY")
            set_target_properties(${PROJECT_NAME} PROPERTIES
                    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../lib"       # lib输出目录
            )
        endif()
    endif()
endif ()