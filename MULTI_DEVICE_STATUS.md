# Multi-device / five-channel mixer implementation status

- [x] Restore the complete upstream Windows application source into this repository.
- [x] Connect multiple Bluetooth A2DP Sink devices through the existing Windows connection service.
- [x] Limit the device-picker connection target to five connected phones.
- [x] Independent per-phone Windows audio-session volume faders.
- [x] Independent per-phone mute switches; mute does not disconnect the phone.
- [x] Live per-phone input peak meters from each Bluetooth capture endpoint.
- [x] Windows audio engine sums active sessions to the current default playback endpoint.
- [x] Portable five-bus stereo DSP core with independent gain/mute and Peak/RMS meters.
- [x] Portable DSP regression tests pass.
- [x] Windows x64 headless build/tests pass with precompiled headers disabled.
- [x] Windows ARM64 headless cross-build passes.
- [ ] Final full WinUI application build after the latest mixer UI patch.
- [ ] Five-phone hardware acceptance test on the target Bluetooth adapter.
- [ ] Verify external mixer output using the laptop headphone/line-out as Windows default output.
- [ ] Release packaging and latency/stability validation.

## Runtime design

The Windows application uses the operating system's independent audio sessions for each phone. Each session has its own volume and mute control; Windows performs the final stereo summing to the selected playback endpoint. This avoids creating a second audio engine or trying to capture and decode Bluetooth PCM in the application.

The five-bus DSP core remains available as a portable module for future direct PCM ingress integration. It is not the active Windows runtime summing path.

## Hardware limitation

Five simultaneous A2DP Sink streams depend on Windows, the Bluetooth adapter, firmware, driver and phone support. The application can only meter and control a phone independently when Windows exposes its capture endpoint and audio session separately. The five-phone hardware test remains pending.
