# Liekkas 自制MV

用 C++ 逐帧画出来的动画 MV，配乐是 Sofia Jannok 的《Liekkas》。没有用三维软件、游戏引擎或视频素材，雪原、极光、人物和鹿群都由这里的代码生成。

非官方自制作品。**仓库里不包含歌曲**，音乐版权归原作者及版权方所有，构建时请使用你自己合法取得的音频文件。

- 时长 3:24，1920×1080，24 fps
- 31 个镜头，4893 帧

## 运行

需要 Linux、`g++`（支持 C++17）、`ffmpeg`、Python 3 和 Noto Serif CJK 字体。

```bash
# Debian / Ubuntu
sudo apt install g++ ffmpeg python3-pip fonts-noto-cjk fonts-noto-cjk-extra
pip install -r requirements.txt

./build.sh song.mp3                  # 完整成片：build/liekkas-mv.mp4
./build.sh song.mp3 still 24.5 183   # 只出第 24.5 秒和第 183 秒的静帧
./build.sh song.mp3 covers           # 各平台封面图
```

只用 CPU，不需要显卡。双核机器渲染全片大约要一小时，核越多越快，可以用 `JOBS=8 ./build.sh song.mp3` 指定同时渲染的镜头数。

改了某几个镜头，只重画它们再重新合成：

```bash
./build.sh song.mp3 shots 4 18
```

字体装在别处时，用环境变量 `NOTO_SERIF_CJK_DIR` 指定目录。

> 镜头切点和脚步按这首歌的一个特定录音对齐：第一拍在 0.985 秒，每拍 1.0811 秒。换成别的版本，画面会和音乐错开，`scripts/audio.py` 会给出提示。

## 代码结构

| 文件 | 内容 |
|---|---|
| `src/core.h` | 向量、噪声、相机等基础工具 |
| `src/tex.cpp` | 雪丘、风纹、远山的噪声高度图 |
| `src/engine.h` | 渲染器：地形步进、极光、脚印起伏与发光、粒子人形、景深、辉光与调色 |
| `src/rig.h` | 人物和驯鹿的骨架；步态把每只脚锁定在它踩出的脚印上 |
| `src/film.cpp` | 节拍网格、色调预设、呼吸与火星等通用效果、主循环 |
| `src/shots_a.inc` | 镜头 1–17 |
| `src/shots_b.inc` | 镜头 18–31 |
| `scripts/audio.py` | 从歌曲提取响度和重音曲线，驱动极光明暗 |
| `scripts/titles.py` | 片名和片尾字幕的遮罩 |
| `scripts/render.py` | 按镜头并行渲染 |
| `scripts/covers.py` | 裁切各平台封面 |

每个镜头由三个函数组成：布置场景、摆放相机、绘制某一时刻的画面。画面只取决于时间 `t`，所以任何一帧都能单独渲染，镜头之间也互不影响。

## 想改点什么

- **片名和片尾**：`scripts/titles.py` 最后两行
- **某个镜头的机位或动作**：在 `src/shots_*.inc` 里找对应编号，先用 `still` 看静帧，再重画那个镜头
- **整体色调**：`src/film.cpp` 开头的 `NIGHT`、`STORM`、`EMBER`、`DAWN`
- **镜头时间**：同时改 `src/shots_*.inc` 和 `scripts/render.py` 里的起点

## 致谢

- 音乐：Sofia Jannok《Liekkas》
- 字体：Noto Serif CJK（SIL Open Font License）
