#!/usr/bin/env bash
# Load the ESP-IDF environment, then run the real idf.py.
if ! . "$IDF_PATH/export.sh" >/tmp/idf-export.$$.log 2>&1; then
    cat /tmp/idf-export.$$.log >&2
    rm -f /tmp/idf-export.$$.log
    exit 1
fi
rm -f /tmp/idf-export.$$.log
exec python "$IDF_PATH/tools/idf.py" "$@"
