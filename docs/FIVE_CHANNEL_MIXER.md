# Five-channel Bluetooth mixer engine

The C++20 DSP engine provides five independent stereo float32 input buses, per-channel gain (0.0–4.0 linear) and mute, master gain/mute, per-channel and master peak/RMS meters, clipping indication, NaN/Inf sanitization, output limiting and allocation-free processing.

## Audio host contract
The host must supply one independently captured/decoded stereo float32 buffer for each phone and call `Process()` with the five buffer pointers and frame count. Null means silence. The resulting stereo buffer is sent to the selected Windows render endpoint (normally laptop headphone/line-out).

## Windows Bluetooth limitation
`AudioPlaybackConnection` manages connection lifecycle; it does not hand the application a separate decoded PCM buffer per phone. A Windows ingress adapter is still required. Do not assume five phones automatically become five WASAPI capture endpoints: Windows, adapter firmware, driver and A2DP Sink implementation determine topology. If Windows presents one combined stream, per-phone metering/muting/mixing cannot be achieved from that stream.

The next gate is a Windows hardware probe with two phones, confirming distinct PCM sources/endpoints, then scaling to five. WASAPI capture/render and WinUI mixer integration follow only after that.

## Test
Run `./tests/run-five-channel-mixer-tests.sh` with a C++20 compiler. It validates DSP summing, four-channel mute/one-channel audible behavior, per-channel gain, master mute, meters and parameter validation. It does not validate Bluetooth concurrency, WASAPI, WinUI or physical output.
