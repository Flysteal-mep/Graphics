cmake_minimum_required(VERSION 3.28 FATAL_ERROR)
project(Graphics VERSION 0.0.0 LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_subdirectory(libs)


file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")
add_executable(Software "${SRC_FILES}")

target_include_directories(Software PUBLIC "${CMAKE_SOURCE_DIR}/include")
target_include_directories(Software PRIVATE "${CMAKE_SOURCE_DIR}/src")

target_link_options(Software PRIVATE -static-libstdc++ -static-libgcc)
target_link_libraries(Software PRIVATE projectLibs)


if(DEFINED OUTPUT_NAME)
    set_target_properties(Software PROPERTIES OUTPUT_NAME ${OUTPUT_NAME})
endif()
