# KRKRSDL3

KRKRSDL3 是用 C++17 和 SDL3 实现的跨平台吉里吉里（KiriKiri）视觉小说引擎。这里维护 TJS2 脚本解释器、图层与窗口、资源读取、音视频播放和内置插件。

本仓库延续原 krkrsdl3 项目的代码与提交历史，由社区独立维护。

## 编译和运行

完整工程在 [krkrsdl3_build](https://github.com/RichardGuan1/krkrsdl3_build)。从构建仓库开始，Git 会将配套的核心版本检出到 `cpp/`。

```sh
git clone --recurse-submodules https://github.com/RichardGuan1/krkrsdl3_build.git
cd krkrsdl3_build
cmake -P tests/check_sources.cmake
```

最后一条命令需要 CMake 3.28 或更新版本。它检查七个平台的源文件清单。编译步骤、工具链和平台验证范围见[构建说明](https://github.com/RichardGuan1/krkrsdl3_build#readme)。

要试用开发版，在上面的 `git clone` 命令中加入 `--branch develop`。保留构建仓库记录的 `cpp` 提交，避免把不同版本的核心和构建脚本混在一起。

## 从哪里读代码

| 关注点 | 入口 |
| --- | --- |
| 脚本语法、编译与执行 | [tjs2](tjs2) |
| 脚本调用引擎对象 | [core/script](core/script) |
| 事件循环与窗口 | [core/main](core/main)、[平台适配](environ) |
| 图层、合成与渲染后端 | [core/render](core/render) |
| 数据包、图像、字体、音频与影片 | [core/archive](core/archive)、[core/media](core/media) |
| KAG 解析和扩展模块 | [plugins](plugins) |

## 测试和反馈

检查影片像素转换和 Theora 头包拆分时，从本仓库根目录运行以下命令。需要 CMake 3.20+ 和 C++17 编译器，无需下载引擎依赖。

```sh
cmake -S tests -B out/tests -DCMAKE_BUILD_TYPE=Release
cmake --build out/tests --config Release
ctest --test-dir out/tests -C Release --output-on-failure
```

完整引擎的[离屏测试](https://github.com/RichardGuan1/krkrsdl3_build/blob/main/tests/autotest.md)在构建仓库中运行。运行异常、编译失败和功能建议都可以在 [Issues](https://github.com/RichardGuan1/krkrsdl3/issues/new/choose) 提交。请注明版本和复现步骤，优先提供可公开的最小脚本。

## 许可与致谢

感谢 W.Dee、KiriKiri Z、原 KRKRSDL3 维护者及历代贡献者。分发前请阅读 [LICENSE](LICENSE)，特别是商业游戏移植版的补充条款。第三方库及游戏素材的许可另行适用。
