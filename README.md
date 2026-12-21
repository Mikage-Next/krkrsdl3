# krkrsdl3（Mikage 分支）

简体中文 · [English](README.en.md)

[krkrsdl3](https://github.com/krkrsdl3/krkrsdl3) 引擎核心的分支，是 iOS 视觉小说播放器 [Mikage Next](https://github.com/Mikage-Next/Mikage-Next) 的吉里吉里运行时。本仓库只有引擎源码，需要通过 [krkrsdl3_build](https://github.com/Mikage-Next/krkrsdl3_build)（`cpp/` 子模块）构建。

开发在 `mikage` 分支进行，Mikage Next `main` 使用的就是它；`main` 分支跟踪上游。

## 主要改动

- 作为 iOS framework 嵌入宿主 App 运行，同一进程内可以反复启动、切换游戏；`System.exit` 和脚本错误只结束当前游戏。
- Metal 渲染后端，常见的图层合成、变换和 extrans 转场在 GPU 上完成，不支持的操作回退到软件路径。
- E-mote 资源缓存按设备内存调整，低内存时自动清理。
- 宿主可以跳过指定视频，并读取帧时间、图层工作量等诊断数据。

## 许可证

- 上游代码沿用吉里吉里 / 吉里吉里Z 许可证及 krkrsdl3 补充条款，见 [LICENSE](LICENSE)。
- 为 Mikage 编写的代码以 GPL-3.0-or-later 授权，`mikage` 分支整体也以此分发，全文见 [LICENSE-GPL-3.0](LICENSE-GPL-3.0)，文件清单见 [MIKAGE-NOTICE.md](MIKAGE-NOTICE.md)。
- `core/render/backend/` 中的 span 混合着色器部分源自 plutovg（MIT），见 [MetalSpanComposite-LICENSE.txt](core/render/backend/MetalSpanComposite-LICENSE.txt)。
