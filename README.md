# Multi-Bluetooth Audio Playback

Windows desktop app for connecting Bluetooth phones through Windows A2DP Sink / `AudioPlaybackConnection`, with up to five independently controlled phone channels.

## Mixer controls

- Five-channel connection target in the device picker.
- Per-phone Windows audio-session volume fader.
- Independent per-phone mute; muting does not disconnect the phone.
- Per-phone live input peak meter from the Bluetooth capture endpoint.
- Simultaneous audio sessions are summed by the Windows audio engine and sent to the current default Windows playback device. Set the laptop headphone/line-out as the Windows default output to feed an external mixer.
- The picker prevents starting a sixth connection.

## Bluetooth compatibility

Five simultaneous A2DP Sink streams depend on Windows, the Bluetooth adapter, firmware, driver and phone support. The application can control separate sessions only when Windows exposes them as separate active audio sessions. Five-phone hardware validation has not yet been performed; do not treat the five-device target as guaranteed on every laptop.

## Implementation

- `AudioPlaybackConnector2/src/core/WindowsAudioStreamPlatform.cpp` discovers each phone's Bluetooth capture endpoint and associated Windows audio session; it reads input peak level and applies per-session volume/mute.
- `AudioPlaybackConnector2/ui/DevicePickerView/DevicePickerView.xaml.cpp` renders the per-phone faders, mute switches and live meters.
- `AudioPlaybackConnector2/include/audio/FiveChannelMixer.hpp` and `src/audio/FiveChannelMixer.cpp` contain a portable, allocation-free five-bus stereo DSP core with independent gain/mute and Peak/RMS meters. The current Windows app uses Windows' native session mixer rather than duplicating the system audio engine.

## Build and tests

Open `AudioPlaybackConnector2.slnx` in Visual Studio 2022 with the Windows SDK, Windows App SDK, C++/WinRT and vcpkg dependencies restored. The Windows Actions workflow builds x64 and ARM64 and runs the upstream headless regression suite.

Portable DSP regression test:

```bash
./tests/run-five-channel-mixer-tests.sh
```

## License

See [LICENSE](LICENSE) and the upstream attribution in the source tree.
