#pragma once
#include <buss/core/AudioBuffer.hpp>
#include <complex>
#include <span>
#include <vector>
#include <cstdint>
#include <filesystem>

namespace buss::dsp {
enum class Waveform { Sine, Square, Triangle, Saw, Noise };
void generate(core::AudioBuffer&, Waveform, double frequency, double amplitude, std::uint32_t seed = 1);
void gain(std::span<float>, float factor);
void clip(std::span<float>);
void mix(std::span<float> destination, std::span<const float> source, float factor = 1);
class Fir {
    std::vector<double> taps_, history_;
    std::size_t cursor_ = 0;
public:
    explicit Fir(std::vector<double> taps);
    float process(float sample);
};
class LowPass {
    double alpha_, state_ = 0;
public:
    LowPass(double rate, double cutoff);
    float process(float sample);
};
void fft(std::span<std::complex<double>> values, bool inverse = false);
double dominantFrequency(std::span<const float> mono, double rate);
void writeWav(const std::filesystem::path&, const core::AudioBuffer&);
struct WavData {
    std::uint32_t rate;
    std::uint16_t channels;
    std::vector<float> samples;
};
WavData readWav(const std::filesystem::path&);
}
