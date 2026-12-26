"""Song file -> audio.txt: one line per video frame (24 fps), smoothed loudness and onset strength."""
import subprocess
import sys

import librosa
import numpy as np

FPS, SECONDS = 24, 205

song, out = sys.argv[1], sys.argv[2]
wav = out + ".wav"
subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", song, "-ac", "1", "-ar", "22050", wav], check=True)
y, sr = librosa.load(wav, sr=None)

frames = np.arange(0, SECONDS * FPS) / FPS


def smooth(x, seconds):
    n = int(seconds * FPS * 4) | 1
    w = np.hanning(n)
    return np.convolve(x, w / w.sum(), "same")


rms = librosa.feature.rms(y=y, hop_length=256)[0]
loud = smooth(np.interp(frames, librosa.times_like(rms, sr=sr, hop_length=256), rms), 0.25)
loud /= np.percentile(loud, 98)

onset = librosa.onset.onset_strength(y=y, sr=sr)
fast = np.interp(frames, librosa.times_like(onset, sr=sr), onset)
fast /= np.percentile(fast, 99.5)
hit, level = np.zeros_like(fast), 0.0
for i, v in enumerate(fast):  # fast attack, slow release
    level = max(level * 0.80, min(v, 1))
    hit[i] = level

np.savetxt(out, np.c_[loud.clip(0, 1.2), hit], fmt="%.4f")

# The film's beat grid is fixed in src/film.cpp: BT(n) = 0.985 + 1.0811 * n seconds.
_, beats = librosa.beat.beat_track(onset_envelope=onset, sr=sr, start_bpm=56, tightness=400, units="time")
period, first = np.polyfit(np.arange(len(beats)), beats, 1)
print(f"beat grid: first {first:.3f} s, period {period:.4f} s (the film expects 0.985 / 1.0811)")
if abs(period - 1.0811) > 0.003 or abs(first - 0.985) > 0.08:
    print("warning: this recording does not match the film's timing; cuts and steps will drift off the beat")
