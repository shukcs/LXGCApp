# VGPlantViewerMain 主程序 (原 VGPlantViewerMain.pro + VGPlantViewerUI.pri)

#----------------------------------------------------------------------
# 源文件: 应用框架 + base 业务基础
#----------------------------------------------------------------------
set(VG_SOURCES
    main.cpp
    VGApplication.cpp
    VGDbManager.cpp
    VGNetManager.cpp
    VGTcpClient.cpp
    VGToolBox.cpp
    srcload/VGIconEngine.cpp
    srcload/VGImageProvider.cpp
    ../base/logHelper.cpp
    ../base/VGGlobalFun.cpp
    ../base/VGMavLinkCode.cpp
    ../base/ParameterLimit.cpp
    ../base/ParametersMgr.cpp
    ../base/APMCompassCal.cpp
    ../base/AcceleratMeterCal.cpp
    ../base/SensorsMgr.cpp
    ../protocol/MAVLinkProtocol.cc
    ../protocol/OisFD02.cpp
)

set(VG_HEADERS
    VGApplication.h
    VGDbManager.h
    VGNetManager.h
    VGTcpClient.h
    VGToolBox.h
    srcload/VGIconEngine.h
    srcload/VGImageProvider.h
    ../base/VGMavLinkCode.h
    ../base/logHelper.h
    ../base/QLog.h
    ../base/VGGlobalFun.h
    ../base/ParameterLimit.h
    ../base/ParametersMgr.h
    ../base/APMCompassCal.h
    ../base/AcceleratMeterCal.h
    ../base/SensorsMgr.h
    ../protocol/MAVLinkProtocol.h
    ../protocol/OisFD02.h
)

#----------------------------------------------------------------------
# 源文件: VGPlantViewerUI 业务管理器 (原 VGPlantViewerUI.pri)
#----------------------------------------------------------------------
set(_ui VGPlantViewerUI)
list(APPEND VG_SOURCES
    ${_ui}/QmlObjectListModel.cc
    ${_ui}/VGLogDataObject.cpp
    ${_ui}/VGMainPage.cpp
    ${_ui}/VGMapManager.cpp
    ${_ui}/VGUIInstance.cpp
    ${_ui}/VGPlanningWorker.cpp
    ${_ui}/MapAbstractItem.cpp
    ${_ui}/MapItemFactory.cpp
    ${_ui}/land/VGLandManager.cpp
    ${_ui}/land/VGCoordinate.cpp
    ${_ui}/land/VGPolylineMapItem.cpp
    ${_ui}/land/VGLandPolyline.cpp
    ${_ui}/land/VGLandPolygon.cpp
    ${_ui}/land/VGMissionPlan.cpp
    ${_ui}/land/VGLandBoundary.cpp
    ${_ui}/land/VGLandInformation.cpp
    ${_ui}/land/VGSelectEdge.cpp
    ${_ui}/land/VGWayPointPlan.cpp
    ${_ui}/land/VGEdgeTip.cpp
    ${_ui}/plant/VGPlantInformation.cpp
    ${_ui}/plant/PlantStat.cpp
    ${_ui}/plant/VGPlantManager.cpp
    ${_ui}/plant/VGVehicleMission.cpp
    ${_ui}/plant/VGMissionHistory.cpp
    ${_ui}/plant/VGMissionRecord.cpp
    ${_ui}/plant/VGSupportPolyline.cpp
    ${_ui}/plant/VGPlantEvents.cpp
    ${_ui}/plant/VGController.cpp
    ${_ui}/plant/VGVehicle.cpp
    ${_ui}/plant/VGVehicleLogManager.cpp
    ${_ui}/plant/VGVehicleManager.cpp
    ${_ui}/plant/MissionItem.cc
    ${_ui}/plant/MissionManager.cc
    ${_ui}/plant/ParamtersModel.cc
    ${_ui}/plant/VGBlock.cpp
    ${_ui}/qx/VGQXManager.cpp
    ${_ui}/survey/VGGetGpsLocation.cpp
    ${_ui}/survey/VGBDLocation.cpp
    ${_ui}/survey/VGBluetoothManager.cpp
    ${_ui}/survey/VGSurveyMonitor.cpp
    ${_ui}/audio/AudioWorker.cpp
    ${_ui}/friends/VGFriendsManager.cpp
    ${_ui}/friends/VGFriend.cpp
)

list(APPEND VG_HEADERS
    ${_ui}/QmlObjectListModel.h
    ${_ui}/VGLogDataObject.h
    ${_ui}/VGMainPage.h
    ${_ui}/VGMapManager.h
    ${_ui}/VGUIInstance.h
    ${_ui}/VGPlanningWorker.h
    ${_ui}/MapAbstractItem.h
    ${_ui}/MapItemFactory.h
    ${_ui}/land/VGLandManager.h
    ${_ui}/land/VGCoordinate.h
    ${_ui}/land/VGPolylineMapItem.h
    ${_ui}/land/VGLandPolyline.h
    ${_ui}/land/VGLandPolygon.h
    ${_ui}/land/VGMissionPlan.h
    ${_ui}/land/VGLandBoundary.h
    ${_ui}/land/VGLandInformation.h
    ${_ui}/plant/PlantStat.h
    ${_ui}/land/VGSelectEdge.h
    ${_ui}/land/VGWayPointPlan.h
    ${_ui}/land/VGEdgeTip.h
    ${_ui}/plant/VGPlantInformation.h
    ${_ui}/plant/VGPlantManager.h
    ${_ui}/plant/VGVehicleMission.h
    ${_ui}/plant/VGSupportPolyline.h
    ${_ui}/plant/VGPlantEvents.h
    ${_ui}/plant/VGController.h
    ${_ui}/plant/VGMissionHistory.h
    ${_ui}/plant/VGMissionRecord.h
    ${_ui}/plant/MissionItem.h
    ${_ui}/plant/MissionManager.h
    ${_ui}/plant/VGVehicle.h
    ${_ui}/plant/VGVehicleLogManager.h
    ${_ui}/plant/VGVehicleManager.h
    ${_ui}/plant/ParamtersModel.h
    ${_ui}/plant/VGBlock.h
    ${_ui}/qx/VGQXManager.h
    ${_ui}/survey/VGGetGpsLocation.h
    ${_ui}/survey/VGBDLocation.h
    ${_ui}/survey/VGBluetoothManager.h
    ${_ui}/survey/VGSurveyMonitor.h
    ${_ui}/audio/AudioWorker.h
    ${_ui}/friends/VGFriendsManager.h
    ${_ui}/friends/VGFriend.h
)

#----------------------------------------------------------------------
# 目标 (qmake app 模板, Windows 下为窗口程序)
#   Android: 与 qmake android.prf 一致, 产物为 libVGPlantViewerMain.so
#   (AndroidManifest.xml 中 android.app.lib_name = VGPlantViewerMain)
#----------------------------------------------------------------------
if(ANDROID)
    add_library(VGPlantViewerMain SHARED ${VG_SOURCES} ${VG_HEADERS} VGPlantViewer.qrc)
    set_target_properties(VGPlantViewerMain PROPERTIES OUTPUT_NAME VGPlantViewerMain)
    target_link_libraries(VGPlantViewerMain PRIVATE log z)
elseif(WIN32)
    add_executable(VGPlantViewerMain WIN32 ${VG_SOURCES} ${VG_HEADERS} VGPlantViewer.qrc VGPantViewerMain.rc)
elseif(APPLE)
    add_executable(VGPlantViewerMain MACOSX_BUNDLE ${VG_SOURCES} ${VG_HEADERS} VGPlantViewer.qrc)
else()
    add_executable(VGPlantViewerMain ${VG_SOURCES} ${VG_HEADERS} VGPlantViewer.qrc)
endif()

#----------------------------------------------------------------------
# 头文件路径 (原 INCLUDEPATH)
#----------------------------------------------------------------------
target_include_directories(VGPlantViewerMain PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/mavlink/gen
    ${CMAKE_SOURCE_DIR}/mavlink/gen/xmt
    ${CMAKE_SOURCE_DIR}/common-librarys/vgbase/src
    ${CMAKE_SOURCE_DIR}/common-librarys/vgcomm/src
    ${CMAKE_SOURCE_DIR}/protobuf
    ${CMAKE_CURRENT_SOURCE_DIR}/../share
    ${CMAKE_CURRENT_SOURCE_DIR}/../base
    ${CMAKE_CURRENT_SOURCE_DIR}/../protocol
    ${CMAKE_SOURCE_DIR}/vgmapplugin
    ${CMAKE_CURRENT_SOURCE_DIR}/../PX4
    ${CMAKE_CURRENT_SOURCE_DIR}/VGPlantViewerUI
    ${CMAKE_CURRENT_SOURCE_DIR}/VGPlantViewerUI/land
    ${CMAKE_CURRENT_SOURCE_DIR}/VGPlantViewerUI/plant
    ${CMAKE_CURRENT_SOURCE_DIR}/VGPlantViewerUI/survey
    ${CMAKE_CURRENT_SOURCE_DIR}/VGPlantViewerUI/qx
)

#----------------------------------------------------------------------
# 编译宏
#----------------------------------------------------------------------
target_compile_definitions(VGPlantViewerMain PRIVATE QT_DEPRECATED_WARNINGS)
if(VG_ENABLE_BLUETOOTH)
    target_compile_definitions(VGPlantViewerMain PRIVATE QGC_ENABLE_BLUETOOTH)
endif()

#----------------------------------------------------------------------
# 链接库 (原 LIBS += -lvgbase -lvgcomm -lvglog -lshare -lprotobuf -lvgmapplugin)
#----------------------------------------------------------------------
target_link_libraries(VGPlantViewerMain PRIVATE
    vgbase
    vgcomm
    vglog
    share
    protobuf
    vgmapplugin          # 静态地图插件, main.cpp 中 Q_IMPORT_PLUGIN 引用
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    Qt5::Qml
    Qt5::Quick
    Qt5::Network
    Qt5::Positioning
    Qt5::Location
    Qt5::Sql
    Qt5::TextToSpeech
    Qt5::SerialPort
    Qt5::Xml
    Qt5::Svg
    Qt5::LocationPrivate
    Qt5::PositioningPrivate
)

if(VG_ENABLE_BLUETOOTH)
    target_link_libraries(VGPlantViewerMain PRIVATE Qt5::Bluetooth)
endif()
if(ANDROID)
    target_link_libraries(VGPlantViewerMain PRIVATE Qt5::AndroidExtras)
endif()
if(WIN32 AND Qt5AxContainer_FOUND)
    target_link_libraries(VGPlantViewerMain PRIVATE Qt5::AxContainer)
endif()

#----------------------------------------------------------------------
# 部署辅助: 将运行时所需文件复制到可执行文件目录
#   (桌面端需与 exe 同目录; Android 见下方 androiddeployqt 打包)
#----------------------------------------------------------------------
if(NOT ANDROID)
    add_custom_command(TARGET VGPlantViewerMain POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/UavEvents.xml
            $<TARGET_FILE_DIR:VGPlantViewerMain>/UavEvents.xml
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/UavParameterLimits.xml
            $<TARGET_FILE_DIR:VGPlantViewerMain>/UavParameterLimits.xml
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/VigaApp.qm
            $<TARGET_FILE_DIR:VGPlantViewerMain>/VigaApp.qm
    )
endif()

#----------------------------------------------------------------------
# Android 打包 (对应 .pro 的 AndroidBuild 段)
#   Qt Creator 4.7 的 CMake 插件没有 Android 部署步骤, 所以由 CMake 自己调用
#   androiddeployqt 生成 APK:
#       cmake --build <build目录> --target apk
#   需先配置以下缓存变量(可在 Qt Creator 的 CMake 配置里加 -D 或直接改环境变量):
#       ANDROID_NDK_ROOT / VG_ANDROID_SDK_ROOT / VG_ANDROID_JDK_ROOT
#----------------------------------------------------------------------
if(ANDROID)
    # --- 工具链参数 (默认值对应 Qt5.11.3 android_armv7 + NDK r11c) ---
    if(CMAKE_ANDROID_ARCH_ABI)
        set(_vg_def_abi ${CMAKE_ANDROID_ARCH_ABI})
    else()
        set(_vg_def_abi "armeabi-v7a")
    endif()
    set(VG_ANDROID_ABI "${_vg_def_abi}" CACHE STRING "Android 目标 ABI")
    # SDK / NDK / JDK: 取值顺序为 环境变量 -> 同名缓存变量(-D 传入)
    set(_vg_def_sdk "$ENV{ANDROID_SDK_ROOT}")
    if(NOT _vg_def_sdk)
        set(_vg_def_sdk "$ENV{ANDROID_HOME}")
    endif()
    if(NOT _vg_def_sdk AND ANDROID_SDK_ROOT)
        set(_vg_def_sdk "${ANDROID_SDK_ROOT}")
    endif()
    set(VG_ANDROID_SDK_ROOT "${_vg_def_sdk}" CACHE PATH "Android SDK 根目录")

    set(_vg_def_ndk "$ENV{ANDROID_NDK_ROOT}")
    if(NOT _vg_def_ndk AND ANDROID_NDK_ROOT)
        set(_vg_def_ndk "${ANDROID_NDK_ROOT}")
    endif()
    set(VG_ANDROID_NDK_ROOT "${_vg_def_ndk}" CACHE PATH "Android NDK 根目录")

    set(_vg_def_jdk "$ENV{JAVA_HOME}")
    if(NOT _vg_def_jdk AND JAVA_HOME)
        set(_vg_def_jdk "${JAVA_HOME}")
    endif()
    set(VG_ANDROID_JDK_ROOT "${_vg_def_jdk}" CACHE PATH "JDK 根目录")
    set(VG_ANDROID_NDK_HOST "windows" CACHE STRING "NDK host 目录名")
    set(VG_ANDROID_TOOLCHAIN_PREFIX "arm-linux-androideabi" CACHE STRING "NDK toolchain 前缀")
    set(VG_ANDROID_TOOL_PREFIX "arm-linux-androideabi" CACHE STRING "NDK 目标工具前缀")
    set(VG_ANDROID_TOOLCHAIN_VERSION "4.9" CACHE STRING "NDK GCC 版本")
    set(VG_ANDROID_STDCPP_PATH
        "${VG_ANDROID_NDK_ROOT}/sources/cxx-stl/gnu-libstdc++/${VG_ANDROID_TOOLCHAIN_VERSION}/libs/${VG_ANDROID_ABI}/libgnustl_shared.so"
        CACHE FILEPATH "libgnustl_shared.so 路径")
    set(VG_ANDROID_SDK_BUILD_TOOLS "$ENV{ANDROID_SDK_BUILD_TOOLS_REVISION}" CACHE STRING "SDK build-tools 版本")
    set(VG_ANDROID_SDK_PLATFORM "" CACHE STRING "SDK platform 版本(留空则自动取最高)")
    option(VG_ANDROID_USE_GRADLE "使用 gradle 打包(Qt5.11 默认用 ant)" OFF)
    option(VG_ANDROID_BUILD_APK "把 apk 目标挂到 ALL, 每次构建都生成 APK" ON)

    # --- 定位 androiddeployqt (与当前 Qt 同目录) ---
    if(TARGET Qt5::qmake)
        get_target_property(_vg_qmake Qt5::qmake IMPORTED_LOCATION)
        get_filename_component(_vg_qt_bin_dir "${_vg_qmake}" DIRECTORY)
        get_filename_component(_vg_qt_prefix "${_vg_qt_bin_dir}" DIRECTORY)
    endif()
    find_program(VG_ANDROIDDEPLOYQT_EXECUTABLE androiddeployqt HINTS "${_vg_qt_bin_dir}")

    set(VG_ANDROID_PACKAGE_DIR ${CMAKE_CURRENT_BINARY_DIR}/android-package)
    set(VG_ANDROID_BUILD_DIR ${CMAKE_CURRENT_BINARY_DIR}/android-build)
    set(_vg_deploy_json ${CMAKE_CURRENT_BINARY_DIR}/android-libVGPlantViewerMain-$<CONFIG>.json)

    if(NOT VG_ANDROID_NDK_ROOT OR NOT VG_ANDROID_SDK_ROOT)
        message(WARNING "Android 打包缺少路径: 请设置环境变量 ANDROID_NDK_ROOT, "
                        "以及缓存变量 VG_ANDROID_SDK_ROOT / VG_ANDROID_JDK_ROOT")
    endif()

    if(NOT VG_ANDROIDDEPLOYQT_EXECUTABLE)
        message(WARNING "未找到 androiddeployqt (应位于 ${_vg_qt_bin_dir}), 无法生成 APK")
    else()
        # 生成 androiddeployqt 所需的部署描述文件
        file(GENERATE OUTPUT ${_vg_deploy_json} CONTENT
"{
    \"description\": \"Generated by CMake for libVGPlantViewerMain.so\",
    \"qt\": \"${_vg_qt_prefix}\",
    \"sdk\": \"${VG_ANDROID_SDK_ROOT}\",
    \"sdkBuildToolsRevision\": \"${VG_ANDROID_SDK_BUILD_TOOLS}\",
    \"ndk\": \"${VG_ANDROID_NDK_ROOT}\",
    \"toolchain-prefix\": \"${VG_ANDROID_TOOLCHAIN_PREFIX}\",
    \"tool-prefix\": \"${VG_ANDROID_TOOL_PREFIX}\",
    \"toolchain-version\": \"${VG_ANDROID_TOOLCHAIN_VERSION}\",
    \"ndk-host\": \"${VG_ANDROID_NDK_HOST}\",
    \"target-architecture\": \"${VG_ANDROID_ABI}\",
    \"application-binary\": \"$<TARGET_FILE:VGPlantViewerMain>\",
    \"android-package-source-directory\": \"${VG_ANDROID_PACKAGE_DIR}\",
    \"qml-root-path\": \"\",
    \"stdcpp-path\": \"${VG_ANDROID_STDCPP_PATH}\"
}
")

        # androiddeployqt 可选参数
        set(_vg_deploy_args)
        if(VG_ANDROID_SDK_PLATFORM)
            list(APPEND _vg_deploy_args --android-platform ${VG_ANDROID_SDK_PLATFORM})
        endif()
        if(VG_ANDROID_JDK_ROOT)
            list(APPEND _vg_deploy_args --jdk ${VG_ANDROID_JDK_ROOT})
        endif()
        if(VG_ANDROID_USE_GRADLE)
            list(APPEND _vg_deploy_args --gradle)
        endif()

        set(_vg_apk_all)
        if(VG_ANDROID_BUILD_APK)
            set(_vg_apk_all ALL)
        endif()

        # 准备 android 包源目录: 清单/res/src + .pro 中 INSTALLS 的资源文件
        #   xml.files=UavEvents.xml  xml.path=/assets/res
        #   xml.files=UavParameterLimits.xml  xml.path=/assets/res
        #   lng.files=VigaApp.qm              lng.path=/assets/lng
        add_custom_target(apk ${_vg_apk_all}
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                    ${CMAKE_CURRENT_SOURCE_DIR}/android ${VG_ANDROID_PACKAGE_DIR}
            COMMAND ${CMAKE_COMMAND} -E make_directory
                    ${VG_ANDROID_PACKAGE_DIR}/assets/res ${VG_ANDROID_PACKAGE_DIR}/assets/lng
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${CMAKE_CURRENT_SOURCE_DIR}/UavEvents.xml
                    ${VG_ANDROID_PACKAGE_DIR}/assets/res/UavEvents.xml
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${CMAKE_CURRENT_SOURCE_DIR}/UavParameterLimits.xml
                    ${VG_ANDROID_PACKAGE_DIR}/assets/res/UavParameterLimits.xml
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${CMAKE_CURRENT_SOURCE_DIR}/VigaApp.qm
                    ${VG_ANDROID_PACKAGE_DIR}/assets/lng/VigaApp.qm
            COMMAND ${VG_ANDROIDDEPLOYQT_EXECUTABLE}
                    --input ${_vg_deploy_json}
                    --output ${VG_ANDROID_BUILD_DIR}
                    ${_vg_deploy_args}
            DEPENDS VGPlantViewerMain
            WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
            COMMENT "生成 Android APK (androiddeployqt)"
            VERBATIM
        )
    endif()
endif()
