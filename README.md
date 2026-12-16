# mujoco-arm-control

用 C++ 从零实现的 MuJoCo 机械臂控制栈：**Franka Panda 7 轴 → 正/逆运动学 → 轨迹插值 → PID → pick-and-place**。

> 14 天备战项目 · 方向：机器人软件 / 仿真 / 部署

## 技术栈

- C++17 · CMake
- MuJoCo（物理引擎，纯 CPU）
- MuJoCo Menagerie 的 `franka_emika/panda`

## 进度

- [ ] Day 1 环境跑通，`hello_mujoco`
- [ ] Day 3 正运动学 FK
- [ ] Day 4 雅可比 + 数值 IK
- [ ] Day 5 轨迹插值
- [ ] Day 6–7 PID / 阻抗控制、100Hz 定频
- [ ] Day 8–10 夹具抓取 pick-and-place
- [ ] Day 11–14 录屏 + README 完整版

## 快速开始

```sh
# 1. 下载 MuJoCo 预编译包（macOS arm64）并解压，把路径填进 CMakeLists.txt 的 MUJOCO_DIR
#    https://github.com/google-deepmind/mujoco/releases

# 2. 下载模型库
git clone https://github.com/google-deepmind/mujoco_menagerie

# 3. 构建
mkdir -p build && cd build
cmake .. && make

# 4. 运行（模型文件名以仓库实际为准）
./hello_mujoco ../mujoco_menagerie/franka_emika/panda/panda.xml
```

## 说明

- Menagerie 模型默认可能没有地面，加载后机械臂自由落体属正常；Day 8 再加桌面/方块场景。
- `compile_commands.json` 会生成在 `build/`，Trae 的 clangd 依赖它做 C++ 跳转。

## License

MIT
