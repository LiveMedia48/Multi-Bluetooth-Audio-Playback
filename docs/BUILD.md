# Build and verification

## Portable mixer regression
Requires a C++20 compiler (GCC or Clang):
```bash
bash tests/run-five-channel-mixer-tests.sh
```

## Windows application build
Open `AudioPlaybackConnector2.slnx` in Visual Studio 2022 with the Desktop development with C++ workload, Windows 10/11 SDK, Windows App SDK, C++/WinRT and the dependencies declared in `vcpkg.json`. Select x64 Debug and build the solution.

The portable DSP test does not replace a Windows build or hardware validation. Bluetooth multi-source ingress and WASAPI integration are tracked in `MULTI_DEVICE_STATUS.md`.
