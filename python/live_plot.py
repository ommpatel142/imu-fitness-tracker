import math
from collections import deque

import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

from rep_counter import RepCounter
from serial_source import read_serial

WINDOW = 200
NAMES = ["ax", "ay", "az", "gx", "gy", "gz"]

source = read_serial("/dev/cu.usbmodem0007765822641")
next(source)  # skip header line
counter = RepCounter()

data = {name: deque([0] * WINDOW, maxlen=WINDOW) for name in NAMES}
rep_marks = deque([math.nan] * WINDOW, maxlen=WINDOW)

fig, (acc_plot, gyro_plot) = plt.subplots(2, 1, sharex=True)

lines = {}
for name in ["ax", "ay", "az"]:
    lines[name] = acc_plot.plot(data[name], label=name)[0]
for name in ["gx", "gy", "gz"]:
    lines[name] = gyro_plot.plot(data[name], label=name)[0]

rep_line = acc_plot.plot(rep_marks, "ro", label="rep")[0]
title = acc_plot.set_title("Reps: 0", fontsize=14, fontweight="bold")

acc_plot.set_ylim(-33000, 33000)
acc_plot.set_ylabel("Accel (raw)")
acc_plot.legend(loc="lower right", ncol=4, fontsize=8)

gyro_plot.set_ylim(-33000, 33000)
gyro_plot.set_ylabel("Gyro (raw)")
gyro_plot.set_xlabel("Sample")
gyro_plot.legend(loc="upper right")


def update(frame):
    for _ in range(2):
        values = [int(v) for v in next(source).split(",")]
        for name, value in zip(NAMES, values):
            data[name].append(value)

        if counter.update(values[0]):
            rep_marks.append(values[0])
        else:
            rep_marks.append(math.nan)

    for name in NAMES:
        lines[name].set_ydata(data[name])
    rep_line.set_ydata(rep_marks)
    title.set_text(f"Reps: {counter.reps}")
    return list(lines.values()) + [rep_line, title]


anim = FuncAnimation(fig, update, interval=40, cache_frame_data=False)
plt.tight_layout()
plt.show()