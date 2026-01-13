cmake_minimum_required(VERSION 3.10)
project(TrivialDB_Web)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含头文件目录
include_directories(
    ../../Crow/include  # 这会将Crow库的include路径添加到全局include路径中
    ${CMAKE_CURRENT_SOURCE_DIR}/../TrivialDB-master/src
    ${CMAKE_CURRENT_SOURCE_DIR}/../TrivialDB-master/build/src/parser
)

# 添加TrivialDB的构建目录到库搜索路径中
link_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/../TrivialDB-master/build
    ${CMAKE_CURRENT_SOURCE_DIR}/../TrivialDB-master/build/src/parser
)

# 创建Web服务器可执行文件
add_executable(trivialdb_web
    main.cpp
    db_api.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../TrivialDB-master/src/parser/execute.cpp
)

# 直接链接所有必要的库
target_link_libraries(trivialdb_web
    ${CMAKE_CURRENT_SOURCE_DIR}/../TrivialDB-master/build/libtrivial_db_lib.a
    ${CMAKE_CURRENT_SOURCE_DIR}/../TrivialDB-master/build/src/parser/libsql_parser.a
    stdc++fs
    pthread
)

# 设置输出目录
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR}/bin)
set(LIBRARY_OUTPUT_PATH ${CMAKE_BINARY_DIR}/lib)