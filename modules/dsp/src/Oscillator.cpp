#include <buss/dsp/Oscillator.hpp>

#include <cmath>
#include <numbers>
#include <stdexcept>

namespace buss::dsp
{
    SineOscillator::SineOscillator(double sampleRate, double frequency, double amplitude)
        : sampleRate_(sampleRate), increment_(0.0), amplitude_(amplitude)
    {
        if (!std::isfinite(sampleRate) || sampleRate <= 0.0 ||
            !std::isfinite(frequency) || frequency < 0.0 || frequency >= sampleRate / 2.0 ||
            !std::isfinite(amplitude) || amplitude < 0.0 || amplitude > 1.0)
            throw std::invalid_argument("Invalid oscillator configuration");

        // Advance by frequency / sample rate cycles for each sample.
        increment_ = frequency / sampleRate;
    }

    core::Sample SineOscillator::nextSample() noexcept
    {
        const auto sample = static_cast<core::Sample>(
            amplitude_ * std::sin(2.0 * std::numbers::pi * phase_));
        phase_ += increment_;
        if (phase_ >= 1.0)
            phase_ -= 1.0;
        return sample;
    }

    void SineOscillator::reset() noexcept
    {
        phase_ = 0.0;
    }

    void SineOscillator::render(core::AudioBuffer& buffer)
    {
        if (buffer.format().sampleRate != sampleRate_)
            throw std::invalid_argument("Oscillator and buffer sample rates differ");

        auto samples = buffer.samples();
        const auto channels = buffer.channelCount();
        for (std::size_t i = 0; i < samples.size(); i += channels)
        {
            const auto sample = nextSample();
            for (std::size_t channel = 0; channel < channels; ++channel)
                samples[i + channel] = sample;
        }
    }
}
