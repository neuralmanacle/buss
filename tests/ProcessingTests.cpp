#include <buss/dsp/Processing.hpp>
#include <buss/dsp/pcm.h>
#include <gtest/gtest.h>
#include <array>
#include <chrono>
#include <cmath>
using namespace buss::dsp;
TEST(Processing, PCM) {
    float x[]={-1,0,0.5f,1}; int16_t q[4]; float y[4];
    ASSERT_EQ(buss_pcm16_encode(x,q,4),0);
    EXPECT_EQ(q[0],-32768); EXPECT_EQ(q[2],16384); EXPECT_EQ(q[3],32767);
    ASSERT_EQ(buss_pcm16_decode(q,y,4),0); EXPECT_FLOAT_EQ(y[2],0.5f);
    EXPECT_EQ(buss_pcm16_encode(nullptr,q,4),-1);
}
TEST(Processing, FixedPoint) {
    EXPECT_EQ(buss_q15_mul(16384,16384),8192);
    EXPECT_EQ(buss_q15_mul(INT16_MIN,INT16_MIN),INT16_MAX);
    EXPECT_EQ(buss_q31_mul(1073741824,1073741824),536870912);
    EXPECT_EQ(buss_q31_mul(INT32_MIN,INT32_MIN),INT32_MAX);
}
TEST(Processing, MixGainClip) {
    float a[]={0.5f,-0.5f}, b[]={0.5f,-0.5f};
    gain(a,2); mix(a,b); clip(a);
    EXPECT_FLOAT_EQ(a[0],1); EXPECT_FLOAT_EQ(a[1],-1);
}
TEST(Processing, Filters) {
    Fir f({0.5,0.5}); EXPECT_FLOAT_EQ(f.process(1),0.5f);
    EXPECT_FLOAT_EQ(f.process(0),0.5f); EXPECT_FLOAT_EQ(f.process(0),0);
    LowPass lp(48000,1000); float y=0;
    for(int i=0;i<1000;++i) y=lp.process(1);
    EXPECT_NEAR(y,1,1e-5);
}
TEST(Processing, FFT) {
    std::array<std::complex<double>,4> a={1.,0.,0.,0.};
    fft(a); for(auto x:a) EXPECT_NEAR(std::abs(x-1.),0,1e-10);
    fft(a,true); EXPECT_NEAR(std::abs(a[0]-1.),0,1e-10);
    for(int i=1;i<4;++i) EXPECT_NEAR(std::abs(a[i]),0,1e-10);
}
TEST(Processing, GeneratorAndFrequency) {
    buss::core::AudioFormat fmt{}; fmt.channels=1;
    buss::core::AudioBuffer b(fmt,1024);
    generate(b,Waveform::Sine,1500,0.5);
    EXPECT_NEAR(dominantFrequency(b.samples(),fmt.sampleRate),1500,1e-6);
    for(auto wave:{Waveform::Square,Waveform::Triangle,Waveform::Saw,Waveform::Noise}) {
        generate(b,wave,1500,0.5);
        for(float x:b.samples()) EXPECT_LE(std::abs(x),0.5f);
    }
}
TEST(Processing, WavRoundTrip) {
    buss::core::AudioFormat fmt{};
    buss::core::AudioBuffer b(fmt,32); generate(b,Waveform::Sine,440,0.5);
    auto path=std::filesystem::temp_directory_path()/("buss-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count())+".wav");
    struct Cleanup { std::filesystem::path p; ~Cleanup(){std::error_code ec;std::filesystem::remove(p,ec);} } cleanup{path};
    writeWav(path,b); auto w=readWav(path);
    EXPECT_EQ(w.rate,fmt.sampleRate); EXPECT_EQ(w.channels,fmt.channels);
    ASSERT_EQ(w.samples.size(),b.sampleCount());
    for(std::size_t i=0;i<w.samples.size();++i) EXPECT_NEAR(w.samples[i],b.samples()[i],1.0/32768);
}
