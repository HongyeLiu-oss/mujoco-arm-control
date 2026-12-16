// Day 1 最小示例：加载 MuJoCo 模型，读关节状态，发控制量，跑 1000 步仿真。
// 编译见同目录 CMakeLists.txt；运行：./hello_mujoco <panda.xml 的路径>
//
// 关键点：
//   - m->qpos / m->qvel / m->ctrl 是状态与控制量的入口。
//   - Panda 有 7 个臂关节执行器 + 1 个夹爪执行器，前 7 个是位置伺服：
//     ctrl[i] 就是第 i 个关节的目标角度（弧度）。
#include <cmath>
#include <cstdio>
#include <iostream>
#include <mujoco/mujoco.h>

int main(int argc, char **argv)
{
  if (argc < 2)
  {
    std::cerr << "用法: " << argv[0] << " <model.xml>\n";
    return 1;
  }

  char error[1000] = "未能加载模型";
  mjModel *m = mj_loadXML(argv[1], nullptr, error, sizeof(error));
  if (!m)
  {
    std::cerr << "加载失败: " << error << "\n";
    return 1;
  }
  mjData *d = mj_makeData(m);

  // 用模型自带的 home 关键帧作为初始姿态（若无则用默认零位）
  if (m->nkey > 0)
    mj_resetDataKeyframe(m, d, 0);

  // 末端 body 的 id：Panda 模型里叫 hand
  int hand = mj_name2id(m, mjOBJ_BODY, "hand");

  std::printf("nq=%d nv=%d nu=%d  dt=%.4f\n", m->nq, m->nv, m->nu, m->opt.timestep);
  std::printf("初始 qpos[0]=%.4f qpos[3]=%.4f\n", d->qpos[0], d->qpos[3]);

  const double PI = 3.14159265358979;
  for (int i = 0; i < 1000; ++i)
  {
    // 让 joint1 做 1Hz、±0.4rad 的正弦摆动（ctrl[0] 是 joint1 的目标角，单位弧度）
    if (m->nu >= 1)
    {
      d->ctrl[0] = 0.4 * std::sin(2.0 * PI * 1.0 * d->time);
    }
    mj_step(m, d);

    if (i % 100 == 0)
    {
      std::printf("step=%4d  t=%.3f  qpos[0]=%.4f  ctrl[0]=%.4f", i, d->time, d->qpos[0],
                  d->ctrl[0]);
      if (hand >= 0)
      {
        std::printf("  hand=(%.3f, %.3f, %.3f)", d->xpos[3 * hand], d->xpos[3 * hand + 1],
                    d->xpos[3 * hand + 2]);
      }
      std::printf("\n");
    }
  }

  mj_deleteData(d);
  mj_deleteModel(m);
  return 0;
}
