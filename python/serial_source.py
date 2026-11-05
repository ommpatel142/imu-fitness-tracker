import serial


def read_serial(port, baud=115200):
    with serial.Serial(port, baud, timeout=1) as ser:
        ser.reset_input_buffer()
        yield "ax,ay,az,gx,gy,gz"

        while True:
            line = ser.readline().decode(errors="ignore").strip()
            parts = line.split(",")
            if len(parts) == 6 and all(p.lstrip("-").isdigit() for p in parts):
                yield line