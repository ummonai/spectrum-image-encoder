#include "../include/Encoder.h"

using namespace se;

Encoder::Encoder(std::string srcPath) {
    _srcPath = srcPath;
    _src = std::unique_ptr<cimg_library::CImg<u_char>>(new cimg_library::CImg<u_char>(_srcPath.c_str()));

    _spectralRes = 1024;
    _lowFreqLimit = 1.0;
    _highFreqLimit = 22050.0;
    _pixelPerSecond = 64;
    _fs = 44100;

    _freqStepHz = (_highFreqLimit-_lowFreqLimit)/static_cast<double>(_spectralRes);
    _timeStepSamples = _fs / _pixelPerSecond;
    _resizeRatio = _src->width()/static_cast<double>(_src->height());
}

uint32_t Encoder::getGsPixel(std::unique_ptr<cimg_library::CImg<u_char>> &src, uint32_t &x, uint32_t &y) {
    uint32_t grayscale = static_cast<uint32_t>(((*src)(x,y,0,0) * 0.299f) + ((*src)(x,y,0,1) * 0.587f) + ((*src)(x,y,0,2) * 0.114f));
    return grayscale;
}

void Encoder::debugInfo() {
    std::cout << std::fixed << std::setprecision(4) << "frequency step: " << _freqStepHz << std::endl;
    std::cout << "samples per step: " << _timeStepSamples << std::endl;
    std::cout << "resize ratio: " << std::fixed << std::setprecision(3) << _resizeRatio << std::endl;
    std::cout << "original: x: " << _src->width() << " y: " << _src->height() << std::endl;
    std::cout << "resized: x: " << _src->width() << " y: " << _src->height() << std::endl;
}

void Encoder::EnableDebugOutput(bool val) {
    _enableDebug = val;
}

seResult Encoder::process() {
    if(_enableDebug) debugInfo();

    _src->resize(_spectralRes * _resizeRatio, _spectralRes);
    _buffer.resize(_timeStepSamples*_src->width(), 0);

    uint32_t tailoffSamples = 20;
    double tailoffDecrement = 1.0 / tailoffSamples;

    uint32_t cnt = 0;
    for (uint32_t y=0; y<_src->height(); ++y) {
        for (uint32_t x=0; x<_src->width(); ++x) {
            double currFreq = (_spectralRes - y) * _freqStepHz;
            double amplitude = getGsPixel(_src,x,y) / static_cast<double>(_spectralRes) / 256.0;

            for(uint32_t it=0; it < _timeStepSamples; ++it) { // generate sine
                double sinVal = std::sin((2.0 * M_PIl * static_cast<double>(it) * currFreq) / static_cast<double>(_fs));
                double sampleD = amplitude * sinVal;

                if(it >= _timeStepSamples - tailoffSamples) { // tailoff
                    cnt++;
                    sampleD = sampleD * (1-(cnt*tailoffDecrement));
                }

                uint16_t sample = static_cast<int16_t>(sampleD * INT16_MAX);
                _buffer[(x*_timeStepSamples)+it] = _buffer[(x*_timeStepSamples)+it] + sample;
            }
            cnt = 0;
        }
    }
}

seResult Encoder::save(std::string dstPath) {
    _dstPath = dstPath;
    auto outputWav = std::unique_ptr<wf::WavFile>(new wf::WavFile());
    outputWav->save(_buffer, _fs, _dstPath.c_str());
}
