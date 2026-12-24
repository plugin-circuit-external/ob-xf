/*
 * OB-Xd was originally written by Vadim Filatov, and then a version
 * was released under the GPL3 at https://github.com/reales/OB-Xd.
 * Subsequently, the product was continued by DiscoDSP and the copyright
 * holders as an excellent closed source product.
 *
 * This repository is a successor to OB-Xd version 2.11.
 * Copyright 2013-2025 by the authors as indicated in the original release,
 * and subsequent authors as per GitHub transaction log.
 *
 * OB-Xf is released under the GNU General Public Licence v3 or later
 * (GPL-3.0-or-later). The license is found in the file "LICENSE"
 * in the root of this repository or at:
 * https://www.gnu.org/licenses/gpl-3.0.en.html
 *
 * Source code is available at https://github.com/surge-synthesizer/OB-Xf
 */

#ifndef OBXF_SRC_PARAMETER_SYNTHPARAM_H
#define OBXF_SRC_PARAMETER_SYNTHPARAM_H

#include <Constants.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <sst/basic-blocks/params/ParamMetadata.h>

namespace SynthParam
{
// WARNING! These are streaming names for parameters! Don't change them!
namespace ID
{
// MASTER
inline const std::string Volume{"Volume"};
inline const std::string Transpose{"Transpose"};
inline const std::string Tune{"Tune"};

// GLOBAL
inline const std::string Polyphony{"Polyphony"};
inline const std::string HQMode{"HQMode"};
inline const std::string UnisonVoices{"UnisonVoices"};

inline const std::string Portamento{"Portamento"};
inline const std::string Unison{"Unison"};
inline const std::string UnisonDetune{"UnisonDetune"};

inline const std::string EnvLegatoMode{"EnvLegatoMode"};
inline const std::string NotePriority{"NotePriority"};
inline const std::string VoiceReassign{"VoiceReassign"};

// OSCILLATORS
// matrix routing: both Osc1+Osc2 pitch (no JUCE parameter)
inline const std::string OscPitch{"OscPitch"};

inline const std::string Osc1Pitch{"Osc1Pitch"};
inline const std::string Osc2Detune{"Osc2Detune"};
inline const std::string Osc2Pitch{"Osc2Pitch"};
inline const std::string Osc2Keytrack{"Osc2Keytrack"};

inline const std::string Osc1SawWave{"Osc1SawWave"};
inline const std::string Osc2SawWave{"Osc2SawWave"};

inline const std::string Osc1PulseWave{"Osc1PulseWave"};
inline const std::string Osc2PulseWave{"Osc2PulseWave"};

inline const std::string OscPW{"OscPW"};
inline const std::string Osc2PWOffset{"Osc2PWOffset"};

inline const std::string EnvToPitchAmount{"EnvToPitchAmount"};
inline const std::string EnvToPitchBothOscs{"EnvToPitchBothOscs"};
inline const std::string EnvToPitchInvert{"EnvToPitchInvert"};

inline const std::string EnvToPWAmount{"EnvToPWAmount"};
inline const std::string EnvToPWBothOscs{"EnvToPWBothOscs"};
inline const std::string EnvToPWInvert{"EnvToPWInvert"};

inline const std::string OscCrossmod{"OscCrossmod"};
inline const std::string OscSync{"OscSync"};
inline const std::string OscBrightness{"OscBrightness"};

// MIXER
inline const std::string Osc1Vol{"Osc1Mix"};
inline const std::string Osc2Vol{"Osc2Mix"};
inline const std::string RingModVol{"RingModMix"};
inline const std::string NoiseVol{"NoiseMix"};
inline const std::string NoiseColor{"NoiseColor"};

// CONTROL
inline const std::string BendUpRange{"PitchBendUp"};
inline const std::string BendDownRange{"PitchBendDown"};
inline const std::string BendOsc2Only{"BendOsc2Only"};

inline const std::string VibratoWave{"VibratoWave"};
inline const std::string VibratoRate{"VibratoRate"};

// FILTER
inline const std::string Filter4PoleMode{"Filter4PoleMode"};

inline const std::string FilterCutoff{"FilterCutoff"};
inline const std::string FilterResonance{"FilterResonance"};
inline const std::string FilterEnvAmount{"FilterEnvAmount"};

inline const std::string FilterKeyTrack{"FilterKeyFollow"};
inline const std::string FilterMode{"FilterMode"};

inline const std::string Filter2PoleBPBlend{"Filter2PoleBPBlend"};
inline const std::string Filter2PolePush{"Filter2PolePush"};

inline const std::string Filter4PoleXpander{"Filter4PoleXpander"};
inline const std::string FilterXpanderMode{"FilterXpanderMode"};

// LFO 1
inline const std::string LFO1TempoSync{"LFO1TempoSync"};

inline const std::string LFO1Rate{"LFO1Rate"};
inline const std::string LFO1ModAmount1{"LFO1ModAmount1"};
inline const std::string LFO1ModAmount2{"LFO1ModAmount2"};

inline const std::string LFO1Wave1{"LFO1Wave1"};
inline const std::string LFO1Wave2{"LFO1Wave2"};
inline const std::string LFO1Wave3{"LFO1Wave3"};

inline const std::string LFO1PW{"LFO1PW"};

inline const std::string LFO1ToOsc1Pitch{"LFO1ToOsc1Pitch"};
inline const std::string LFO1ToOsc2Pitch{"LFO1ToOsc2Pitch"};
inline const std::string LFO1ToFilterCutoff{"LFO1ToFilterCutoff"};

inline const std::string LFO1ToOsc1PW{"LFO1ToOsc1PW"};
inline const std::string LFO1ToOsc2PW{"LFO1ToOsc2PW"};
inline const std::string LFO1ToVolume{"LFO1ToVolume"};

// LFO 2
inline const std::string LFO2TempoSync{"LFO2TempoSync"};

inline const std::string LFO2Wave1{"LFO2Wave1"};
inline const std::string LFO2Wave2{"LFO2Wave2"};
inline const std::string LFO2Wave3{"LFO2Wave3"};

inline const std::string LFO2PW{"LFO2PW"};

inline const std::string LFO2Rate{"LFO2Rate"};
inline const std::string LFO2ModAmount1{"LFO2ModAmount1"};
inline const std::string LFO2ModAmount2{"LFO2ModAmount2"};

inline const std::string LFO2ToOsc1Pitch{"LFO2ToOsc1Pitch"};
inline const std::string LFO2ToOsc2Pitch{"LFO2ToOsc2Pitch"};
inline const std::string LFO2ToFilterCutoff{"LFO2ToFilterCutoff"};

inline const std::string LFO2ToOsc1PW{"LFO2ToOsc1PW"};
inline const std::string LFO2ToOsc2PW{"LFO2ToOsc2PW"};
inline const std::string LFO2ToVolume{"LFO2ToVolume"};

// FILTER ENVELOPE
inline const std::string FilterEnvInvert{"FilterEnvInvert"};

inline const std::string FilterEnvAttack{"FilterEnvAttack"};
inline const std::string FilterEnvDecay{"FilterEnvDecay"};
inline const std::string FilterEnvSustain{"FilterEnvSustain"};
inline const std::string FilterEnvRelease{"FilterEnvRelease"};

inline const std::string FilterEnvAttackCurve{"FilterEnvAttackCurve"};
inline const std::string VelToFilterEnv{"VelToFilterEnv"};

// AMPLIFIER ENVELOPE
inline const std::string AmpEnvAttack{"AmpEnvAttack"};
inline const std::string AmpEnvDecay{"AmpEnvDecay"};
inline const std::string AmpEnvSustain{"AmpEnvSustain"};
inline const std::string AmpEnvRelease{"AmpEnvRelease"};

inline const std::string AmpEnvAttackCurve{"AmpEnvAttackCurve"};
inline const std::string VelToAmpEnv{"VelToAmpEnv"};

// VOICE VARIATION
inline const std::string PortamentoSlop{"PortamentoSlop"};
inline const std::string FilterSlop{"FilterSlop"};
inline const std::string EnvelopeSlop{"EnvelopeSlop"};
inline const std::string LevelSlop{"LevelSlop"};

inline const std::string PanVoice1{"PanVoice1"};
inline const std::string PanVoice2{"PanVoice2"};
inline const std::string PanVoice3{"PanVoice3"};
inline const std::string PanVoice4{"PanVoice4"};

inline const std::string PanVoice5{"PanVoice5"};
inline const std::string PanVoice6{"PanVoice6"};
inline const std::string PanVoice7{"PanVoice7"};
inline const std::string PanVoice8{"PanVoice8"};
} // namespace ID

// These are display names for parameters. They can be changed as seen fit.
namespace Name
{
// MASTER
inline const std::string Volume{"Volume"};
inline const std::string Transpose{"Transpose"};
inline const std::string Tune{"Tune"};

// MTS-ESP
inline const std::string MTSESPSettings{"MTS-ESP Settings"};
inline const std::string MTSESPDynamic{"Dynamic MTS-ESP"};

// GLOBAL
inline const std::string Polyphony{"Polyphony"};
inline const std::string HQMode{"High Quality Mode"};
inline const std::string UnisonVoices{"Unison Voices"};

inline const std::string Portamento{"Glide"};
inline const std::string Unison{"Unison"};
inline const std::string UnisonDetune{"Unison Detune"};

inline const std::string EnvLegatoMode{"Envelope Legato Mode"};
inline const std::string NotePriority{"Note Priority"};
inline const std::string VoiceReassign{"Voice Reassign"};

inline const std::string MidiLearn{"MIDI Learn"};

inline const std::string MPEMode{"MPE Mode"};
inline const std::string MPESettings{"MPE Settings"};

inline const std::string LockHQ{"Lock High Quality Mode"};

// MPE
inline const std::string MPEStrikeSelect{"Show MPE Strike Modulations"};
inline const std::string MPELiftSelect{"Show MPE Lift Modulations"};
inline const std::string MPEPressSelect{"Show MPE Press Modulations"};
inline const std::string MPESlideSelect{"Show MPE Slide Modulations"};
inline const std::string MPEGlideRange{"MPE Glide Range"};

// OSCILLATORS
inline const std::string OscPitch{"Osc Pitch"};

inline const std::string Osc1Pitch{"Osc 1 Pitch"};
inline const std::string Osc2Detune{"Osc 2 Detune"};
inline const std::string Osc2Pitch{"Osc 2 Pitch"};
inline const std::string Osc2Keytrack{"Osc 2 Keytrack"};

inline const std::string Osc1SawWave{"Osc 1 Saw Wave"};
inline const std::string Osc1PulseWave{"Osc 1 Pulse Wave"};

inline const std::string Osc2SawWave{"Osc 2 Saw Wave"};
inline const std::string Osc2PulseWave{"Osc 2 Pulse Wave"};

inline const std::string OscPW{"Osc Pulsewidth"};
inline const std::string Osc2PWOffset{"Osc 2 Pulsewidth Offset"};

inline const std::string EnvToPitchAmount{"Filter Env to Pitch"};
inline const std::string EnvToPitchBothOscs{"Filter Env to Both Osc Pitch"};
inline const std::string EnvToPitchInvert{"Invert Filter Env to Pitch"};

inline const std::string EnvToPWAmount{"Filter Env to Pulsewidth"};
inline const std::string EnvToPWBothOscs{"Filter Env to Both Osc Pulsewidth"};
inline const std::string EnvToPWInvert{"Invert Filter Env to Pulsewidth"};

inline const std::string OscCrossmod{"Cross Modulation"};
inline const std::string OscSync{"Osc Sync"};
inline const std::string OscBrightness{"Osc Brightness"};

// MIXER
inline const std::string Osc1Vol{"Osc 1 Volume"};
inline const std::string Osc2Vol{"Osc 2 Volume"};
inline const std::string RingModVol{"Ring Mod Volume"};
inline const std::string NoiseVol{"Noise Volume"};
inline const std::string NoiseColor{"Noise Color"};

// CONTROL
inline const std::string LockPitchBend{"Lock Pitch Bend Range"};

inline const std::string BendUpRange{"Pitch Bend Up"};
inline const std::string BendDownRange{"Pitch Bend Down"};

inline const std::string BendOsc2Only{"Pitch Bend Osc 2 Only"};

inline const std::string VibratoWave{"Vibrato Wave"};
inline const std::string VibratoRate{"Vibrato Rate"};

// FILTER
inline const std::string Filter4PoleMode{"Filter 4-Pole Mode"};

inline const std::string FilterCutoff{"Filter Cutoff"};
inline const std::string FilterResonance{"Filter Resonance"};
inline const std::string FilterEnvAmount{"Filter Env Amount"};

inline const std::string FilterKeyTrack{"Filter Keytrack"};
inline const std::string FilterMode{"Filter Mode"};

inline const std::string Filter2PoleBPBlend{"Filter 2-Pole BP Blend"};
inline const std::string Filter2PolePush{"Filter 2-Pole Push"};

inline const std::string Filter4PoleXpander{"Filter 4-Pole Xpander"};
inline const std::string FilterXpanderMode{"Filter Xpander Mode"};

// LFO 1
inline const std::string LFO1TempoSync{"LFO 1 Tempo Sync"};

inline const std::string LFO1Rate{"LFO 1 Rate"};
inline const std::string LFO1ModAmount1{"LFO 1 Mod 1 Amount"};
inline const std::string LFO1ModAmount2{"LFO 1 Mod 2 Amount"};

inline const std::string LFO1Wave1{"LFO 1 Wave 1"};
inline const std::string LFO1Wave2{"LFO 1 Wave 2"};
inline const std::string LFO1Wave3{"LFO 1 Wave 3"};

inline const std::string LFO1PW{"LFO 1 Pulsewidth"};

inline const std::string LFO1ToOsc1Pitch{"LFO 1 to Osc 1 Pitch"};
inline const std::string LFO1ToOsc2Pitch{"LFO 1 to Osc 2 Pitch"};
inline const std::string LFO1ToFilterCutoff{"LFO 1 to Filter Cutoff"};

inline const std::string LFO1ToOsc1PW{"LFO 1 to Osc 1 PW"};
inline const std::string LFO1ToOsc2PW{"LFO 1 to Osc 2 PW"};
inline const std::string LFO1ToVolume{"LFO 1 to Volume"};

// LFO 2
inline const std::string LFO2TempoSync{"LFO 2 Tempo Sync"};

inline const std::string LFO2Rate{"LFO 2 Rate"};
inline const std::string LFO2ModAmount1{"LFO 2 Mod 1 Amount"};
inline const std::string LFO2ModAmount2{"LFO 2 Mod 2 Amount"};

inline const std::string LFO2Wave1{"LFO 2 Wave 1"};
inline const std::string LFO2Wave2{"LFO 2 Wave 2"};
inline const std::string LFO2Wave3{"LFO 2 Wave 3"};

inline const std::string LFO2PW{"LFO 2 Pulsewidth"};

inline const std::string LFO2ToOsc1Pitch{"LFO 2 to Osc 1 Pitch"};
inline const std::string LFO2ToOsc2Pitch{"LFO 2 to Osc 2 Pitch"};
inline const std::string LFO2ToFilterCutoff{"LFO 2 to Filter Cutoff"};

inline const std::string LFO2ToOsc1PW{"LFO 2 to Osc 1 PW"};
inline const std::string LFO2ToOsc2PW{"LFO 2 to Osc 2 PW"};
inline const std::string LFO2ToVolume{"LFO 2 to Volume"};

// VOICE VARIATION
inline const std::string PortamentoSlop{"Glide Slop"};
inline const std::string FilterSlop{"Filter Slop"};
inline const std::string EnvelopeSlop{"Envelope Slop"};
inline const std::string LevelSlop{"Level Slop"};

inline const std::string PanVoice1{"Pan Voice 1"};
inline const std::string PanVoice2{"Pan Voice 2"};
inline const std::string PanVoice3{"Pan Voice 3"};
inline const std::string PanVoice4{"Pan Voice 4"};

inline const std::string PanVoice5{"Pan Voice 5"};
inline const std::string PanVoice6{"Pan Voice 6"};
inline const std::string PanVoice7{"Pan Voice 7"};
inline const std::string PanVoice8{"Pan Voice 8"};

// FILTER ENVELOPE
inline const std::string FilterEnvInvert{"Filter Env Invert"};

inline const std::string FilterEnvAttack{"Filter Env Attack"};
inline const std::string FilterEnvDecay{"Filter Env Decay"};
inline const std::string FilterEnvSustain{"Filter Env Sustain"};
inline const std::string FilterEnvRelease{"Filter Env Release"};

inline const std::string FilterEnvAttackCurve{"Filter Env Attack Curve"};
inline const std::string VelToFilterEnv{"Velocity to Filter Env"};

// AMPLIFIER ENVELOPE
inline const std::string AmpEnvAttack{"Amp Env Attack"};
inline const std::string AmpEnvDecay{"Amp Env Decay"};
inline const std::string AmpEnvSustain{"Amp Env Sustain"};
inline const std::string AmpEnvRelease{"Amp Env Release"};

inline const std::string AmpEnvAttackCurve{"Amp Env Attack Curve"};
inline const std::string VelToAmpEnv{"Velocity to Amp Env"};

// PROGRAMMER
inline const std::string PatchBrowser{"Patch Browser"};

inline const std::string PrevPatch{"Previous Patch"};
inline const std::string NextPatch{"Next Patch"};

inline const std::string SavePatch{"Save Patch"};
inline const std::string Undo{"Undo"};

inline const std::string InitializePatch{"Initialize Patch"};
inline const std::string RandomizePatch{"Randomize Patch"};

inline const std::string PatchGroupSelect{"Select Patch or Group"};
} // namespace Name
} // namespace SynthParam

struct ObxfParameterFloat : juce::AudioParameterFloat
{
    ObxfParameterFloat(const juce::ParameterID &parameterID,
                       juce::NormalisableRange<float> normalisableRange, size_t paramIndexIn,
                       const sst::basic_blocks::params::ParamMetaData &md)
        : juce::AudioParameterFloat(
              parameterID, md.name, normalisableRange, md.defaultVal,
              juce::AudioParameterFloatAttributes()
                  .withLabel(md.unit)
                  .withCategory(juce::AudioProcessorParameter::genericParameter)
                  .withStringFromValueFunction(
                      [this](auto v, auto s) { return this->stringFromValue(v, s); })
                  .withValueFromStringFunction(
                      [this](auto v) { return this->valueFromString(v.toStdString()); })),
          meta(md), paramIndex(paramIndexIn)
    {
        if (!meta.supportsStringConversion)
        {
            DBG("Param Setup Error: " << md.name << " does not support string conversion");
        }
    }
    sst::basic_blocks::params::ParamMetaData meta;
    size_t paramIndex{0};
    juce::RangedAudioParameter *tempoSyncToggle{nullptr};

    void setTempoSyncToggleParam(juce::RangedAudioParameter *param) { tempoSyncToggle = param; }

    float denormalizedValue(float value) const
    {
        float dv = juce::jmap(value, 0.0f, 1.0f, meta.minVal, meta.maxVal);
        return dv;
    }

    std::string stringFromValue(float value, int)
    {
        auto res = meta.valueToString(value);

        if (res.has_value())
        {
            if (meta.canTemposync && tempoSyncToggle && tempoSyncToggle->getValue() > 0.5f)
            {
                const int parval = (int)(juce::jlimit(0.f, 1.f, value) * (syncedRates.size() - 1));

                res = syncedRateNames[parval];
            }

            return *res;
        }
        else
        {
            return "-error--";
        }
    }

    float valueFromString(const std::string &s)
    {
        std::string em;
        auto res = meta.valueFromString(s, em);

        if (res.has_value())
            return *res;
        else
            return 0.f;
    }
};

#endif // OBXF_SRC_PARAMETER_SYNTHPARAM_H
