#include "../include/Encoder.h"

using namespace se;

Encoder::Encoder(std::string srcPath) : _performResize(false), _enableDebug(false), _performTailoff(true) {
    _srcPath = srcPath;
    _src = std::unique_ptr<cimg_library::CImg<u_char>>(new cimg_library::CImg<u_char>(_srcPath.c_str()));

    _spectralRes = 512;
    _lowFreqLimit = 1.0;
    _highFreqLimit = 22050.0;
    _pixelPerSecond = 64;
    _fs = 44100;
    _tailoffFactor = 0.1;
}

uint32_t Encoder::getGsPixel(std::unique_ptr<cimg_library::CImg<u_char>> &src, uint32_t &x, uint32_t &y) {
    uint32_t grayscale = static_cast<uint32_t>(((*src)(x,y,0,0) * 0.299f) + ((*src)(x,y,0,1) * 0.587f) + ((*src)(x,y,0,2) * 0.114f));
    return grayscale;
}

void Encoder::debugInfo() {
    std::cout << std::fixed << std::setprecision(4) << "frequency step: " << _freqStepHz << std::endl;
    std::cout << "samples per step: " << _timeStepSamples << std::endl;
    //std::cout << "original: x=" << _src->width() << " y=" << _src->height() << std::endl;
    if(_performResize) {
        std::cout << "resize ratio: " << std::fixed << std::setprecision(3) << _resizeRatio << std::endl;
        std::cout << "resized: x=" << _src->width() << "y=" << _src->height() << std::endl;
    }
}

void Encoder::EnableDebugOutput(bool val) {
    _enableDebug = val;
}

seResult Encoder::process() {
    _freqStepHz = (_highFreqLimit-_lowFreqLimit)/static_cast<double>(_spectralRes);
    _timeStepSamples = _fs/_pixelPerSecond;

    if(_src->height()>_spectralRes) {
        _performResize = true;
        _resizeRatio = _src->width()/static_cast<double>(_src->height());
        _src->resize(_spectralRes * _resizeRatio, _spectralRes);
    }

    if(_enableDebug) debugInfo();

    _buffer.resize(_timeStepSamples*_src->width(), 0);

    uint32_t tailoffSamples = _timeStepSamples * _tailoffFactor;
    double tailoffDecrement = 1.0 / tailoffSamples;

    uint32_t tickPerProcess = 10;
    uint32_t progressTick = (_src->height() * _src->width()) / tickPerProcess;
    std::cout << "progressTick: " << progressTick << std::endl;
    uint32_t progressCnt = 0;
    uint tickCnt = 0;

    std::cout << "Processing..." << std::endl;

    for (uint32_t y=0; y<_src->height(); ++y) {
        for (uint32_t x=0; x<_src->width(); ++x) {
            double currFreq = (_spectralRes - y) * _freqStepHz;
            double amplitude = getGsPixel(_src,x,y) / static_cast<double>(_spectralRes) / 256.0;
            uint32_t tailoffCnt = 0;

            for(uint32_t it=0; it < _timeStepSamples; ++it) { // generate sine
                double sinVal = std::sin((2.0 * M_PIl * static_cast<double>(it) * currFreq) / static_cast<double>(_fs));
                double sampleD = amplitude * sinVal;

                if(_performTailoff) {
                    if(it >= _timeStepSamples - tailoffSamples) { // tailoff
                        tailoffCnt++;
                        sampleD = sampleD * (1-(tailoffCnt*tailoffDecrement));
                    }
                }

                uint16_t sample = static_cast<int16_t>(sampleD * INT16_MAX);
                _buffer[(x*_timeStepSamples)+it] = _buffer[(x*_timeStepSamples)+it] + sample;
            }
            ++progressCnt;
            if(progressCnt >= progressTick) {
                progressCnt = 0;
                ++tickCnt;
                std::cout << tickCnt*10 << "% done..." << std::endl;
                //TODO: progress callback
            }
        }
    }
}

seResult Encoder::save(std::string dstPath) {
    _dstPath = dstPath;
    auto outputWav = std::unique_ptr<wf::WavFile>(new wf::WavFile());
    outputWav->save(_buffer, _fs, _dstPath.c_str());
}
