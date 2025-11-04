Sensor Queue Demo
=================

This small C module implements a timestamped sensor reading queue using a linked list.

Files added
- `sensor.h` - public API for the sensor queue
- `sensor.c` - implementation
- `sensor_demo.c` - small demo that simulates periodic sensor readings, shows averages,
  and purges old readings by time window and size

Build

From the `project` folder run:

```bash
gcc -std=c11 -Wall -O2 sensor.c sensor_demo.c -o sensor_demo
```

Run

```bash
./sensor_demo
```

Notes
- The queue stores timestamps as seconds (time_t). If you need millisecond precision,
  the API and implementation can be extended to use `struct timeval` or `clock_gettime`.
- Average is computed in O(1) using a running sum. Purging adjusts the sum accordingly.
