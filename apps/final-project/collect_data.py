
import serial
import csv

ser = serial.Serial("/dev/tty.usbmodem1102", 38400, timeout=2)

with open("readings.csv", "w", newline="") as f:
    writer = csv.writer(f)
    writer.writerow(["ax", "ay", "az", "gx", "gy", "gz"])

    count = 0

    while count < 500:
        line = ser.readline().decode(errors="replace").strip()

        try:
            values = [float(v) for v in line.split(",")]

            if len(values) == 6:
                writer.writerow(values)
                count += 1

        except ValueError:
            continue

ser.close()
print("Saved", count, "readings!")