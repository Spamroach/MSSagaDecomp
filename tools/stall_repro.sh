#!/usr/bin/env bash
# Repro loop for the intermittent _rwDMAForceBufferSwap stall (NOTES.md items 34-35).
# Runs the scripted route with MSSAGA_TRACE up to N times; stops at the first run whose B3D_Main
# counter stops advancing for the last ~30 s, keeping that run's logs in <out>/stall_hit.
# Create <out>/STOP to end the loop after the current run (stopping the background task does not
# end a running bash loop or its game process).
# Usage: bash tools/stall_repro.sh <out dir> [runs=8] [seconds=230] [extra env, e.g. PS2X_GS_ASYNC=0]
cd "$(dirname "$0")/.."
OUT=${1:?output directory}
RUNS=${2:-8}
SECS=${3:-230}
shift 3 2>/dev/null
EXTRA="$*"
DISC="$(pwd -W)/disc_extracted/SLUS_212.70"
mkdir -p "$OUT"
: > "$OUT/summary.txt"
for i in $(seq 1 "$RUNS"); do
    [ -e "$OUT/STOP" ] && { echo "stopped" >> "$OUT/summary.txt"; break; }
    R="$OUT/run$i"
    rm -rf "$R"; mkdir -p "$R"
    env $EXTRA MSSAGA_TRACE=1 MSSAGA_INPUT=47:start,51:down,54:cross,66:start,69:up,72:cross \
        timeout "$SECS" recomp/build/bin/Release/mssaga.exe "$DISC" > "$R/out.log" 2> "$R/err.log"
    last=$(grep "frame: B3D" "$R/out.log" | tail -1 | grep -o "B3D_Main=[0-9]*")
    prev=$(grep "frame: B3D" "$R/out.log" | tail -15 | head -1 | grep -o "B3D_Main=[0-9]*")
    deferred=$(grep -c "\[dmac\] delivering" "$R/err.log")
    echo "run $i: $prev -> $last deferred_dmac=$deferred" >> "$OUT/summary.txt"
    if [ -n "$last" ] && [ "$last" = "$prev" ]; then
        echo "STALLED in run $i" >> "$OUT/summary.txt"
        rm -rf "$OUT/stall_hit"; cp -r "$R" "$OUT/stall_hit"
        break
    fi
    rm -f "$R/out.log"   # keep the folder small; summary has the result
done
echo done >> "$OUT/summary.txt"
