#==========================================================================
# mavlink_log_viewer: GUI 查看器
#   解析 .mavlink 日志 (qgroundcontrol 格式: uint64 BE 微秒时间戳 +
#   完整 MAVLink 帧), 支持:
#     - 按消息 ID 筛选
#     - 选择记录显示所有字段
#     - 按 xmt.xml 把每个消息导出为 xlsx(字段定义 + 换算后的数据)
#==========================================================================
add_executable(mavlink_log_viewer WIN32
    main.cpp
    MainWindow.cpp
    MainWindow.h
    MainWindow.ui
    XmtSchema.cpp
    XmtSchema.h
    XlsxWriter.cpp
    XlsxWriter.h
)

set_target_properties(mavlink_log_viewer PROPERTIES AUTOMOC ON AUTOUIC ON AUTORCC ON)

# 开启 MAVLink message info, 用于字段反射
target_compile_definitions(mavlink_log_viewer PRIVATE MAVLINK_USE_MESSAGE_INFO)

# xmt.xml 源文件路径(运行时若 exe 同目录没有 xmt.xml 时回退到这里)
target_compile_definitions(mavlink_log_viewer PRIVATE
    VG_XMT_XML_PATH="${CMAKE_SOURCE_DIR}/mavlink/message_definitions/v1.0/xmt.xml"
)

target_include_directories(mavlink_log_viewer PRIVATE
    ${CMAKE_SOURCE_DIR}/mavlink/gen
    ${CMAKE_SOURCE_DIR}/mavlink/gen/xmt
)

target_link_libraries(mavlink_log_viewer PRIVATE
    tinyxml
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    Qt5::Network
)

# 把 xmt.xml 放到 exe 旁边, 导出功能优先读它
add_custom_command(TARGET mavlink_log_viewer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/mavlink/message_definitions/v1.0/xmt.xml
        $<TARGET_FILE_DIR:mavlink_log_viewer>/xmt.xml
)
