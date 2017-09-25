### spectrum-image-encoder

Generates a sound with frequency content based on provided image (encodes input image into sound spectrum). Adjustable resolution for both axes, limits for lowest and highest frequency present. Distortion avoidance measures (tail-off).

### Build and run (Ubuntu)

```
sudo apt-get install cimg-dev
mkdir build && cd build
cmake ..
make
./encode
```

### Example input and output

Meet Klarens, one of my cats:
![](https://raw.githubusercontent.com/klmti/spectrum-image-encoder/master/misc/klarens.jpg)
And his waveform and spectrum:
![](https://raw.githubusercontent.com/klmti/spectrum-image-encoder/master/misc/klarens-spectrum.jpg)

### TODO

  * Argument parser
  * Add a second method of generation using inverse FFT instead of generating sines
  * Make the sine generation asynchronous with many threads
  * Add a log scale generator
  * Accumulate the floats instead of ints
  * Generate a spectrum based on given FFT size to match the internal FFT frequencies to avoid spectral leakage
