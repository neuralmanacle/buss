#include <buss/dsp/Processing.hpp>
#include <buss/dsp/pcm.h>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <string>
#include <bit>

namespace {
void put(std::ostream& s,std::uint32_t v,int n) { for(int i=0;i<n;++i) s.put(static_cast<char>((v>>(8*i))&255)); }
std::uint32_t get(std::istream& s,int n) {
    std::uint32_t v=0; for(int i=0;i<n;++i) { int c=s.get(); if(c==EOF) throw std::runtime_error("truncated WAV"); v|=static_cast<std::uint32_t>(c)<<(8*i); } return v;
}
std::string tag(std::istream& s) { std::string t(4,' '); if(!s.read(t.data(),4)) throw std::runtime_error("truncated WAV tag"); return t; }
}
namespace buss::dsp {
void writeWav(const std::filesystem::path& path,const core::AudioBuffer& b) {
    auto rate=b.format().sampleRate; auto channels=b.channelCount();
    if(!channels||channels>32767||rate>UINT32_MAX/(2*channels)||b.sampleCount()>(UINT32_MAX-36)/2)
        throw std::invalid_argument("WAV size or format exceeds PCM16 limits");
    auto bytes=static_cast<std::uint32_t>(b.sampleCount()*2);
    std::ofstream s(path,std::ios::binary);
    if(!s) throw std::runtime_error("cannot open WAV");
    s.write("RIFF",4);put(s,36+bytes,4);s.write("WAVEfmt ",8);put(s,16,4);
    put(s,1,2);put(s,channels,2);put(s,rate,4);put(s,rate*channels*2,4);put(s,channels*2,2);put(s,16,2);
    s.write("data",4);put(s,bytes,4);
    for(float x:b.samples()) { int16_t q; buss_pcm16_encode(&x,&q,1);put(s,static_cast<std::uint16_t>(q),2); }
    s.close();if(!s) throw std::runtime_error("WAV write failed");
}
WavData readWav(const std::filesystem::path& path) {
    std::ifstream s(path,std::ios::binary);
    if(tag(s)!="RIFF") throw std::runtime_error("not RIFF");
    auto remaining=get(s,4);
    if(remaining<4||tag(s)!="WAVE") throw std::runtime_error("not WAVE");
    remaining-=4;
    WavData out{}; bool fmt=false;
    while(remaining>=8) {
        auto id=tag(s);auto size=get(s,4);remaining-=8;
        if(static_cast<std::uint64_t>(size)+(size&1)>remaining) throw std::runtime_error("invalid chunk size");
        if(id=="fmt ") {
            if(size<16||get(s,2)!=1) throw std::runtime_error("only PCM supported");
            out.channels=static_cast<std::uint16_t>(get(s,2));out.rate=get(s,4);
            auto byteRate=get(s,4),align=get(s,2),bits=get(s,2);
            if(!out.channels||!out.rate||bits!=16||align!=2u*out.channels||byteRate!=static_cast<std::uint64_t>(out.rate)*align) throw std::runtime_error("invalid PCM16 format");
            s.seekg(size-16,std::ios::cur);fmt=true;
        } else if(id=="data") {
            if(!fmt||size%(2u*out.channels)) throw std::runtime_error("invalid data chunk");
            // Check actual file length before allocating.
            auto start=s.tellg();s.seekg(0,std::ios::end);auto end=s.tellg();
            if(start<0||end-start<static_cast<std::streamoff>(size)) throw std::runtime_error("truncated data");
            s.seekg(start);out.samples.resize(size/2);
            for(auto& x:out.samples) {auto q=std::bit_cast<int16_t>(static_cast<std::uint16_t>(get(s,2)));buss_pcm16_decode(&q,&x,1);}
            return out;
        } else s.seekg(size,std::ios::cur);
        if(size&1) s.seekg(1,std::ios::cur);
        if(!s) throw std::runtime_error("invalid WAV chunk");
        remaining-=size+(size&1);
    }
    throw std::runtime_error("missing data chunk");
}
}
