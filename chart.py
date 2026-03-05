import socket
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

FS = 16000
FRAME = 256
DISPLAY = 1024

sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
sock.connect(("10.121.243.123", 5000))
x = np.arange(DISPLAY)
buffer = np.zeros(DISPLAY)

fig, ax = plt.subplots()
line, = ax.plot(x, buffer)
ax.set_ylim(-10000, 10000)
ax.set_xlim(0, DISPLAY)

def update(frame):
    global buffer

    sock.setblocking(False)
    latest = None

    try:
        while True:
            data = sock.recv(FRAME * 2)
            if len(data) == FRAME * 2:
                latest = np.frombuffer(data, dtype=np.int16)
    except:
        pass

    if latest is not None:
        buffer = np.roll(buffer, -FRAME)
        buffer[-FRAME:] = latest
        line.set_ydata(buffer)

    return line,


ani = FuncAnimation(fig, update, interval=15)
plt.show()
