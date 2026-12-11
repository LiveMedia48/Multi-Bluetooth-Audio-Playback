#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CXX="${CXX:-g++}"
OUT="${TMPDIR:-/tmp}/five-channel-mixer-tests"
"$CXX" -std=c++20 -O2 -Wall -Wextra -Wpedantic -I"$ROOT/AudioPlaybackConnector2/include" "$ROOT/tests/FiveChannelMixerTests.cpp" "$ROOT/AudioPlaybackConnector2/src/audio/FiveChannelMixer.cpp" -o "$OUT"
"$OUT"
