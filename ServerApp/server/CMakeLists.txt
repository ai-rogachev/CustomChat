cmake_minimum_required(VERSION 3.2)

set(This PublicChatServer)
project(${This} VERSION 1.0.0)

set(INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include)
set(SRC_DIR ${PROJECT_SOURCE_DIR}/source)
set(EXTERN_INCLUDE_DIR ${PROJECT_SOURCE_DIR}/../extern)

file(GLOB SERVER_SOURCECS
    ${INCLUDE_DIR}/*.h
    ${SRC_DIR}/*.cpp
    ${INCLUDE_DIR}/command/*.h
    ${SRC_DIR}/command/*.cpp
    ${INCLUDE_DIR}/requests/*.h
    ${SRC_DIR}/requests/*.cpp
    ${INCLUDE_DIR}/responses/*.h
    ${SRC_DIR}/responses/*.cpp
    )
	
# создать выходной файл EXE
add_executable(${This} ${SERVER_SOURCECS})

set_target_properties(${This} 
    PROPERTIES FOLDER Applications
    INCLUDE_DIRECTORIES "${EXTERN_INCLUDE_DIR}/rapidjson/include;${INCLUDE_DIR};${INCLUDE_DIR}/command;${INCLUDE_DIR}/responses;${INCLUDE_DIR}/requests;${EXTERN_INCLUDE_DIR}"
    )
	
target_link_libraries(${This} PUBLIC socket_lib)

if ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC")
    set_target_properties(${This} PROPERTIES COMPILE_OPTIONS -W3)
else()
    set_target_properties(${This} PROPERTIES COMPILE_OPTIONS -Wpedantic -Wall -Wextra)
endif()