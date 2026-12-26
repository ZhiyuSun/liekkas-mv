#!/usr/bin/env bash
# One command from a song file to the finished film:
#   ./build.sh song.mp3            full film -> build/liekkas-mv.mp4
#   ./build.sh song.mp3 shots 4 18   redraw only these shots, then rejoin the film
#   ./build.sh song.mp3 still 24.5 183   single frames, in seconds -> build/out/*.png
#   ./build.sh song.mp3 covers     platform covers -> build/covers/
set -euo pipefail
cd "$(dirname "$0")"
[ $# -ge 1 ] && [ -f "$1" ] || { echo "usage: ./build.sh <song file> [shots <number>... | still <seconds>... | covers]" >&2; exit 1; }
SONG=$(realpath "$1"); shift
MODE=${1:-film}; [ $# -gt 0 ] && shift
CXX=${CXX:-g++}
FLAGS=(-std=c++17 -O3 -march=native -ffast-math -fno-finite-math-only)

mkdir -p build/out
newer() { [ ! -e "$1" ] || [ -n "$(find src -newer "$1" -print -quit)" ]; }
if newer build/film; then
  "$CXX" "${FLAGS[@]}" src/film.cpp src/tex.cpp -o build/film
  rm -f build/tex.bin # cached terrain noise, rebuilt on first run
fi
[ -s build/audio.txt ] || python3 scripts/audio.py "$SONG" build/audio.txt
python3 scripts/titles.py build
cd build

png() { for f in "$@"; do ffmpeg -v error -y -i "$f" "${f%.ppm}.png" && rm "$f"; done; }
case "$MODE" in
still)
  rm -f out/*.ppm; ./film still "$@"; png out/*.ppm; ls out/*.png ;;
covers)
  "$CXX" "${FLAGS[@]}" -DWIDTH=2560 -DHEIGHT=1440 ../src/film.cpp ../src/tex.cpp -o film_covers
  rm -f out/*.ppm; ./film_covers still 119.2; python3 ../scripts/covers.py out/*.ppm covers; rm out/*.ppm; ls covers ;;
film | shots)
  [ -e tex.bin ] || { ./film still 1 && rm -f out/*.ppm; } # fill the cache once, before the parallel jobs
  python3 ../scripts/render.py "$@"
  [ "$(ls seg/[0-9][0-9].mp4 | wc -l)" -eq 31 ] || { echo "not all 31 shots are rendered yet; run ./build.sh <song file> first" >&2; exit 1; }
  for f in seg/[0-9][0-9].mp4; do echo "file '$(basename "$f")'"; done > seg/list.txt
  ffmpeg -v error -y -f concat -safe 0 -i seg/list.txt -c copy video.mp4
  ffmpeg -v error -y -i video.mp4 -i "$SONG" -map 0:v -map 1:a -c:v libx264 -preset veryfast \
    -b:v 9M -maxrate 16M -bufsize 32M -pix_fmt yuv420p \
    -color_primaries bt709 -color_trc bt709 -colorspace bt709 \
    -c:a aac -b:a 256k -movflags +faststart liekkas-mv.mp4
  ls -la liekkas-mv.mp4 ;;
*) echo "unknown mode: $MODE" >&2; exit 1 ;;
esac
