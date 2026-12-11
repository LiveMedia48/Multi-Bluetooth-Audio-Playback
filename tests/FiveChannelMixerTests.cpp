#include "../AudioPlaybackConnector2/include/audio/FiveChannelMixer.hpp"
#include <array>
#include <cassert>
#include <cmath>
#include <iostream>
using apc::audio::FiveChannelMixer;
int main() {
    FiveChannelMixer m;
    std::array<std::array<float, 8>, 5> src{};
    std::array<float const*, 5> in{};
    for (std::size_t c = 0; c < 5; ++c) {
        for (std::size_t i = 0; i < 8; i += 2) {
            src[c][i] = 0.1F * float(c + 1);
            src[c][i + 1] = -0.1F * float(c + 1);
        }
        in[c] = src[c].data();
    }
    std::array<float, 8> out{};
    m.Process(in, out.data(), 4);
    assert(std::abs(out[0] - 1.0F) < 0.0001F);
    assert(std::abs(out[1] + 1.0F) < 0.0001F);
    for (std::size_t c = 0; c < 5; ++c)
        assert(m.SetChannelMuted(c, c != 2));
    m.Process(in, out.data(), 4);
    assert(std::abs(out[0] - 0.3F) < 0.0001F);
    assert(std::abs(out[1] + 0.3F) < 0.0001F);
    assert(m.GetChannelMeter(2).PeakLeft > 0.29F);
    assert(m.GetChannelMeter(0).PeakLeft == 0.0F);
    assert(m.SetChannelMuted(0, false));
    assert(m.SetChannelGain(0, 0.5F));
    assert(m.SetMasterGain(0.5F));
    m.Process(in, out.data(), 4);
    assert(std::abs(out[0] - 0.175F) < 0.0001F);
    assert(!m.SetChannelGain(5, 1));
    assert(!m.SetChannelGain(0, -1));
    assert(!m.SetMasterGain(NAN));
    assert(m.SetMasterMuted(true));
    m.Process(in, out.data(), 4);
    for (float x : out)
        assert(x == 0.0F);
    std::cout << "PASS: five-input summing, independent mute, per-channel gain, master mute, meters, validation\n";
}
