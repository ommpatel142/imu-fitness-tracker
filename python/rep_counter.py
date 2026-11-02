from collections import deque

from simulator import simulate


class RepCounter:
    def __init__(self, high=5000, low=-5000, smooth=5):
        self.high = high
        self.low = low
        self.window = deque(maxlen=smooth)
        self.total = 0
        self.armed = False
        self.reps = 0

    def update(self, value):
        if len(self.window) == self.window.maxlen:
            self.total -= self.window[0]
        self.window.append(value)
        self.total += value
        smoothed = self.total / len(self.window)

        if not self.armed and smoothed < self.low:
            self.armed = True
        elif self.armed and smoothed > self.high:
            self.reps += 1
            self.armed = False
            return True
        return False


if __name__ == "__main__":
    counter = RepCounter()
    source = simulate()
    next(source)

    for line in source:
        ax = int(line.split(",")[0])
        if counter.update(ax):
            print(f"Rep {counter.reps}")