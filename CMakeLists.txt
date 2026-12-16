cmake_minimum_required(VERSION 3.16)
project(mujoco_arm_control CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 生成 compile_commands.json，给 Trae / clangd 做代码跳转与补全
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 定位 MuJoCo：优先用 -DMUJOCO_DIR=... 指定；否则自动从 pip 安装的 mujoco 包里找。
# pip install mujoco 会带上 include/mujoco/mujoco.h 和 libmujoco.*.dylib，C++ 可直接链接。
if(NOT MUJOCO_DIR)
  execute_process(
    COMMAND python3 -c "import mujoco, os; print(os.path.dirname(mujoco.__file__))"
    OUTPUT_VARIABLE MUJOCO_DIR OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET
  )
endif()

if(NOT EXISTS "${MUJOCO_DIR}/include/mujoco/mujoco.h")
  message(FATAL_ERROR "找不到 MuJoCo。请先 pip install mujoco，或传 -DMUJOCO_DIR=<MuJoCo 根目录>")
endif()

file(GLOB MUJOCO_LIB_LIST
  "${MUJOCO_DIR}/libmujoco*.dylib"
  "${MUJOCO_DIR}/libmujoco*.so"
  "${MUJOCO_DIR}/libmujoco*.a"
)
if(NOT MUJOCO_LIB_LIST)
  message(FATAL_ERROR "在 ${MUJOCO_DIR} 下没找到 libmujoco 库文件")
endif()
list(GET MUJOCO_LIB_LIST 0 MUJOCO_LIB)
get_filename_component(MUJOCO_LIB_NAME "${MUJOCO_LIB}" NAME)

message(STATUS "MuJoCo 目录: ${MUJOCO_DIR}")
message(STATUS "MuJoCo 库: ${MUJOCO_LIB}")

# macOS wheel 里的 dylib 记录的 install name 是
#   @rpath/mujoco.framework/Versions/A/libmujoco.xxx.dylib
# 但实际文件不在 framework 结构下。这里在 build 目录补一个同结构的符号链接，
# 并把 build 目录加入 rpath，让构建产物能正常加载。
if(APPLE)
  set(MUJOCO_FRAMEWORK_LIB_DIR "${CMAKE_BINARY_DIR}/mujoco.framework/Versions/A")
  file(MAKE_DIRECTORY "${MUJOCO_FRAMEWORK_LIB_DIR}")
  file(CREATE_LINK "${MUJOCO_LIB}" "${MUJOCO_FRAMEWORK_LIB_DIR}/${MUJOCO_LIB_NAME}" SYMBOLIC)
endif()

add_executable(hello_mujoco src/hello_mujoco.cpp)
target_include_directories(hello_mujoco PRIVATE "${MUJOCO_DIR}/include")
target_link_libraries(hello_mujoco PRIVATE "${MUJOCO_LIB}")

if(APPLE)
  set_target_properties(hello_mujoco PROPERTIES BUILD_RPATH "${CMAKE_BINARY_DIR}")
endif()
