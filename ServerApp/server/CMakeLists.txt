cmake_minimum_required(VERSION 3.2)

set(This PublicChatServer)
project(${This} VERSION 1.0.0)

set(INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include)
set(SRC_DIR ${PROJECT_SOURCE_DIR}/source)

file(GLOB SERVER_SOURCECS
    ${INCLUDE_DIR}/*.h
    ${SRC_DIR}/*.cpp
    )
	
# создать выходной файл EXE
add_executable(${This} ${SERVER_SOURCECS})
set_target_properties(${This} PROPERTIES FOLDER Applications)
target_link_libraries(${This} PUBLIC socket_lib)

if ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC")
    set_target_properties(${This} PROPERTIES COMPILE_OPTIONS -W3)
else()
    set_target_properties(${This} PROPERTIES COMPILE_OPTIONS -Wpedantic -Wall -Wextra)
endif()