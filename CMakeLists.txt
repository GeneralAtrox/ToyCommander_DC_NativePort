cmake_minimum_required(VERSION 3.24)
project(ToyCommanderTools LANGUAGES CXX)

add_library(toy_ghq_core src/ghq_archive.cpp src/ghq_decode.cpp)
target_include_directories(toy_ghq_core PUBLIC src)
target_compile_features(toy_ghq_core PUBLIC cxx_std_20)
add_executable(toy_ghq src/main.cpp)
target_link_libraries(toy_ghq PRIVATE toy_ghq_core)
if(MSVC)
  target_compile_options(toy_ghq_core PRIVATE /W4 /permissive- /utf-8)
  target_compile_options(toy_ghq PRIVATE /W4 /permissive- /utf-8)
endif()

option(TOY_BUILD_MODEL_TOOLS "Build model exporter using the installed Lodoss PVR decoder" OFF)
if(TOY_BUILD_MODEL_TOOLS)
  set(LODOSS_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../Lodoss" CACHE PATH "Existing C++ Dreamcast texture tools")
  add_executable(toy_model src/model_main.cpp src/model_read.cpp src/model_export.cpp)
  target_compile_features(toy_model PRIVATE cxx_std_23)
  target_compile_options(toy_model PRIVATE /W4 /permissive- /utf-8)
  target_include_directories(toy_model PRIVATE "${LODOSS_ROOT}/port/src/setup" "${LODOSS_ROOT}/port/include")
  target_link_libraries(toy_model PRIVATE toy_ghq_core
    "${LODOSS_ROOT}/build/port/port/Release/lodoss_setup_core.lib"
    "${LODOSS_ROOT}/build/port/port/Release/lodoss_boot_core.lib"
    "${LODOSS_ROOT}/.tools/vcpkg/packages/zlib_x64-windows/lib/z.lib" Normaliz)
  add_custom_command(TARGET toy_model POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${LODOSS_ROOT}/.tools/vcpkg/packages/zlib_x64-windows/bin/z.dll" "$<TARGET_FILE_DIR:toy_model>")
endif()
