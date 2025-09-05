# 定义一个SRC_LIST变量，包含该目录下所有的源文件
aux_source_directory(. SRC_LIST)

# 指定生成可执行文件
add_executable(HttpServer ${SRC_LIST})

# 设置目标属性，指定输出路径
set_target_properties(HttpServer PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin)

# 指定可执行文件链接时需要依赖的库文件
target_link_libraries(HttpServer muduo_net muduo_base)