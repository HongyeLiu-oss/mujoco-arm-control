cmake_minimum_required(VERSION 3.16)
project(mujoco_arm_control CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 生成 compile_commands.json，给 Trae / clangd 做代码跳转与补全
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 把下面这行改成你解压 MuJoCo 后的根目录（该目录下应包含 include/ 和 lib/）。
# 预编译包：https://github.com/google-deepmind/mujoco/releases （选 macOS arm64 版本）
set(MUJOCO_DIR "/path/to/mujoco" CACHE PATH "MuJoCo 解压根目录")

add_executable(hello_mujoco src/hello_mujoco.cpp)
target_include_directories(hello_mujoco PRIVATE ${MUJOCO_DIR}/include)
target_link_directories(hello_mujoco PRIVATE ${MUJOCO_DIR}/lib)
target_link_libraries(hello_mujoco PRIVATE mujoco)
