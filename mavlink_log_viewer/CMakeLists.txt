#==========================================================================
# mavlink_log_viewer: GUI 查看器
#   解析 .mavlink 日志 (qgroundcontrol 格式: uint64 BE 微秒时间戳 +
#   完整 MAVLink 帧), 支持:
#     - 按消息 ID 筛选
#     - 选择记录显示所有字段
#==========================================================================
add_executable(mavlink_log_viewer WIN32
    main.cpp
    MainWindow.cpp
    MainWindow.h
)

set_target_properties(mavlink_log_viewer PROPERTIES AUTOMOC ON AUTOUIC ON AUTORCC ON)

# 开启 MAVLink message info, 用于字段反射
target_compile_definitions(mavlink_log_viewer PRIVATE MAVLINK_USE_MESSAGE_INFO)

target_include_directories(mavlink_log_viewer PRIVATE
    ${CMAKE_SOURCE_DIR}/mavlink/gen
    ${CMAKE_SOURCE_DIR}/mavlink/gen/xmt
)

target_link_libraries(mavlink_log_viewer PRIVATE
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    Qt5::Network
)
