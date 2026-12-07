#include <buss/dsp/Processing.hpp>
#include <algorithm>
#include <cmath>
#include <numbers>
#include <random>
#include <stdexcept>
#include <utility>

namespace buss::dsp {
void generate(core::AudioBuffer& b, Waveform wave, double f, double a, std::uint32_t seed) {
    const double rate=b.format().sampleRate;
    if (!std::isfinite(f)||f<0||f>=rate/2||!std::isfinite(a)||a<0||a>1)
        throw std::invalid_argument("invalid generator parameters");
    std::mt19937 rng(seed);
    double p=0;
    for (std::size_t i=0;i<b.frameCount();++i) {
        double x=0;
        switch(wave) {
            case Waveform::Sine: x=std::sin(2*std::numbers::pi*p); break;
            case Waveform::Square: x=p<0.5?1:-1; break;
            case Waveform::Triangle: x=1-4*std::abs(p-0.5); break;
            case Waveform::Saw: x=2*p-1; break;
            case Waveform::Noise: x=2.0*rng()/rng.max()-1; break;
            default: throw std::invalid_argument("unknown waveform");
        }
        for (core::ChannelCount c=0;c<b.channelCount();++c) b.at(i,c)=static_cast<float>(a*x);
        p+=f/rate; if(p>=1) p-=1;
    }
}
void gain(std::span<float> x,float g) {
    if(!std::isfinite(g)) throw std::invalid_argument("invalid gain");
    for(auto& s:x) s*=g;
}
void clip(std::span<float> x) { for(auto& s:x) s=std::clamp(s,-1.f,1.f); }
void mix(std::span<float> d,std::span<const float> s,float g) {
    if(d.size()!=s.size()||!std::isfinite(g)) throw std::invalid_argument("invalid mix");
    for(std::size_t i=0;i<d.size();++i) d[i]+=g*s[i];
}
Fir::Fir(std::vector<double> taps):taps_(std::move(taps)),history_(taps_.size()) {
    if(taps_.empty()||!std::all_of(taps_.begin(),taps_.end(),[](double x){return std::isfinite(x);}))
        throw std::invalid_argument("invalid FIR taps");
}
float Fir::process(float x) {
    history_[cursor_]=x;
    double y=0; auto j=cursor_;
    for(auto h:taps_) { y+=h*history_[j]; j=j?j-1:history_.size()-1; }
    cursor_=(cursor_+1)%history_.size(); return static_cast<float>(y);
}
LowPass::LowPass(double rate,double cutoff) {
    if(!std::isfinite(rate)||!std::isfinite(cutoff)||rate<=0||cutoff<=0||cutoff>=rate/2)
        throw std::invalid_argument("invalid cutoff");
    alpha_=-std::expm1(-2*std::numbers::pi*cutoff/rate);
}
float LowPass::process(float x) { state_+=alpha_*(x-state_); return static_cast<float>(state_); }
void fft(std::span<std::complex<double>> a,bool inverse) {
    const auto n=a.size();
    if(!n||(n&(n-1))) throw std::invalid_argument("FFT size must be power of two");
    for(std::size_t i=1,j=0;i<n;++i) {
        auto bit=n>>1;
        for(;j&bit;bit>>=1) j^=bit;
        j^=bit; if(i<j) std::swap(a[i],a[j]);
    }
    for(std::size_t len=2;len<=n;) {
        auto wlen=std::polar(1.0,(inverse?2:-2)*std::numbers::pi/static_cast<double>(len));
        for(std::size_t i=0;i<n;i+=len) {
            std::complex<double> w=1;
            for(std::size_t j=0;j<len/2;++j) {
                auto u=a[i+j],v=a[i+j+len/2]*w;
                a[i+j]=u+v; a[i+j+len/2]=u-v; w*=wlen;
            }
        }
        if(len==n) break;
        len*=2;
    }
    if(inverse) for(auto& x:a) x/=static_cast<double>(n);
}
double dominantFrequency(std::span<const float> mono,double rate) {
    if(!std::isfinite(rate)||rate<=0||mono.size()<4) throw std::invalid_argument("invalid analysis input");
    std::vector<std::complex<double>> a(mono.size());
    for(std::size_t i=0;i<a.size();++i) a[i]=mono[i]*(0.5-0.5*std::cos(2*std::numbers::pi*i/(a.size()-1)));
    fft(a); std::size_t best=0; double peak=0;
    for(std::size_t i=1;i<=a.size()/2;++i) if(std::norm(a[i])>peak) {peak=std::norm(a[i]);best=i;}
    return best*rate/a.size();
}
}
