#pragma once
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
namespace apc::audio {
inline constexpr std::size_t kMixerChannelCount = 5;
struct ChannelMeter final {
    float PeakLeft = 0.0F, PeakRight = 0.0F, RmsLeft = 0.0F, RmsRight = 0.0F;
    bool Clipped = false;
};
class FiveChannelMixer final {
public:
    FiveChannelMixer() noexcept;
    [[nodiscard]] bool SetChannelGain(std::size_t channel, float linearGain) noexcept;
    [[nodiscard]] bool SetChannelMuted(std::size_t channel, bool muted) noexcept;
    [[nodiscard]] bool SetMasterGain(float linearGain) noexcept;
    [[nodiscard]] bool SetMasterMuted(bool muted) noexcept;
    [[nodiscard]] float GetChannelGain(std::size_t channel) const noexcept;
    [[nodiscard]] bool IsChannelMuted(std::size_t channel) const noexcept;
    [[nodiscard]] float GetMasterGain() const noexcept;
    [[nodiscard]] bool IsMasterMuted() const noexcept;
    [[nodiscard]] ChannelMeter GetChannelMeter(std::size_t channel) const noexcept;
    [[nodiscard]] ChannelMeter GetMasterMeter() const noexcept;
    void
    Process(std::array<float const*, kMixerChannelCount> const& inputs, float* output, std::size_t frameCount) noexcept;
    void ResetMeters() noexcept;

private:
    struct AtomicMeter final {
        std::atomic<float> PeakLeft{0}, PeakRight{0}, RmsLeft{0}, RmsRight{0};
        std::atomic<bool> Clipped{false};
    };
    static float Sanitize(float value) noexcept;
    static ChannelMeter ReadMeter(AtomicMeter const& meter) noexcept;
    static void
    PublishMeter(AtomicMeter& meter, float peakL, float peakR, float rmsL, float rmsR, bool clipped) noexcept;
    std::array<std::atomic<float>, kMixerChannelCount> m_channelGain{};
    std::array<std::atomic<bool>, kMixerChannelCount> m_channelMuted{};
    std::array<AtomicMeter, kMixerChannelCount> m_channelMeters{};
    std::atomic<float> m_masterGain{1.0F};
    std::atomic<bool> m_masterMuted{false};
    AtomicMeter m_masterMeter{};
};
} // namespace apc::audio
