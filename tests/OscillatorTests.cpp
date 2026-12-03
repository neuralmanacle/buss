#include <buss/dsp/Oscillator.hpp>
#include <gtest/gtest.h>
#include <stdexcept>

using buss::dsp::SineOscillator;

TEST(SineOscillator, QuarterCycleSamples)
{
    SineOscillator oscillator(48000, 12000, 0.5);
    EXPECT_NEAR(oscillator.nextSample(), 0.0, 1e-6);
    EXPECT_NEAR(oscillator.nextSample(), 0.5, 1e-6);
    EXPECT_NEAR(oscillator.nextSample(), 0.0, 1e-6);
    EXPECT_NEAR(oscillator.nextSample(), -0.5, 1e-6);
    EXPECT_NEAR(oscillator.nextSample(), 0.0, 1e-6);
}

TEST(SineOscillator, RejectsNyquist)
{
    EXPECT_THROW(SineOscillator(48000, 24000), std::invalid_argument);
}

TEST(SineOscillator, ResetRestoresInitialPhase)
{
    SineOscillator oscillator(48000, 440);
    (void) oscillator.nextSample();
    (void) oscillator.nextSample();
    oscillator.reset();
    EXPECT_FLOAT_EQ(oscillator.nextSample(), 0.0f);
}

TEST(SineOscillator, PreservesPhaseAcrossStereoBuffers)
{
    buss::core::AudioFormat format{};
    format.sampleRate = 48000;
    format.channels = 2;
    buss::core::AudioBuffer first(format, 3);
    buss::core::AudioBuffer second(format, 5);
    SineOscillator oscillator(48000, 440);
    SineOscillator reference(48000, 440);
    oscillator.render(first);
    oscillator.render(second);
    for (auto* buffer : {&first, &second})
        for (buss::core::FrameCount frame = 0; frame < buffer->frameCount(); ++frame)
        {
            const auto expected = reference.nextSample();
            EXPECT_FLOAT_EQ(buffer->at(frame, 0), expected);
            EXPECT_FLOAT_EQ(buffer->at(frame, 1), expected);
        }
}
