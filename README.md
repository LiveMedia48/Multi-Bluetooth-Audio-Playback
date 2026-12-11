# Multi-Bluetooth Audio Playback

Windows desktop development project for receiving Bluetooth phone audio and mixing up to five independent stereo inputs to the laptop headphone/line-out.

## Five-channel mixer core
- Five independent stereo input buses.
- Per-channel gain and mute; muting does not disconnect a Bluetooth device.
- Master gain and mute.
- Per-channel and master Peak/RMS meters and clipping indication.
- Non-finite sample sanitization and output limiting.
- Allocation-free C++20 processing callback.

See [mixer documentation](docs/FIVE_CHANNEL_MIXER.md) and [implementation status](MULTI_DEVICE_STATUS.md).

## Windows Bluetooth limitation
Windows `AudioPlaybackConnection` manages connection lifecycle; it does not automatically expose five independent decoded PCM buffers. A Windows Bluetooth ingress implementation must provide one separately addressable PCM stream per phone before independent meters, faders and mute can work. Windows version, adapter firmware, driver and A2DP Sink support determine whether five simultaneous phone streams are possible.

The DSP core and portable tests are implemented. Windows PCM ingress, WASAPI render, mixer UI, Windows build and five-phone hardware validation are not complete. This is development source, not an installable release.

## Build
The Windows application uses Visual Studio 2022, Windows SDK, Windows App SDK and C++/WinRT. Open `AudioPlaybackConnector2.slnx` and follow `docs/BUILD.md`.

Run the portable test with a C++20 compiler:
```bash
./tests/run-five-channel-mixer-tests.sh
```

## License
See [LICENSE](LICENSE) and upstream attribution in the source tree.
