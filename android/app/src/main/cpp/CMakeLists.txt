cmake_minimum_required(VERSION 3.22.1)
project(KeyhuntAndroid C CXX)

set(KEYHUNT_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../../../..")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)

# Architecture specific optimizations
if(ANDROID_ABI STREQUAL "arm64-v8a")
    add_compile_options(-O3 -ffast-math -ftree-vectorize -flto -march=armv8-a+simd -Wall -Wextra -Wno-deprecated-copy -Wno-unused-parameter)
elseif(ANDROID_ABI STREQUAL "x86_64")
    add_compile_options(-O3 -ffast-math -ftree-vectorize -mssse3 -Wall -Wextra -Wno-deprecated-copy -Wno-unused-parameter)
else()
    add_compile_options(-O3 -ffast-math -ftree-vectorize -Wall -Wextra -Wno-deprecated-copy -Wno-unused-parameter)
endif()

include_directories(
    ${KEYHUNT_ROOT}
    ${KEYHUNT_ROOT}/base58
    ${KEYHUNT_ROOT}/bloom
    ${KEYHUNT_ROOT}/oldbloom
    ${KEYHUNT_ROOT}/rmd160
    ${KEYHUNT_ROOT}/hash
    ${KEYHUNT_ROOT}/secp256k1
    ${KEYHUNT_ROOT}/sha3
    ${KEYHUNT_ROOT}/xxhash
)

# 1. Build the standalone native engine as an executable (.so packageable in APK)
add_executable(keyhunt_bin
    ${KEYHUNT_ROOT}/keyhunt.cpp
    ${KEYHUNT_ROOT}/base58/base58.c
    ${KEYHUNT_ROOT}/rmd160/rmd160.c
    ${KEYHUNT_ROOT}/hash/ripemd160.cpp
    ${KEYHUNT_ROOT}/hash/ripemd160_sse.cpp
    ${KEYHUNT_ROOT}/hash/sha256.cpp
    ${KEYHUNT_ROOT}/hash/sha256_sse.cpp
    ${KEYHUNT_ROOT}/bloom/bloom.cpp
    ${KEYHUNT_ROOT}/oldbloom/bloom.cpp
    ${KEYHUNT_ROOT}/xxhash/xxhash.c
    ${KEYHUNT_ROOT}/util.c
    ${KEYHUNT_ROOT}/secp256k1/Int.cpp
    ${KEYHUNT_ROOT}/secp256k1/Point.cpp
    ${KEYHUNT_ROOT}/secp256k1/SECP256K1.cpp
    ${KEYHUNT_ROOT}/secp256k1/IntMod.cpp
    ${KEYHUNT_ROOT}/secp256k1/Random.cpp
    ${KEYHUNT_ROOT}/secp256k1/IntGroup.cpp
    ${KEYHUNT_ROOT}/sha3/sha3.c
    ${KEYHUNT_ROOT}/sha3/keccak.c
)

set_target_properties(keyhunt_bin PROPERTIES
    OUTPUT_NAME "keyhunt_bin"
    PREFIX "lib"
    SUFFIX ".so"
)

target_link_libraries(keyhunt_bin m log)

# 2. Build the JNI support library for real-time hardware & stats inspection
add_library(keyhunt_jni SHARED
    keyhunt_jni.cpp
)

target_link_libraries(keyhunt_jni log)
