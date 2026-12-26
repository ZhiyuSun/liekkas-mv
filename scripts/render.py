"""Renders the film shot by shot (run inside build/).

  render.py              all 31 shots
  render.py 4 18         only shots 4 and 18
  JOBS=8 render.py       number of shots rendered at once (default: CPU count)
"""
import math
import os
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor

FPS, LAST = 24, 4893


def BT(n):  # beat -> seconds, same grid as src/film.cpp
    return 0.985 + 1.0811 * n


# Start of every shot, in seconds; must match the shot list in src/shots_*.inc.
START = [0, BT(7), 18.27] + [BT(n) for n in (18, 24, 32, 39, 47, 53, 56, 58, 64, 68, 73, 80, 87, 91, 96, 100,
                                             104, 108, 112, 120, 128, 135, 142, 150, 158, 166)] + [188.0, 197.6]
FRAME = [math.ceil((s - 1e-4) * FPS) for s in START] + [LAST]


def shot(i):
    a, b = FRAME[i - 1], FRAME[i]
    out, tmp, t = f"seg/{i:02d}.mp4", f"seg/{i:02d}.tmp.mp4", time.time()
    film = subprocess.Popen(["./film", "raw", str(a), str(b)], stdout=subprocess.PIPE)
    enc = subprocess.run(
        ["ffmpeg", "-v", "error", "-y", "-f", "rawvideo", "-pix_fmt", "rgb24", "-s", "1920x1080", "-r", str(FPS),
         "-i", "-", "-vf", "scale=out_color_matrix=bt709", "-c:v", "libx264", "-preset", "veryfast", "-crf", "17",
         "-pix_fmt", "yuv420p", "-color_primaries", "bt709", "-color_trc", "bt709", "-colorspace", "bt709", tmp],
        stdin=film.stdout)
    film.stdout.close()
    if film.wait() or enc.returncode:
        raise SystemExit(f"shot {i} failed")
    os.replace(tmp, out)
    print(f"shot {i:02d}  frames {a}-{b - 1}  {time.time() - t:.0f} s", flush=True)


if __name__ == "__main__":
    os.makedirs("seg", exist_ok=True)
    todo = [int(x) for x in sys.argv[1:]] or range(1, len(FRAME))
    with ThreadPoolExecutor(int(os.environ.get("JOBS", os.cpu_count() or 2))) as pool:
        list(pool.map(shot, todo))
