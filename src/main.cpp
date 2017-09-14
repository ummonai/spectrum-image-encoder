#include <iostream>
#include <math.h>
#include <cstdint> //max int
#include "CImg.h"
#include "../include/WavFile.h"

uint32_t getGrayscale(cimg_library::CImg<u_char> &src, uint32_t x, uint32_t y) {
    uint32_t grayscale = static_cast<uint32_t>((src(x,y,0,0) * 0.299f) + (src(x,y,0,1) * 0.587f) + (src(x,y,0,2) * 0.114f));
    return grayscale;
}

int main(int argc, char *argv[]) {
    cimg_library::CImg<u_char> src("../other/kalrinek.png");
    uint32_t spectralRes = 512;
    double lowFreqLimit = 20.0;
    double highFreqLimit = 18000.0;
    uint32_t pixelPerSecond = 128;
    uint32_t fs = 44100;
    double amplitude = 1.0 / static_cast<double>(spectralRes);
    amplitude = 1.0;

    double freqStepHz = (highFreqLimit-lowFreqLimit)/static_cast<double>(spectralRes);
    uint32_t timeStepSamples = fs / pixelPerSecond;

    std::cout << std::fixed << std::setprecision(3) << "freqStepHz: " << freqStepHz << std::endl;
    std::cout << "timeStepSamples: " << timeStepSamples << std::endl;

    double ratio = src.width()/static_cast<double>(src.height());
    std::cout << "ratio: " << std::fixed << std::setprecision(3) << ratio << std::endl;
    std::cout << "original: x: " << src.width() << " y: " << src.height() << std::endl;
    src.resize(spectralRes * ratio, spectralRes);
    std::cout << "resized: x: " << src.width() << " y: " << src.height() << std::endl;

    std::vector<int16_t> buffer;
    buffer.resize(timeStepSamples*src.width(), 0);

    uint32_t tailoffSamples = 20;
    double tailoffDecrement = 1.0 / tailoffSamples;

    uint32_t cnt = 0;

    for (uint32_t y=0; y<src.height(); ++y) {
        for (uint32_t x=0; x<src.width(); ++x) {
            //while( getGrayscale(src,cnt,y) == getGrayscale(src,cnt+1,y) ) {
            //    ++cnt;
            //}
            double currFreq = y * freqStepHz;
            //amplitude = (1.0 - (getGrayscale(src,x,y) / 256.0)) / 512.0;
            amplitude = (getGrayscale(src,x,y) / 256.0) / 512.0;
            for(uint32_t it=0; it < timeStepSamples; ++it) {
                double sampleD = amplitude * std::sin((2 * M_PIl * it * currFreq) / fs);


                if(it >= timeStepSamples - tailoffSamples) {
                    cnt++;
                    sampleD = sampleD * (1-(cnt*tailoffDecrement));

                }

                uint16_t sample = static_cast<int16_t>(sampleD * INT16_MAX);

                buffer[(x*timeStepSamples)+it] = buffer[(x*timeStepSamples)+it] + sample;
            }

            //x = x + cnt;
            cnt = 0;
        }

    }

    auto outputWav = std::unique_ptr<wf::WavFile>(new wf::WavFile());
    outputWav->save(buffer, fs, "../other/spect.wav");

    /*
    cimg_library::CImg<u_char> dst(src.width(), src.height(), 1, 3);

    for (uint32_t y=0; y<src.height(); ++y)
        for (uint32_t x=0; x<src.width(); ++x) {
            // rgb to grayscale conversion: 0.299R + 0.587G + 0.114B
            uint32_t grayscale = static_cast<uint32_t>((src(x,y,0,0) * 0.299f) + (src(x,y,0,1) * 0.587f) + (src(x,y,0,2) * 0.114f));
            const uint32_t color[] = {grayscale, grayscale, grayscale};
            dst.draw_point(x,y,color);

            //color access
            //std::cout << x << "," << y << ": ";
            //std::cout << "R: " << static_cast<uint32_t>(src(x,y,0,0));
            //std::cout << "G: " << static_cast<uint32_t>(src(x,y,0,1));
            //std::cout << "B: " << static_cast<uint32_t>(src(x,y,0,2)) << std::endl;

        }
    dst.save("../other/output.png");

    auto srcWav = std::unique_ptr<wf::WavFile>(new wf::WavFile("../other/input.wav"));

    std::cout << "------------------------------------------" << std::endl;
    std::cout << "ChunkId: " << srcWav->GetChunkId() << std::endl;
    std::cout << "ChunkSize: " << srcWav->GetChunkSize() << std::endl;
    std::cout << "Format: " << srcWav->GetFormat() << std::endl;
    std::cout << "Subchunk1Id: " << srcWav->GetSubchunk1Id() << std::endl;
    std::cout << "Subchunk1Size: " << srcWav->GetSubchunk1Size() << std::endl;
    std::cout << "AudioFormat: " << srcWav->GetAudioFormat() << std::endl;
    std::cout << "ChannelsNum: " << srcWav->GetChannelsNum() << std::endl;
    std::cout << "SampleRate: " << srcWav->GetSampleRate() << std::endl;
    std::cout << "ByteRate: " << srcWav->GetByteRate() << std::endl;
    std::cout << "BlockAlign: " << srcWav->GetBlockAlign() << std::endl;
    std::cout << "BitsPerSample: " << srcWav->GetBitsPerSample() << std::endl;
    std::cout << "Subchunk2Id: " << srcWav->GetSubchunk2Id() << std::endl;
    std::cout << "Subchunk2Size: " << srcWav->GetSubchunk2Size() << std::endl;
    std::cout << "------------------------------------------" << std::endl;

    auto dstWav = std::unique_ptr<wf::WavFile>(new wf::WavFile());
    dstWav->save(srcWav->data, srcWav->GetSampleRate(), "../other/output.wav");

    auto dstGen = std::unique_ptr<wf::WavFile>(new wf::WavFile());
    auto dstGen2 = std::unique_ptr<wf::WavFile>(new wf::WavFile());
    uint32_t fs = 44100;
    double duration = 3.0;
    double amplitude = 1.0;
    std::vector<int16_t> sin_data;
    sin_data.resize(duration * fs, 0);
    for(uint32_t i=0; i<static_cast<uint32_t>(duration*fs); ++i) {
        double sampled = amplitude * std::sin((2 * M_PIl * i * 440.0) / fs);
        int16_t sample = static_cast<int16_t>(sampled * INT16_MAX);
        sin_data[i] = sample;
        //std::cout << "sample: " << sample << std::endl;
        //std::cout << std::fixed << std::setprecision(3) << "sampled: " << sampled << std::endl;
    }
    std::vector<std::vector<int16_t>> data2;
    data2.push_back(sin_data);

    dstGen->save(data2, fs, "../other/sin.wav");
    dstGen2->save(sin_data, fs, "../other/sin2.wav");
    */

    return EXIT_SUCCESS;
}
