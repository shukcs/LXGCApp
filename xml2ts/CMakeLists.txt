#==========================================================================
# xml2ts: 命令行工具(不依赖 Qt)
#   读取 XML(tinyxml), 为每个带 id 属性的节点及其子节点的
#   name / desc 属性生成 Qt 翻译源文件(xml.ts)
#
#   用法: xml2ts -f <xml文件>
#==========================================================================
add_executable(xml2ts main.cpp)

# 纯 C++ 工具, 关闭 Qt 的自动 moc/uic/rcc
set_target_properties(xml2ts PROPERTIES AUTOMOC OFF AUTOUIC OFF AUTORCC OFF)

target_link_libraries(xml2ts PRIVATE
    tinyxml
)
