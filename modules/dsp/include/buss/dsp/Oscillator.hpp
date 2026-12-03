#pragma once

#include <buss/core/AudioBuffer.hpp>

namespace buss::dsp
{
    // Phase is expressed in cycles, in the interval [0, 1).
    class SineOscillator
    {
    public:
        // Reject invalid rates, frequencies at/above Nyquist and invalid amplitudes.
        SineOscillator(double sampleRate, double frequency, double amplitude = 1.0);
        [[nodiscard]] core::Sample nextSample() noexcept;
        void reset() noexcept;
        // Render one sample per frame, duplicated across all channels.
        // Reject a buffer whose sample rate differs from the oscillator.
        void render(core::AudioBuffer& buffer);

    private:
        double sampleRate_;
        double increment_;
        double amplitude_;
        double phase_ = 0.0;
    };
}
