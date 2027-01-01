"""Read the Phase 3i hardware buffer and peak render counters."""
from rf_check import get, port, mido, struct
import json

def read():
    fields = ("ms full_20ms max_full_ms skipped_fills gaps_50ms gaps_100ms "
              "peak_us song_id task quiet_windows cooldown trial_plus_one "
              "sent dropped pcm_losses stalls").split()
    with mido.open_input(port(mido.get_input_names())) as rx, mido.open_output(port(mido.get_output_names())) as tx:
        row = dict(zip(fields, struct.unpack("<16I", get(tx, rx, 20))))
    if row["peak_us"]:
        row["genre_index"], piece = divmod(row["song_id"],10)
        row["piece"] = piece + 1
    return row

if __name__ == "__main__":
    print(json.dumps(read(),indent=2))
