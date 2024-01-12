cmake_minimum_required(VERSION 3.6.0)

include_directories(
        interface
        jscore
        quickjs
        utility
)

set(
        INTERFACE_SOURCE
        interface/JSInterface.cpp
        interface/JSContext.cpp
        interface/JSRuntime.cpp
        interface/JSObject.cpp
)

set(
        JSCORE_SOURCE
        jscore/QJSContext.cpp
        jscore/QJSRuntime.cpp
        jscore/QJSValue.cpp
        jscore/QJSCache.cpp
        jscore/QJSClass.cpp
        jscore/QJSRecycler.cpp
)

set(
        UTILITY_SOURCE
        utility/JNICache.cpp
        utility/JNIClass.cpp
        utility/JNIMethod.cpp
        utility/JNIVariable.cpp
        utility/JNIUtility.cpp
        utility/JNIRecycler.cpp
)

set(
        QUICKJS_SOURCE
        quickjs/cutils.c
        quickjs/libbf.c
        quickjs/libregexp.c
        quickjs/libunicode.c
        quickjs/quickjs.c
)


add_definitions(-DCONFIG_VERSION="2021-03-27")
message("${CONFIG_VERSION}")
add_definitions(-DCONFIG_BIGNUM)
add_definitions(-D_GNU_SOURCE)
add_definitions(-DCONFIG_CC="gcc")
add_definitions(-DCONFIG_PREFIX="/usr/local")

add_library(
        quickjs
        SHARED
        ${INTERFACE_SOURCE}
        ${JSCORE_SOURCE}
        ${QUICKJS_SOURCE}
        ${UTILITY_SOURCE}
)

find_library(
        log-lib
        log)

target_link_libraries(
        quickjs
        ${log-lib}
)


set_target_properties(
        quickjs
        PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../../libs/${CMAKE_ANDROID_ARCH_ABI}/
)