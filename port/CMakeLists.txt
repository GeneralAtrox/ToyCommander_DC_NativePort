# Toy Commander native port: 32-bit x86 Windows (see PORT_PLAN.md). Configure with tools/build.py, which first
# runs tools/gen_port.py (game.h, stubs, dispatch table) into build/gen.
cmake_minimum_required(VERSION 3.24)
project(ToyCommanderPort C)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
  message(FATAL_ERROR "The port is 32-bit x86 for now (guest pointers are host pointers): use the x86 toolchain.")
endif()

set(TC_DECOMP "${CMAKE_CURRENT_SOURCE_DIR}/../decomp" CACHE PATH "The TC decomp workspace (read-only)")
set(TC_GEN "${CMAKE_CURRENT_SOURCE_DIR}/build/gen" CACHE PATH "tools/gen_port.py output")

include("${TC_GEN}/readable_files.cmake") # TC_READABLE: game code only unless gen_port.py --engine
file(GLOB TC_GENERATED CONFIGURE_DEPENDS "${TC_GEN}/stubs_*.c" "${TC_GEN}/dispatch_*.c")
file(GLOB PORT_PLATFORM CONFIGURE_DEPENDS src/platform/*.c) # the SDK replacement (gen_port.py skips their stubs)
set(PORT_SOURCES src/main.c src/port_log.c src/port_stub.c src/guest_mem.c src/gdi.c src/dispatch.c src/sh4_rt.c
    src/hw.c src/port_libm.c src/host.c)

# The judge's flags for readable C (core/readable_check.py C_FLAGS, /O1): the port compiles exactly what was verified.
set(TC_C_FLAGS /fp:strict /arch:SSE2 /W4 /WX /O1)
# A checked build (tools/build.py --checked, its own build folder): no optimisation and run-time stack checks, which
# stop the run naming a local that a callee wrote past (an undersized stack buffer).
option(PORT_CHECKED "unoptimised build with /RTC1 stack checks" OFF)
if(PORT_CHECKED)
  set(TC_C_FLAGS /fp:strict /arch:SSE2 /W4 /WX /Od /RTC1)
endif()

add_library(tc_readable STATIC ${TC_READABLE})
target_include_directories(tc_readable BEFORE PRIVATE "${TC_GEN}/include" "${TC_DECOMP}/readable/include"
                           src/runtime)
target_compile_options(tc_readable PRIVATE ${TC_C_FLAGS} /TC)
set_property(TARGET tc_readable PROPERTY C_STANDARD 11)

add_executable(port ${PORT_SOURCES} ${PORT_PLATFORM} ${TC_GENERATED})
target_include_directories(port BEFORE PRIVATE "${TC_GEN}/include" "${TC_DECOMP}/readable/include" src src/runtime)
target_compile_options(port PRIVATE ${TC_C_FLAGS} /TC)
set_property(TARGET port PROPERTY C_STANDARD 11)
target_link_libraries(port PRIVATE tc_readable legacy_stdio_definitions)
target_link_options(port PRIVATE /WX /LARGEADDRESSAWARE /NXCOMPAT /DYNAMICBASE:NO /BASE:0x5a000000
                    /MAP:${CMAKE_CURRENT_BINARY_DIR}/port.map /STACK:8388608)
