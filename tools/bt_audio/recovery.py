"""Read the Phase 3j RX observation and recovery counters."""
from rf_check import get, port, mido, struct
import json

def read():
    fields = ("ms max_rx_age_ms peak_rx_age_ms repeat_gaps quiet_gaps flow_gaps "
              "relief urgent catchups targeted resets full_span peak_ms peak_good peak_bad stalls").split()
    with mido.open_input(port(mido.get_input_names())) as rx, mido.open_output(port(mido.get_output_names())) as tx:
        row = dict(zip(fields, struct.unpack("<16I", get(tx, rx, 21))))
    return row

if __name__ == "__main__":
    print(json.dumps(read(),indent=2))
