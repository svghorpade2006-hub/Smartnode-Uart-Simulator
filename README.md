# SmartNode – IoT Device Simulator with UART Communication

A C-based simulator that models multiple IoT sensor nodes (temperature, humidity, motion) and simulates how they communicate with a central gateway device using the UART protocol — including frame structuring, parity-based error detection, and circular-buffer (FIFO) handling.

Built and tested on Ubuntu Linux using GCC.

## What it does

- Simulates 3 sensor nodes, each generating realistic sensor readings every cycle
- Each node has a simple state machine: `IDLE`, `ACTIVE`, `ALERT`, `ERROR` — a reading crossing its threshold triggers an `ALERT` state
- Sensor readings are transmitted over a simulated UART link to a gateway device
- Each UART frame includes a start bit, data byte, even-parity bit, and stop bit — modeling real UART hardware framing
- The gateway validates parity on every received frame to detect corrupted data
- Includes a deliberate corrupted-frame test to prove the error detection works
- Uses a circular buffer to simulate a real UART FIFO, including buffer-full (overrun) handling

## How to build and run

```bash
make
make run
```

or manually:

```bash
gcc -Wall -Wextra -std=c99 -o smartnode main.c smartnode.c uart.c
./smartnode
```

## Files

| File | Purpose |
|---|---|
| `smartnode.h` | Struct/enum definitions for sensor nodes and UART devices |
| `smartnode.c` | Sensor node logic — reading simulation, state machine |
| `uart.c` | UART logic — framing, parity calculation, transmit/receive, buffer handling |
| `main.c` | Ties both together — runs the simulation cycles |
| `Makefile` | Build automation |

## Sample output

```
[INIT] Node 1 (TempSensor-A) initialized as Temperature sensor, threshold=40.0
[UART INIT] SensorUART initialized at 9600 baud
[READ] Node 1 (TempSensor-A): reading=22.98 -> state=ACTIVE
[TX] SensorUART -> GatewayUART : data=22 parity=1
[RX] GatewayUART received: 22 (parity OK)
[ERROR] GatewayUART: Parity check failed! data=42
```

## Why this project

Built while preparing for embedded systems interviews, to move beyond textbook UART theory and actually implement frame structuring, parity error detection, and buffer management myself.

## Possible future extensions

- Add SPI and I2C communication modules
- Add retry/timeout logic for lost frames
- Add a simple CLI to configure sensor thresholds at runtime
