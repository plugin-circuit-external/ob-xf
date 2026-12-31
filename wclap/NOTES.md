# OB-Xf

A WCLAP port of [OB-Xf](https://github.com/surge-synthesizer/OB-Xf) 1.1.1 by Vadim Filatov and the Surge Synth Team (GPL-3.0-or-later). It
is not an official build. Build: `scripts/build-port.sh ../ob-xf` in `circuit-forge`.

The filter that halves the sample rate after oversampling (`src/engine/HalfBandDecimator.h`) is written anew from a specification, as the
original's came from the internet without a licence.
