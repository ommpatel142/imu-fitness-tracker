import random
import time


def simulate(rate_hz=50):
    ax = 0
    step = 400

    yield "ax,ay,az,gx,gy,gz"

    while True:
        ax += step
        if ax > 8000 or ax < -8000:
            step = -step

        ay = random.randint(-200, 200)
        az = 16384 + random.randint(-200, 200)
        gx = random.randint(-50, 50)
        gy = int(ax / 4)
        gz = random.randint(-50, 50)

        yield f"{ax},{ay},{az},{gx},{gy},{gz}"
        time.sleep(1 / rate_hz)


if __name__ == "__main__":
    for line in simulate():
        print(line)