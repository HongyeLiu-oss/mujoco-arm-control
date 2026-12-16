# mujoco-arm-control

用 C++ 从零实现的 MuJoCo 机械臂控制栈：**Franka Panda 7 轴 → 正/逆运动学 → 轨迹插值 → PID → pick-and-place**。

> 14 天备战项目 · 方向：机器人软件 / 仿真 / 部署

## 技术栈

- C++17 · CMake
- MuJoCo（物理引擎，纯 CPU）
- MuJoCo Menagerie 的 `franka_emika/panda`

## 进度

- [x] Day 1 环境跑通，`hello_mujoco`
- [ ] Day 3 正运动学 FK
- [ ] Day 4 雅可比 + 数值 IK
- [ ] Day 5 轨迹插值
- [ ] Day 6–7 PID / 阻抗控制、100Hz 定频
- [ ] Day 8–10 夹具抓取 pick-and-place
- [ ] Day 11–14 录屏 + README 完整版

## 快速开始

环境：macOS（Apple Silicon）+ Xcode Command Line Tools + CMake。

```sh
# 1. 装 MuJoCo（pip 包自带 C++ 头文件与库）
pip install mujoco

# 2. 拉模型库（Franka Panda 在 franka_emika_panda/panda.xml）
git clone --depth 1 https://github.com/google-deepmind/mujoco_menagerie

# 3. 构建（CMakeLists.txt 自动从 pip 包里定位 MuJoCo）
mkdir -p build && cd build
cmake .. && cmake --build .

# 4. 运行
./hello_mujoco ../mujoco_menagerie/franka_emika_panda/panda.xml
```

看到 `qpos[0]` 随 `ctrl[0]` 正弦摆动、`hand` 坐标变化 → Day 1 通过。

> 自动定位失败时可手动指定：`cmake .. -DMUJOCO_DIR=$(python3 -c "import mujoco,os;print(os.path.dirname(mujoco.__file__))")`

## 说明

- Menagerie 模型默认可能没有地面，加载后机械臂自由落体属正常；Day 8 再加桌面/方块场景。
- `compile_commands.json` 会生成在 `build/`，Trae 的 clangd 依赖它做 C++ 跳转。

## License

MIT
