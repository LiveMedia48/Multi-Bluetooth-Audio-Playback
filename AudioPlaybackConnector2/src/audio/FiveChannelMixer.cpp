#include <audio/FiveChannelMixer.hpp>
#include <algorithm>
#include <cmath>
namespace apc::audio {
FiveChannelMixer::FiveChannelMixer() noexcept {
    for (std::size_t i = 0; i < kMixerChannelCount; ++i) {
        m_channelGain[i].store(1.0F);
        m_channelMuted[i].store(false);
    }
}
bool FiveChannelMixer::SetChannelGain(std::size_t c, float g) noexcept {
    if (c >= kMixerChannelCount || !std::isfinite(g) || g < 0.0F || g > 4.0F) return false;
    m_channelGain[c].store(g, std::memory_order_release);
    return true;
}
bool FiveChannelMixer::SetChannelMuted(std::size_t c, bool m) noexcept {
    if (c >= kMixerChannelCount) return false;
    m_channelMuted[c].store(m, std::memory_order_release);
    return true;
}
bool FiveChannelMixer::SetMasterGain(float g) noexcept {
    if (!std::isfinite(g) || g < 0.0F || g > 4.0F) return false;
    m_masterGain.store(g, std::memory_order_release);
    return true;
}
bool FiveChannelMixer::SetMasterMuted(bool m) noexcept {
    m_masterMuted.store(m, std::memory_order_release);
    return true;
}
float FiveChannelMixer::GetChannelGain(std::size_t c) const noexcept {
    return c < kMixerChannelCount ? m_channelGain[c].load(std::memory_order_acquire) : 0.0F;
}
bool FiveChannelMixer::IsChannelMuted(std::size_t c) const noexcept {
    return c >= kMixerChannelCount || m_channelMuted[c].load(std::memory_order_acquire);
}
float FiveChannelMixer::GetMasterGain() const noexcept {
    return m_masterGain.load(std::memory_order_acquire);
}
bool FiveChannelMixer::IsMasterMuted() const noexcept {
    return m_masterMuted.load(std::memory_order_acquire);
}
float FiveChannelMixer::Sanitize(float v) noexcept {
    return std::isfinite(v) ? std::clamp(v, -1.0F, 1.0F) : 0.0F;
}
ChannelMeter FiveChannelMixer::ReadMeter(AtomicMeter const& m) noexcept {
    return {m.PeakLeft.load(), m.PeakRight.load(), m.RmsLeft.load(), m.RmsRight.load(), m.Clipped.load()};
}
void FiveChannelMixer::PublishMeter(AtomicMeter& m, float pl, float pr, float rl, float rr, bool c) noexcept {
    m.PeakLeft.store(pl);
    m.PeakRight.store(pr);
    m.RmsLeft.store(rl);
    m.RmsRight.store(rr);
    m.Clipped.store(c);
}
ChannelMeter FiveChannelMixer::GetChannelMeter(std::size_t c) const noexcept {
    return c < kMixerChannelCount ? ReadMeter(m_channelMeters[c]) : ChannelMeter{};
}
ChannelMeter FiveChannelMixer::GetMasterMeter() const noexcept {
    return ReadMeter(m_masterMeter);
}
void FiveChannelMixer::Process(std::array<float const*, kMixerChannelCount> const& in,
                               float* out,
                               std::size_t frames) noexcept {
    if (!out) return;
    std::array<float, kMixerChannelCount> pl{}, pr{}, sl{}, sr{};
    float mpl = 0, mpr = 0, msl = 0, msr = 0;
    bool clipped = false;
    const float mg =
        m_masterMuted.load(std::memory_order_acquire) ? 0.0F : m_masterGain.load(std::memory_order_acquire);
    for (std::size_t f = 0; f < frames; ++f) {
        float l = 0, r = 0;
        const auto s = f * 2;
        for (std::size_t c = 0; c < kMixerChannelCount; ++c) {
            const float g = m_channelMuted[c].load(std::memory_order_acquire)
                                ? 0.0F
                                : m_channelGain[c].load(std::memory_order_acquire);
            const float il = in[c] ? Sanitize(in[c][s]) : 0.0F, ir = in[c] ? Sanitize(in[c][s + 1]) : 0.0F;
            const float cl = il * g, cr = ir * g;
            pl[c] = std::max(pl[c], std::abs(cl));
            pr[c] = std::max(pr[c], std::abs(cr));
            sl[c] += cl * cl;
            sr[c] += cr * cr;
            l += cl;
            r += cr;
        }
        const float preL = l * mg, preR = r * mg;
        clipped = clipped || std::abs(preL) > 1.0F || std::abs(preR) > 1.0F;
        out[s] = Sanitize(preL);
        out[s + 1] = Sanitize(preR);
        mpl = std::max(mpl, std::abs(out[s]));
        mpr = std::max(mpr, std::abs(out[s + 1]));
        msl += out[s] * out[s];
        msr += out[s + 1] * out[s + 1];
    }
    const float d = frames ? 1.0F / static_cast<float>(frames) : 0.0F;
    for (std::size_t c = 0; c < kMixerChannelCount; ++c)
        PublishMeter(m_channelMeters[c],
                     pl[c],
                     pr[c],
                     std::sqrt(sl[c] * d),
                     std::sqrt(sr[c] * d),
                     pl[c] >= 1.0F || pr[c] >= 1.0F);
    PublishMeter(m_masterMeter, mpl, mpr, std::sqrt(msl * d), std::sqrt(msr * d), clipped);
}
void FiveChannelMixer::ResetMeters() noexcept {
    for (auto& m : m_channelMeters)
        PublishMeter(m, 0, 0, 0, 0, false);
    PublishMeter(m_masterMeter, 0, 0, 0, 0, false);
}
} // namespace apc::audio
