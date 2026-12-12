// Kelder - fabriekspresets. Elke preset start vanaf de standaardwaarden
// en overschrijft alleen wat hij nodig heeft. Je key (root, scale, key lock)
// blijft bij het wisselen van preset altijd staan.
#pragma once

#include "Engine.h"
#include <cstring>
#include <utility>

namespace kelder
{
struct Preset
{
    const char* category;
    const char* name;
    std::vector<std::pair<const char*, float>> values;
};

inline const std::vector<Preset>& presets()
{
    // waveA/waveB: 0 sine, 1 saw, 2 square, 3 triangle
    // chord: 0 uit, 1 drieklank, 2 septiem, 3 none | chordFollow: 0 diatonisch, 1 parallel
    static const std::vector<Preset> list = {

        // ------------------------------------------------------ JACKIN HOUSE
        { "Jackin House", "Bass - Jackin Organ",
          { { "level", 10.6f }, { "waveA", 0 }, { "fmAmt", 0.42f }, { "fmRatio", 2 }, { "fmEnv", 0.35f }, { "fmDecay", 0.25f },
            { "sub", 0.3f }, { "drive", 0.25f }, { "cutoff", 3200 }, { "aA", 0.002f }, { "aD", 0.35f },
            { "aS", 0.7f }, { "aR", 0.07f }, { "mono", 1 }, { "octave", -2 } } },
        { "Jackin House", "Bass - Chicago Rubber",
          { { "level", 7.5f }, { "waveA", 2 }, { "cutoff", 210 }, { "reso", 0.38f }, { "envAmt", 0.45f }, { "fD", 0.18f },
            { "slope24", 1 }, { "sub", 0.4f }, { "drive", 0.3f }, { "aD", 0.3f }, { "aS", 0.5f }, { "aR", 0.08f },
            { "mono", 1 }, { "glide", 0.04f }, { "octave", -2 } } },
        { "Jackin House", "Bass - Swing Pluck",
          { { "level", 9.6f }, { "waveA", 1 }, { "cutoff", 260 }, { "reso", 0.22f }, { "envAmt", 0.55f }, { "fD", 0.12f },
            { "slope24", 1 }, { "sub", 0.5f }, { "drive", 0.2f }, { "aD", 0.22f }, { "aS", 0 }, { "aR", 0.09f },
            { "mono", 1 }, { "octave", -2 } } },
        { "Jackin House", "Stab - Jackin Piano",
          { { "level", -2.9f }, { "waveA", 0 }, { "fmAmt", 0.5f }, { "fmRatio", 1 }, { "fmEnv", 0.9f }, { "fmDecay", 0.35f },
            { "waveB", 0 }, { "semiB", 12 }, { "mix", 0.22f }, { "aD", 0.65f }, { "aS", 0 }, { "aR", 0.25f },
            { "chord", 2 }, { "chorus", 0.25f }, { "reverbMix", 0.18f }, { "velSens", 0.7f } } },
        { "Jackin House", "Stab - Organ Jack",
          { { "level", 1.6f }, { "waveA", 0 }, { "fmAmt", 0.36f }, { "fmRatio", 2 }, { "fmEnv", 0 }, { "waveB", 0 }, { "semiB", 19 },
            { "mix", 0.3f }, { "drive", 0.2f }, { "aA", 0.003f }, { "aD", 0.26f }, { "aS", 0 }, { "aR", 0.1f },
            { "chord", 1 }, { "reverbMix", 0.15f } } },
        { "Jackin House", "Stab - Disco Saw",
          { { "level", -0.6f }, { "waveA", 1 }, { "waveB", 1 }, { "mix", 0.5f }, { "semiB", 12 }, { "unison", 5 }, { "detune", 0.25f },
            { "spread", 0.8f }, { "cutoff", 1500 }, { "reso", 0.15f }, { "envAmt", 0.35f }, { "fD", 0.2f },
            { "aD", 0.3f }, { "aS", 0 }, { "aR", 0.15f }, { "chord", 2 }, { "chorus", 0.3f },
            { "reverbMix", 0.2f }, { "delayMix", 0.12f } } },

        // ------------------------------------------------------ TECH HOUSE
        { "Tech House", "Bass - Tech Donk",
          { { "level", 13.1f }, { "waveA", 0 }, { "fmAmt", 0.68f }, { "fmRatio", 1 }, { "fmEnv", 1 }, { "fmDecay", 0.09f },
            { "pitchEnvAmt", 12 }, { "pitchEnvDecay", 0.02f }, { "sub", 0.2f }, { "drive", 0.35f },
            { "aD", 0.24f }, { "aS", 0 }, { "aR", 0.06f }, { "mono", 1 }, { "octave", -2 } } },
        { "Tech House", "Bass - Rolling Sub",
          { { "level", 11.4f }, { "waveA", 0 }, { "fmAmt", 0.25f }, { "fmRatio", 1 }, { "fmEnv", 0 }, { "cutoff", 420 }, { "slope24", 1 },
            { "drive", 0.45f }, { "aA", 0.004f }, { "aD", 0.4f }, { "aS", 0.85f }, { "aR", 0.07f },
            { "mono", 1 }, { "glide", 0.03f }, { "octave", -2 } } },
        { "Tech House", "Bass - Tech Pluck",
          { { "level", 9.1f }, { "waveA", 2 }, { "cutoff", 150 }, { "reso", 0.45f }, { "envAmt", 0.5f }, { "fD", 0.1f }, { "slope24", 1 },
            { "sub", 0.35f }, { "drive", 0.4f }, { "aD", 0.18f }, { "aS", 0 }, { "aR", 0.06f },
            { "mono", 1 }, { "octave", -2 } } },
        { "Tech House", "Bass - Tube",
          { { "level", 14.0f }, { "waveA", 3 }, { "fmAmt", 0.3f }, { "fmRatio", 0.5f }, { "fmEnv", 0.5f }, { "fmDecay", 0.3f },
            { "drive", 0.7f }, { "cutoff", 900 }, { "sub", 0.3f }, { "aS", 0.8f }, { "aR", 0.08f },
            { "mono", 1 }, { "glide", 0.05f }, { "octave", -2 } } },
        { "Tech House", "Stab - Minimal",
          { { "level", -3.1f }, { "waveA", 1 }, { "cutoff", 480 }, { "reso", 0.35f }, { "envAmt", 0.5f }, { "fD", 0.09f },
            { "aD", 0.14f }, { "aS", 0 }, { "aR", 0.08f }, { "chord", 1 }, { "chordFollow", 1 },
            { "delayMix", 0.22f }, { "reverbMix", 0.12f } } },
        { "Tech House", "Stab - Dub Chord",
          { { "level", -4.8f }, { "waveA", 1 }, { "waveB", 2 }, { "mix", 0.5f }, { "unison", 3 }, { "detune", 0.15f }, { "cutoff", 650 },
            { "reso", 0.3f }, { "envAmt", 0.3f }, { "fD", 0.3f }, { "aD", 0.4f }, { "aS", 0 }, { "aR", 0.3f },
            { "chord", 2 }, { "chordFollow", 1 }, { "delayMix", 0.35f }, { "delayFb", 0.5f },
            { "reverbMix", 0.3f }, { "chorus", 0.2f } } },

        // ------------------------------------------------------ UK HOUSE
        { "UK House", "Bass - UK Organ",
          { { "level", 12.4f }, { "waveA", 0 }, { "fmAmt", 0.48f }, { "fmRatio", 1 }, { "fmEnv", 0 }, { "waveB", 0 }, { "semiB", 12 },
            { "mix", 0.28f }, { "drive", 0.3f }, { "aA", 0.002f }, { "aS", 0.9f }, { "aR", 0.05f },
            { "mono", 1 }, { "octave", -1 } } },
        { "UK House", "Bass - Warp",
          { { "level", 7.6f }, { "waveA", 1 }, { "unison", 2 }, { "detune", 0.3f }, { "spread", 0.3f }, { "cutoff", 260 }, { "reso", 0.4f },
            { "lfoCut", 0.45f }, { "lfoRate", 4.17f }, { "slope24", 1 }, { "sub", 0.4f }, { "drive", 0.4f },
            { "aS", 1 }, { "aR", 0.08f }, { "mono", 1 }, { "glide", 0.06f }, { "octave", -2 } } },
        { "UK House", "Bass - Speed FM",
          { { "level", 12.2f }, { "waveA", 0 }, { "fmAmt", 0.72f }, { "fmRatio", 2 }, { "fmEnv", 0.8f }, { "fmDecay", 0.15f },
            { "sub", 0.3f }, { "drive", 0.3f }, { "aD", 0.3f }, { "aS", 0.4f }, { "aR", 0.07f },
            { "mono", 1 }, { "octave", -2 } } },
        { "UK House", "Stab - UK Chord",
          { { "level", -3.8f }, { "waveA", 2 }, { "waveB", 1 }, { "mix", 0.5f }, { "unison", 3 }, { "detune", 0.18f }, { "cutoff", 1000 },
            { "reso", 0.2f }, { "envAmt", 0.4f }, { "fD", 0.15f }, { "aD", 0.22f }, { "aS", 0 }, { "aR", 0.12f },
            { "chord", 2 }, { "chorus", 0.2f }, { "reverbMix", 0.2f } } },
        { "UK House", "Stab - Deep m9",
          { { "level", -5.5f }, { "waveA", 3 }, { "fmAmt", 0.35f }, { "fmRatio", 2 }, { "fmEnv", 1 }, { "fmDecay", 0.3f }, { "cutoff", 2500 },
            { "aA", 0.004f }, { "aD", 0.55f }, { "aS", 0 }, { "aR", 0.3f }, { "chord", 3 }, { "chorus", 0.35f },
            { "reverbMix", 0.3f }, { "delayMix", 0.15f } } },
        { "UK House", "Stab - Piano House",
          { { "level", -1.0f }, { "waveA", 0 }, { "fmAmt", 0.6f }, { "fmRatio", 1 }, { "fmEnv", 0.85f }, { "fmDecay", 0.45f },
            { "waveB", 1 }, { "mix", 0.12f }, { "cutoff", 3000 }, { "envAmt", 0.2f }, { "fD", 0.4f },
            { "aD", 0.8f }, { "aS", 0 }, { "aR", 0.3f }, { "chord", 1 }, { "reverbMix", 0.2f }, { "velSens", 0.7f } } },

        // ------------------------------------------------------ GARAGE
        { "Garage", "Bass - Garage Sub Pluck",
          { { "level", 11.8f }, { "waveA", 0 }, { "pitchEnvAmt", 7 }, { "pitchEnvDecay", 0.03f }, { "fmAmt", 0.4f }, { "fmEnv", 1 },
            { "fmDecay", 0.08f }, { "drive", 0.2f }, { "aD", 0.38f }, { "aS", 0 }, { "aR", 0.1f },
            { "mono", 1 }, { "octave", -2 } } },
        { "Garage", "Bass - 2-Step Organ",
          { { "level", 9.0f }, { "waveA", 0 }, { "fmAmt", 0.45f }, { "fmRatio", 2 }, { "fmEnv", 0 }, { "waveB", 2 }, { "mix", 0.15f },
            { "cutoff", 1200 }, { "aD", 0.2f }, { "aS", 0.6f }, { "aR", 0.06f }, { "drive", 0.15f },
            { "mono", 1 }, { "octave", -1 } } },
        { "Garage", "Bass - Garage Reese",
          { { "level", 8.2f }, { "waveA", 1 }, { "unison", 3 }, { "detune", 0.35f }, { "spread", 0.3f }, { "cutoff", 340 }, { "reso", 0.2f },
            { "slope24", 1 }, { "lfoCut", 0.15f }, { "lfoRate", 0.4f }, { "sub", 0.3f }, { "drive", 0.3f },
            { "aA", 0.01f }, { "aS", 1 }, { "aR", 0.15f }, { "mono", 1 }, { "glide", 0.08f }, { "octave", -2 } } },
        { "Garage", "Stab - Skippy",
          { { "level", -6.9f }, { "waveA", 2 }, { "cutoff", 850 }, { "reso", 0.3f }, { "envAmt", 0.45f }, { "fD", 0.08f },
            { "aD", 0.12f }, { "aS", 0 }, { "aR", 0.07f }, { "chord", 2 }, { "delayMix", 0.2f },
            { "reverbMix", 0.15f } } },
        { "Garage", "Stab - Bell",
          { { "level", -2.6f }, { "waveA", 0 }, { "fmAmt", 0.55f }, { "fmRatio", 3.5f }, { "fmEnv", 0.9f }, { "fmDecay", 0.4f },
            { "aD", 0.8f }, { "aS", 0 }, { "aR", 0.4f }, { "chord", 1 }, { "chorus", 0.2f }, { "reverbMix", 0.3f } } },
        { "Garage", "Stab - Garage Organ",
          { { "level", -3.3f }, { "waveA", 0 }, { "fmAmt", 0.4f }, { "fmRatio", 3 }, { "fmEnv", 0 }, { "waveB", 0 }, { "semiB", 12 },
            { "mix", 0.4f }, { "aA", 0.003f }, { "aD", 0.3f }, { "aS", 0.3f }, { "aR", 0.1f }, { "chord", 2 },
            { "chorus", 0.3f }, { "reverbMix", 0.18f } } },
    };
    return list;
}

// Past een preset toe op een Params-struct (gebruikt door de test).
inline void applyPreset (Params& p, const Preset& preset)
{
    for (const auto& d : paramDefs())
        if (! d.global) p.*(d.field) = d.def;
    for (const auto& v : preset.values)
        for (const auto& d : paramDefs())
            if (std::strcmp (d.id, v.first) == 0) p.*(d.field) = v.second;
}

} // namespace kelder
