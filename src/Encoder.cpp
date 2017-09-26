#include "../include/Encoder.h"

using namespace se;

Encoder::Encoder(std::string srcPath) : _enableDebug(false), _performTailoff(true), _progress(0U) {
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
    std::cout << "x:" << _src->width() << std::endl;
    std::cout << "y:" << _src->height() << std::endl;
    std::cout << "low limit: " << std::fixed << std::setprecision(4) << _lowFreqLimit << std::endl;
    std::cout << "high limit: " << std::fixed << std::setprecision(4) << _highFreqLimit << std::endl;
    std::cout << "frequency step: " << std::fixed << std::setprecision(4)  << _freqStepHz << std::endl;
    std::cout << "min frequency: " << std::fixed << std::setprecision(4) << _freqStepHz << std::endl;
    std::cout << "max frequency: " << std::fixed << std::setprecision(4) << _freqStepHz * (_src->height())  << std::endl;
}

void Encoder::EnableDebugOutput(bool val) {
    _enableDebug = val;
}

seResult Encoder::process() {
    _freqStepHz = (_highFreqLimit-_lowFreqLimit)/static_cast<double>(_spectralRes);
    _timeStepSamples = _fs/_pixelPerSecond;

    if(_src->height()>_spectralRes) {
        _resizeRatio = _src->width()/static_cast<double>(_src->height());
        _src->resize(_spectralRes * _resizeRatio, _spectralRes);
    }

    if(_enableDebug) debugInfo();

    _buffer.reserve(_timeStepSamples*_src->width());

    const uint32_t tailoffSamples = _timeStepSamples * _tailoffFactor;
    const double tailoffDecrement = 1.0 / tailoffSamples;
    const uint32_t tickPerProcess = 100;
    const uint32_t progressTick = (_src->height() * _src->width()) / tickPerProcess;
    uint32_t progressCnt = 0;

    for (uint32_t y=0; y<_src->height(); ++y) {
        for (uint32_t x=0; x<_src->width(); ++x) {
            const double currFreq = (_spectralRes - y) * _freqStepHz;
            const double amplitude = getGsPixel(_src,x,y) / static_cast<double>(_spectralRes) / 256.0;
            uint32_t tailoffCnt = 0;

            for(uint32_t it=0; it < _timeStepSamples; ++it) { // generate sine
                const double currSineValue = std::sin((2.0 * M_PIl * it * currFreq) / static_cast<double>(_fs));
                double sampleFloat = amplitude * currSineValue;

                if(_performTailoff) {
                    // perform tailoff to avoid distortion
                    if(it >= _timeStepSamples - tailoffSamples) {
                        tailoffCnt++;
                        sampleFloat = sampleFloat * (1-(tailoffCnt*tailoffDecrement));
                    }
                }

                const uint16_t sampleInt = static_cast<int16_t>(sampleInt * INT16_MAX);
                _buffer[(x*_timeStepSamples)+it] = _buffer[(x*_timeStepSamples)+it] + sampleInt;
            }

            ++progressCnt;
            if(progressCnt >= progressTick) {
                ++_progress;
                progressCnt = 0;
            }
        }
    }
}

uint32_t Encoder::GetProgress() {
    return _progress;
}

seResult Encoder::save(std::string dstPath) {
    _dstPath = dstPath;
    auto outputWav = std::unique_ptr<wf::WavFile>(new wf::WavFile());
    outputWav->save(_buffer, _fs, _dstPath.c_str());
}
