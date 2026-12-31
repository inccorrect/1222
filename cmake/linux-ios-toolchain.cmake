# Linux host -> iOS arm64 dylib. Needs clang, lld (ld64.lld), llvm-libtool-darwin on PATH
# and an iOS SDK directory given as IOS_SDK_PATH (cache variable or environment variable).

if(NOT DEFINED IOS_SDK_PATH AND DEFINED ENV{IOS_SDK_PATH})
  set(IOS_SDK_PATH "$ENV{IOS_SDK_PATH}")
endif()
if(NOT IOS_SDK_PATH OR NOT IS_DIRECTORY "${IOS_SDK_PATH}")
  message(FATAL_ERROR "IOS_SDK_PATH must point to an iPhoneOS*.sdk directory")
endif()

set(_ios_min 14.0)
set(_ios_triple "arm64-apple-ios${_ios_min}")

set(CMAKE_SYSTEM_NAME iOS)
set(CMAKE_SYSTEM_PROCESSOR arm64)
set(CMAKE_OSX_SYSROOT "${IOS_SDK_PATH}" CACHE PATH "" FORCE)
set(CMAKE_OSX_ARCHITECTURES arm64 CACHE STRING "" FORCE)
set(CMAKE_OSX_DEPLOYMENT_TARGET "${_ios_min}" CACHE STRING "" FORCE)

set(CMAKE_C_COMPILER clang)
set(CMAKE_CXX_COMPILER clang++)
set(CMAKE_ASM_COMPILER clang)
set(CMAKE_C_COMPILER_TARGET "${_ios_triple}")
set(CMAKE_CXX_COMPILER_TARGET "${_ios_triple}")
set(CMAKE_ASM_COMPILER_TARGET "${_ios_triple}")

set(CMAKE_CXX_FLAGS_INIT "-stdlib=libc++")
set(CMAKE_EXE_LINKER_FLAGS_INIT "-fuse-ld=lld")
set(CMAKE_MODULE_LINKER_FLAGS_INIT "-fuse-ld=lld")
set(CMAKE_SHARED_LINKER_FLAGS_INIT "-fuse-ld=lld -Wl,-adhoc_codesign")

set(CMAKE_AR llvm-ar CACHE FILEPATH "" FORCE)
set(CMAKE_RANLIB llvm-ranlib CACHE FILEPATH "" FORCE)
set(CMAKE_LIBTOOL llvm-libtool-darwin CACHE FILEPATH "" FORCE)
set(CMAKE_INSTALL_NAME_TOOL llvm-install-name-tool CACHE FILEPATH "" FORCE)
set(CMAKE_LIPO llvm-lipo CACHE FILEPATH "" FORCE)

# The compiler check must not try to link and run an executable for the device.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
