# ROCK-1 Bluetooth Audio

The normal hardware build stages the device code in a temporary directory. See [Building](../../BUILDING.md) and [source notices](../../LICENSING.md). The scripts apply the ROCK-1 changes to the bundled source files. Never run inject.py against a working tree.

The device streams stereo SBC over A2DP. Eight PCM blocks feed the foreground encoder. The media queue holds 56 packets. The display gives audio priority under load. Automatic recovery requires a prolonged stall (1.5 s) and at least 32 queued packets, and runs at most once per minute. Shorter gaps trigger service checks at 20, 8 or 4 ms intervals after 30, 60 or 100 ms respectively. Occupied hardware buffers remain under radio control.

## Read-only diagnostics

Connect one FM-1 running ROCK-1 via USB. Use Python with mido and python-rtmidi. Run the following scripts from this directory before powering down.

- soak.py reports cumulative stream time, render deadlines, stack and queue usage. Compare counter differences across a single uninterrupted connection.
- timing.py, stall.py and headroom.py show render and transmit intervals and buffer occupancy.
- adaptive.py --history reports recent channel switches. recovery.py measures local recovery activity and response gaps.

Packet handoff and receive counters cannot establish what the remote speaker played. A foreground task recorded at peak load does not establish its cause. See [hardware results](../../docs/MEMORY.md).
