// Day 1 最小示例：加载 MuJoCo 模型，跑 100 步仿真，打印关节角/关节速度。
// 编译见同目录 CMakeLists.txt；运行：./hello_mujoco <panda.xml 的路径>
//
// 说明：
//   - 这里的 m->qpos / m->qvel / m->ctrl 是控制量数组，后续几天你会一直和它们打交道。
//   - Menagerie 的机器人模型默认可能没有地面，加载后自由落体是正常现象，Day 8 再加桌面/方块场景。
#include <mujoco/mujoco.h>
#include <cstdio>
#include <iostream>

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "用法: " << argv[0] << " <model.xml>\n";
    return 1;
  }

  char error[1000] = "未能加载模型";
  mjModel* m = mj_loadXML(argv[1], nullptr, error, sizeof(error));
  if (!m) {
    std::cerr << "加载失败: " << error << "\n";
    return 1;
  }
  mjData* d = mj_makeData(m);

  for (int i = 0; i < 100; ++i) {
    // 简单阻尼控制器：给每个自由度一个与速度相反的控制量，让机械臂逐渐停下。
    // nu 是控制量维度，nv 是速度维度，二者相等时才能逐项对应。
    if (m->nu == m->nv) {
      mju_scl(d->ctrl, d->qvel, -0.1, m->nv);
    }
    mj_step(m, d);
    std::printf("step=%d  t=%.3f  qpos[0]=%.4f  qvel[0]=%.4f\n",
                i, d->time, d->qpos[0], d->qvel[0]);
  }

  mj_deleteData(d);
  mj_deleteModel(m);
  return 0;
}
