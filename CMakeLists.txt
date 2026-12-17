cmake_minimum_required(VERSION 3.16)
project(final_project LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(libwebsockets REQUIRED)

add_executable(node_agent src/node/node.c src/node/service/central_agent.c src/node/service/node_listener.c)

target_include_directories(node_agent PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/src ${CMAKE_CURRENT_SOURCE_DIR}/packages)

target_link_libraries(node_agent PRIVATE websockets)



