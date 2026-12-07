#include <buss/dsp/Processing.hpp>
#include <chrono>
#include <iostream>
#include <exception>
int main(int argc,char** argv) {
    try {
        buss::core::AudioFormat fmt{}; fmt.channels=1;
        buss::core::AudioBuffer b(fmt,65536);
        auto start=std::chrono::steady_clock::now();
        buss::dsp::generate(b,buss::dsp::Waveform::Sine,1500,0.5);
        auto mid=std::chrono::steady_clock::now();
        auto f=buss::dsp::dominantFrequency(b.samples(),fmt.sampleRate);
        auto end=std::chrono::steady_clock::now();
        buss::dsp::writeWav(argc>1?argv[1]:"buss-tone.wav",b);
        std::cout<<"Frequency estimate: "<<f<<" Hz\nGeneration ms: "<<std::chrono::duration<double,std::milli>(mid-start).count()<<"\nAnalysis ms: "<<std::chrono::duration<double,std::milli>(end-mid).count()<<'\n';
    } catch(const std::exception& e) {std::cerr<<e.what()<<'\n';return 1;}
}
