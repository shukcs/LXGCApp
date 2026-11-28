#==========================================================================
# CMake 交叉编译工具链: Qt 5.11.3 for Android ARMv7 + NDK r11c(GCC 4.9)
#
# 用法:
#   cmake -DCMAKE_TOOLCHAIN_FILE=cmake/android-r11c.toolchain.cmake ..
#
# 说明:
#   NDK r11c 没有 <ndk>/build/cmake/android.toolchain.cmake, 且在 64 位 Windows
#   主机上 CMake 自带的 Android NDK 探测会去找 .../prebuilt/windows-x86_64,
#   而 r11c 只有 .../prebuilt/windows, 因此这里不启用 CMake 的 Android 平台模块,
#   直接用 Linux 平台的 ELF/.so 语义 + 显式指定 GCC 交叉编译器,
#   并自行定义 ANDROID(供项目里 if(ANDROID) 与 androiddeployqt 打包段使用)。
#==========================================================================

set(VG_ANDROID_NDK_ROOT "$ENV{ANDROID_NDK_ROOT}" CACHE PATH "Android NDK 根目录")
if(NOT VG_ANDROID_NDK_ROOT)
    set(VG_ANDROID_NDK_ROOT "D:/android-ndk-r11c")
endif()
if(NOT EXISTS "${VG_ANDROID_NDK_ROOT}/source.properties")
    message(FATAL_ERROR
        "找不到 Android NDK: '${VG_ANDROID_NDK_ROOT}'\n"
        "请设置环境变量 ANDROID_NDK_ROOT 或传入 -DVG_ANDROID_NDK_ROOT=<NDK路径>")
endif()

# 与 AndroidManifest.xml 一致: minSdkVersion=23, ABI=armeabi-v7a
set(VG_ANDROID_API 23)
set(_vg_sysroot "${VG_ANDROID_NDK_ROOT}/platforms/android-${VG_ANDROID_API}/arch-arm")
set(_vg_toolchain_bin
    "${VG_ANDROID_NDK_ROOT}/toolchains/arm-linux-androideabi-4.9/prebuilt/windows/bin")

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR armv7-a)
set(CMAKE_SYSROOT "${_vg_sysroot}")

set(CMAKE_C_COMPILER   "${_vg_toolchain_bin}/arm-linux-androideabi-gcc.exe")
set(CMAKE_CXX_COMPILER "${_vg_toolchain_bin}/arm-linux-androideabi-g++.exe")
set(CMAKE_AR           "${_vg_toolchain_bin}/arm-linux-androideabi-ar.exe")
set(CMAKE_RANLIB       "${_vg_toolchain_bin}/arm-linux-androideabi-ranlib.exe")
set(CMAKE_STRIP        "${_vg_toolchain_bin}/arm-linux-androideabi-strip.exe")
set(CMAKE_OBJCOPY      "${_vg_toolchain_bin}/arm-linux-androideabi-objcopy.exe")

# 只编译库, 不做可执行文件链接测试
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# armeabi-v7a 编译选项(与 NDK build/core/toolchains/arm-linux-androideabi-4.9/setup.mk 一致)
set(_vg_abi_flags "-march=armv7-a -mfloat-abi=softfp -mfpu=vfpv3-d16")
set(_vg_sysroot_flag "--sysroot=${_vg_sysroot}")
# gnu-libstdc++(4.9) 的头文件与库不在 sysroot 里, 需按 ndk-build 的方式显式加入
set(_vg_gnustl "${VG_ANDROID_NDK_ROOT}/sources/cxx-stl/gnu-libstdc++/4.9")
set(_vg_gnustl_inc
    "-isystem ${_vg_gnustl}/include -isystem ${_vg_gnustl}/libs/armeabi-v7a/include")

set(CMAKE_C_FLAGS_INIT   "${_vg_sysroot_flag} ${_vg_abi_flags}")
set(CMAKE_CXX_FLAGS_INIT "${_vg_sysroot_flag} ${_vg_gnustl_inc} ${_vg_abi_flags} -fexceptions -frtti")
set(CMAKE_EXE_LINKER_FLAGS_INIT    "${_vg_sysroot_flag}")
set(CMAKE_SHARED_LINKER_FLAGS_INIT "${_vg_sysroot_flag} -Wl,--fix-cortex-a8")
set(CMAKE_CXX_STANDARD_LIBRARIES "-L${_vg_gnustl}/libs/armeabi-v7a -lgnustl_shared")

# 让项目中的 if(ANDROID) 分支(共享库目标 / androiddeployqt 打包)生效
set(ANDROID TRUE)

# androiddeployqt 打包参数
set(VG_ANDROID_ABI "armeabi-v7a" CACHE STRING "Android 目标 ABI")
set(VG_ANDROID_TOOLCHAIN_PREFIX "arm-linux-androideabi" CACHE STRING "NDK toolchain 前缀")
set(VG_ANDROID_TOOL_PREFIX "arm-linux-androideabi" CACHE STRING "NDK 目标工具前缀")
set(VG_ANDROID_TOOLCHAIN_VERSION "4.9" CACHE STRING "NDK GCC 版本")
set(VG_ANDROID_NDK_HOST "windows" CACHE STRING "NDK host 目录名")
