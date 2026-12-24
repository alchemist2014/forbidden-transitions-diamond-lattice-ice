#!/usr/bin/env bash
set -euo pipefail
python3 src/ice_enum.py
python3 src/ice_transfer.py
python3 src/ice_n3.py
echo "expected: n=1 -> 6, n=2 -> 2970, n=3 trace T^3 -> 21031880148"
