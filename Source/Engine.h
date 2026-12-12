// Kelder - house bass & stab synth
// DSP engine. Bevat geen JUCE-code, zodat hij los te testen is.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace kelder
{
constexpr float kPi = 3.14159265358979f;
constexpr float kTwoPi = 6.28318530717959f;
constexpr int kMaxUnison = 7;
constexpr int kMaxVoices = 24;
constexpr int kCtrl = 16; // control-rate blokgrootte in samples

enum Wave { WSine, WSaw, WSquare, WTriangle };
enum KeyMode { KeyOff, KeySnap, KeyWhite };
enum ChordType { ChordOff, ChordTriad, Chord7, Chord9 };
enum ChordFollow { FollowDiatonic, FollowParallel };

// Alle parameters als float; keuzes en schakelaars worden afgerond.
struct Params
{
    float waveA = WSaw, waveB = WSaw, mix = 0, semiB = 0, fineB = 0;
    float unison = 1, detune = 0.2f, spread = 0.5f, sub = 0, noise = 0;
    float fmAmt = 0, fmRatio = 1, fmDecay = 0.2f, fmEnv = 1;
    float pitchEnvAmt = 0, pitchEnvDecay = 0.03f, glide = 0, octave = 0, mono = 0;
    float cutoff = 20000, reso = 0.1f, envAmt = 0, keytrack = 0, drive = 0, slope24 = 0;
    float fA = 0.001f, fD = 0.25f, fS = 0, fR = 0.15f;
    float aA = 0.002f, aD = 0.3f, aS = 0.8f, aR = 0.15f, velSens = 0.5f;
    float lfoRate = 4, lfoCut = 0, lfoPitch = 0;
    float chorus = 0, delayMix = 0, delayTime = 2, delayFb = 0.35f;
    float reverbMix = 0, reverbSize = 0.5f, level = 0, master = 0;
    float root = 9, scale = 0, keyMode = KeySnap, chord = ChordOff, chordFollow = FollowDiatonic;
    float bpm = 125; // komt van de host, geen plugin-parameter
};

enum ParamKind { PFloat, PInt, PChoice, PBool };

struct ParamDef
{
    const char* id;
    const char* name;
    ParamKind kind;
    float min, max, def;
    float mid;           // > 0: knop-midden voor een logaritmisch gevoel
    const char* choices; // gescheiden door |
    float Params::* field;
    bool global;         // true: wordt niet door presets overschreven (jouw key)
};

inline const std::vector<ParamDef>& paramDefs()
{
    static const char* waves = "Sine|Saw|Square|Triangle";
    static const std::vector<ParamDef> defs = {
        { "waveA", "Wave A", PChoice, 0, 3, 1, 0, waves, &Params::waveA, false },
        { "waveB", "Wave B", PChoice, 0, 3, 1, 0, waves, &Params::waveB, false },
        { "mix", "A/B Mix", PFloat, 0, 1, 0, 0, nullptr, &Params::mix, false },
        { "semiB", "B Semi", PInt, -24, 24, 0, 0, nullptr, &Params::semiB, false },
        { "fineB", "B Fine", PFloat, -50, 50, 0, 0, nullptr, &Params::fineB, false },
        { "unison", "Unison", PInt, 1, 7, 1, 0, nullptr, &Params::unison, false },
        { "detune", "Detune", PFloat, 0, 1, 0.2f, 0, nullptr, &Params::detune, false },
        { "spread", "Width", PFloat, 0, 1, 0.5f, 0, nullptr, &Params::spread, false },
        { "sub", "Sub", PFloat, 0, 1, 0, 0, nullptr, &Params::sub, false },
        { "noise", "Noise", PFloat, 0, 1, 0, 0, nullptr, &Params::noise, false },

        { "fmAmt", "FM", PFloat, 0, 1, 0, 0, nullptr, &Params::fmAmt, false },
        { "fmRatio", "FM Ratio", PFloat, 0.5f, 8, 1, 0, nullptr, &Params::fmRatio, false },
        { "fmDecay", "FM Decay", PFloat, 0.01f, 2, 0.2f, 0.2f, nullptr, &Params::fmDecay, false },
        { "fmEnv", "FM Env", PFloat, 0, 1, 1, 0, nullptr, &Params::fmEnv, false },
        { "pitchEnvAmt", "Punch", PFloat, 0, 48, 0, 12, nullptr, &Params::pitchEnvAmt, false },
        { "pitchEnvDecay", "Punch Dec", PFloat, 0.005f, 0.5f, 0.03f, 0.05f, nullptr, &Params::pitchEnvDecay, false },
        { "glide", "Glide", PFloat, 0, 0.5f, 0, 0.08f, nullptr, &Params::glide, false },
        { "octave", "Octave", PInt, -3, 3, 0, 0, nullptr, &Params::octave, false },
        { "mono", "Mono", PBool, 0, 1, 0, 0, nullptr, &Params::mono, false },

        { "cutoff", "Cutoff", PFloat, 20, 20000, 20000, 1000, nullptr, &Params::cutoff, false },
        { "reso", "Reso", PFloat, 0, 1, 0.1f, 0, nullptr, &Params::reso, false },
        { "envAmt", "Env Amt", PFloat, -1, 1, 0, 0, nullptr, &Params::envAmt, false },
        { "keytrack", "Key Trk", PFloat, 0, 1, 0, 0, nullptr, &Params::keytrack, false },
        { "drive", "Drive", PFloat, 0, 1, 0, 0, nullptr, &Params::drive, false },
        { "slope24", "24 dB", PBool, 0, 1, 0, 0, nullptr, &Params::slope24, false },
        { "fA", "F Attack", PFloat, 0.001f, 2, 0.001f, 0.1f, nullptr, &Params::fA, false },
        { "fD", "F Decay", PFloat, 0.005f, 3, 0.25f, 0.3f, nullptr, &Params::fD, false },
        { "fS", "F Sustain", PFloat, 0, 1, 0, 0, nullptr, &Params::fS, false },
        { "fR", "F Release", PFloat, 0.005f, 3, 0.15f, 0.3f, nullptr, &Params::fR, false },

        { "aA", "Attack", PFloat, 0.001f, 2, 0.002f, 0.1f, nullptr, &Params::aA, false },
        { "aD", "Decay", PFloat, 0.005f, 3, 0.3f, 0.3f, nullptr, &Params::aD, false },
        { "aS", "Sustain", PFloat, 0, 1, 0.8f, 0, nullptr, &Params::aS, false },
        { "aR", "Release", PFloat, 0.005f, 3, 0.15f, 0.3f, nullptr, &Params::aR, false },
        { "velSens", "Velocity", PFloat, 0, 1, 0.5f, 0, nullptr, &Params::velSens, false },

        { "lfoRate", "LFO Rate", PFloat, 0.05f, 20, 4, 3, nullptr, &Params::lfoRate, false },
        { "lfoCut", "LFO>Cut", PFloat, 0, 1, 0, 0, nullptr, &Params::lfoCut, false },
        { "lfoPitch", "LFO>Pitch", PFloat, 0, 1, 0, 0, nullptr, &Params::lfoPitch, false },

        { "chorus", "Chorus", PFloat, 0, 1, 0, 0, nullptr, &Params::chorus, false },
        { "delayMix", "Delay", PFloat, 0, 1, 0, 0, nullptr, &Params::delayMix, false },
        { "delayTime", "Dly Time", PChoice, 0, 3, 2, 0, "1/16|1/8|1/8d|1/4", &Params::delayTime, false },
        { "delayFb", "Dly Fbk", PFloat, 0, 0.9f, 0.35f, 0, nullptr, &Params::delayFb, false },
        { "reverbMix", "Reverb", PFloat, 0, 1, 0, 0, nullptr, &Params::reverbMix, false },
        { "reverbSize", "Rev Size", PFloat, 0, 1, 0.5f, 0, nullptr, &Params::reverbSize, false },
        { "level", "Level", PFloat, -24, 24, 0, 0, nullptr, &Params::level, false },
        { "master", "Volume", PFloat, -24, 12, 0, 0, nullptr, &Params::master, true },

        { "root", "Key", PChoice, 0, 11, 9, 0, "C|C#|D|D#|E|F|F#|G|G#|A|A#|B", &Params::root, true },
        { "scale", "Scale", PChoice, 0, 7, 0, 0,
          "Minor|Major|Dorian|Phrygian|Lydian|Mixolydian|Harmonic Minor|Melodic Minor", &Params::scale, true },
        { "keyMode", "Key Lock", PChoice, 0, 2, 1, 0, "Off|Snap to key|White keys", &Params::keyMode, true },
        { "chord", "Chord", PChoice, 0, 3, 0, 0, "Off|Triad|7th|9th", &Params::chord, false },
        { "chordFollow", "Chord Type", PChoice, 0, 1, 0, 0, "Diatonic|Parallel", &Params::chordFollow, false },
    };
    return defs;
}

// ---------------------------------------------------------------- key-systeem

inline const int* scaleIntervals (int scale)
{
    static const int scales[8][7] = {
        { 0, 2, 3, 5, 7, 8, 10 },  // Minor
        { 0, 2, 4, 5, 7, 9, 11 },  // Major
        { 0, 2, 3, 5, 7, 9, 10 },  // Dorian
        { 0, 1, 3, 5, 7, 8, 10 },  // Phrygian
        { 0, 2, 4, 6, 7, 9, 11 },  // Lydian
        { 0, 2, 4, 5, 7, 9, 10 },  // Mixolydian
        { 0, 2, 3, 5, 7, 8, 11 },  // Harmonic Minor
        { 0, 2, 3, 5, 7, 9, 11 },  // Melodic Minor
    };
    return scales[std::clamp (scale, 0, 7)];
}

inline int floorDiv (int a, int b) { return (a >= 0) ? a / b : -((-a + b - 1) / b); }

struct MappedKey
{
    int note;     // MIDI-noot die klinkt
    int base;     // nootnummer van trap 0
    int degree;   // trap in de toonladder (7 per octaaf), geldig als inScale
    bool inScale;
};

inline int degreeToNote (int base, int degree, const int* sc)
{
    const int oct = floorDiv (degree, 7);
    return base + oct * 12 + sc[degree - oct * 7];
}

// Zet een ingedrukte toets om naar de noot in de gekozen key.
inline MappedKey mapKey (int midi, int root, int scale, int keyMode)
{
    const int* sc = scaleIntervals (scale);

    if (keyMode == KeyWhite)
    {
        // Witte toetsen = de 7 trappen van de toonladder; C is de grondtoon.
        static const int whiteIdx[12] = { 0, 0, 1, 1, 2, 3, 3, 4, 4, 5, 5, 6 };
        const int oct = floorDiv (midi, 12);
        const int deg = whiteIdx[midi - oct * 12];
        const int base = (root > 6) ? root - 12 : root; // blijf dicht bij het origineel
        return { base + oct * 12 + sc[deg], base, oct * 7 + deg, true };
    }

    const int rel = midi - root;
    const int oct = floorDiv (rel, 12);
    const int pc = rel - oct * 12;
    int found = -1, below = 0;
    for (int d = 0; d < 7; ++d)
    {
        if (sc[d] == pc) found = d;
        if (sc[d] < pc) below = d;
    }
    if (found < 0)
    {
        if (keyMode == KeyOff) return { midi, root, 0, false };
        found = below; // snap naar de dichtstbijzijnde lagere toon in de key
    }
    return { root + oct * 12 + sc[found], root, oct * 7 + found, true };
}

// Bouwt het akkoord op een toets. Geeft het aantal noten terug (max 5).
inline int buildChord (const MappedKey& m, int scale, int chord, int follow, int* out)
{
    const int* sc = scaleIntervals (scale);
    const int count = (chord == ChordTriad) ? 3 : (chord == Chord7) ? 4 : (chord == Chord9) ? 5 : 1;
    if (count == 1) { out[0] = m.note; return 1; }

    if (follow == FollowDiatonic && m.inScale)
    {
        // Stapel tertsen binnen de toonladder: het akkoord past altijd in de key.
        for (int i = 0; i < count; ++i) out[i] = degreeToNote (m.base, m.degree + 2 * i, sc);
    }
    else
    {
        // Klassieke house-stab: het tonica-akkoord als vaste vorm, parallel verschoven.
        const int shape[5] = { 0, sc[2], sc[4], sc[6], sc[1] + 12 };
        for (int i = 0; i < count; ++i) out[i] = m.note + shape[i];
    }
    return count;
}

// ---------------------------------------------------------------- bouwstenen

struct Env
{
    float level = 0, aInc = 0, dCoef = 0, rCoef = 0, sus = 0;
    int stage = 0; // 0 uit, 1 attack, 2 decay/sustain, 4 release

    void set (float sr, float a, float d, float s, float r)
    {
        aInc = 1.0f / (std::max (a, 0.0005f) * sr);
        dCoef = std::exp (-6.9f / (std::max (d, 0.001f) * sr));
        rCoef = std::exp (-6.9f / (std::max (r, 0.001f) * sr));
        sus = s;
    }
    void gate (bool on) { stage = on ? 1 : (stage != 0 ? 4 : 0); }
    float next()
    {
        switch (stage)
        {
            case 1: level += aInc; if (level >= 1.0f) { level = 1.0f; stage = 2; } break;
            case 2: level = sus + (level - sus) * dCoef;
                    if (sus <= 0.0f && level < 1.0e-4f) { level = 0; stage = 0; } break;
            case 4: level *= rCoef; if (level < 1.0e-4f) { level = 0; stage = 0; } break;
            default: break;
        }
        return level;
    }
};

// Zero-delay-feedback state variable filter (lowpass).
struct SVF
{
    float ic1 = 0, ic2 = 0;
    void reset() { ic1 = ic2 = 0; }
    inline float lp (float v0, float a1, float a2, float a3)
    {
        const float v3 = v0 - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        return v2;
    }
};

inline float polyBlep (float t, float dt)
{
    if (t < dt) { t /= dt; return t + t - t * t - 1.0f; }
    if (t > 1.0f - dt) { t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
    return 0.0f;
}

inline float waveNaive (int w, float t)
{
    switch (w)
    {
        case WSaw: return 2.0f * t - 1.0f;
        case WSquare: return t < 0.5f ? 1.0f : -1.0f;
        case WTriangle: return t < 0.25f ? 4.0f * t : (t < 0.75f ? 2.0f - 4.0f * t : 4.0f * t - 4.0f);
        default: return std::sin (kTwoPi * t);
    }
}

inline float waveBlep (int w, float t, float dt)
{
    switch (w)
    {
        case WSaw: return 2.0f * t - 1.0f - polyBlep (t, dt);
        case WSquare:
        {
            float t2 = t + 0.5f; if (t2 >= 1.0f) t2 -= 1.0f;
            return (t < 0.5f ? 1.0f : -1.0f) + polyBlep (t, dt) - polyBlep (t2, dt);
        }
        default: return waveNaive (w, t);
    }
}

// ---------------------------------------------------------------- voice

struct Voice
{
    bool active = false, held = false, sustained = false;
    int key = -1;
    uint64_t age = 0;
    float vel = 1, pitch = 60, target = 60;
    float phA[kMaxUnison] {}, phB[kMaxUnison] {};
    float subPh = 0, modPh = 0, fmLevel = 1, pitchLevel = 1;
    Env amp, filt;
    SVF f1[2], f2[2];
    uint32_t rng = 0x12345678u;

    float rnd() { rng = rng * 1664525u + 1013904223u; return (float) (rng >> 8) * (1.0f / 16777216.0f); }

    void start (float note, int sourceKey, float velocity, const Params& p, uint64_t now, bool glideFromCurrent)
    {
        if (! active)
        {
            const int nu = std::clamp ((int) std::lround (p.unison), 1, kMaxUnison);
            for (int u = 0; u < kMaxUnison; ++u)
            {
                // Eén stem: vaste startfase voor een strakke, herhaalbare aanzet.
                phA[u] = (nu == 1) ? ((int) std::lround (p.waveA) == WSaw ? 0.5f : 0.0f) : rnd();
                phB[u] = (nu == 1) ? ((int) std::lround (p.waveB) == WSaw ? 0.5f : 0.0f) : rnd();
            }
            subPh = modPh = 0;
        }
        // Klinkt de stem nog (hertrigger)? Dan lopen alle fases door: geen klik,
        // en de FM-klank blijft per noot gelijk.
        fmLevel = pitchLevel = 1;
        if (! active) { amp.level = 0; filt.level = 0; for (auto& f : f1) f.reset(); for (auto& f : f2) f.reset(); }
        target = note;
        if (! (glideFromCurrent && active)) pitch = note;
        key = sourceKey; vel = velocity; age = now;
        active = held = true; sustained = false;
        amp.gate (true); filt.gate (true);
    }

    void release() { held = false; sustained = false; amp.gate (false); filt.gate (false); }

    // Rendert n (<= kCtrl) samples en telt ze op bij L/R.
    void render (float* L, float* R, int n, const Params& p, float sr, float lfo, float cutoff, float bend)
    {
        amp.set (sr, p.aA, p.aD, p.aS, p.aR);
        filt.set (sr, p.fA, p.fD, p.fS, p.fR);

        if (p.glide > 0.001f) pitch += (target - pitch) * (1.0f - std::exp (-(float) n / (p.glide * sr * 0.3f)));
        else pitch = target;

        const float pt = pitch + 12.0f * std::round (p.octave) + p.pitchEnvAmt * pitchLevel + p.lfoPitch * lfo + bend;
        const float f = 440.0f * std::pow (2.0f, (pt - 69.0f) / 12.0f);
        const float fB = f * std::pow (2.0f, (std::round (p.semiB) + p.fineB * 0.01f) / 12.0f);

        const int nu = std::clamp ((int) std::lround (p.unison), 1, kMaxUnison);
        const int wA = (int) std::lround (p.waveA), wB = (int) std::lround (p.waveB);
        float incA[kMaxUnison], incB[kMaxUnison], panL[kMaxUnison], panR[kMaxUnison];
        for (int u = 0; u < nu; ++u)
        {
            const float pos = (nu > 1) ? (2.0f * (float) u / (float) (nu - 1) - 1.0f) : 0.0f;
            const float r = std::pow (2.0f, pos * p.detune * 0.5f / 12.0f);
            incA[u] = std::min (f * r / sr, 0.45f);
            incB[u] = std::min (fB * r / sr, 0.45f);
            const float ang = (pos * p.spread + 1.0f) * kPi * 0.25f;
            panL[u] = std::cos (ang); panR[u] = std::sin (ang);
        }
        const float subInc = std::min (f * 0.5f / sr, 0.45f);
        const float modInc = std::min (f * p.fmRatio / sr, 0.45f);
        const float fmCycles = p.fmAmt * p.fmAmt * 10.0f * ((1.0f - p.fmEnv) + p.fmEnv * fmLevel) / kTwoPi;
        const bool useFm = fmCycles > 1.0e-5f;
        const float mixB = std::clamp (p.mix, 0.0f, 1.0f), mixA = 1.0f - mixB;
        const float uniGain = 1.41421f / std::sqrt ((float) nu);

        // Filtercoëfficiënten
        float fc = cutoff * std::pow (2.0f, p.envAmt * 8.0f * filt.level + p.keytrack * (pt - 60.0f) / 12.0f + p.lfoCut * 3.0f * lfo);
        fc = std::clamp (fc, 20.0f, 0.45f * sr);
        const float g = std::tan (kPi * fc / sr);
        const float k = 1.0f / (0.707f * std::pow (17.0f, std::clamp (p.reso, 0.0f, 1.0f)));
        const float a1 = 1.0f / (1.0f + g * (g + k)), a2 = g * a1, a3 = g * a2;
        const float kb = 1.41421f;
        const float b1 = 1.0f / (1.0f + g * (g + kb)), b2 = g * b1, b3 = g * b2;
        const bool two = p.slope24 > 0.5f;

        const float dg = 1.0f + p.drive * 7.0f;
        const float dComp = 1.0f / std::sqrt (dg);
        const bool useDrive = p.drive > 0.001f;
        const float velGain = (1.0f - p.velSens) + p.velSens * vel;
        const float outGain = 0.3f * velGain;

        for (int i = 0; i < n; ++i)
        {
            const float mod = useFm ? fmCycles * std::sin (kTwoPi * modPh) : 0.0f;
            modPh += modInc; if (modPh >= 1.0f) modPh -= 1.0f;

            float l = 0, r = 0;
            for (int u = 0; u < nu; ++u)
            {
                float s = 0;
                if (mixA > 0.0f)
                {
                    if (useFm) { float t = phA[u] + mod; t -= std::floor (t); s += mixA * waveNaive (wA, t); }
                    else s += mixA * waveBlep (wA, phA[u], incA[u]);
                }
                if (mixB > 0.0f) s += mixB * waveBlep (wB, phB[u], incB[u]);
                phA[u] += incA[u]; if (phA[u] >= 1.0f) phA[u] -= 1.0f;
                phB[u] += incB[u]; if (phB[u] >= 1.0f) phB[u] -= 1.0f;
                l += s * panL[u]; r += s * panR[u];
            }
            l *= uniGain; r *= uniGain;

            float c = p.sub * std::sin (kTwoPi * subPh);
            subPh += subInc; if (subPh >= 1.0f) subPh -= 1.0f;
            if (p.noise > 0.0f) c += p.noise * (2.0f * rnd() - 1.0f);
            l += c; r += c;

            if (useDrive) { l = std::tanh (l * dg) * dComp; r = std::tanh (r * dg) * dComp; }

            l = f1[0].lp (l, a1, a2, a3); r = f1[1].lp (r, a1, a2, a3);
            if (two) { l = f2[0].lp (l, b1, b2, b3); r = f2[1].lp (r, b1, b2, b3); }

            filt.next();
            const float a = amp.next() * outGain;
            L[i] += l * a; R[i] += r * a;
        }

        fmLevel *= std::exp (-6.9f * (float) n / (std::max (p.fmDecay, 0.005f) * sr));
        pitchLevel *= std::exp (-6.9f * (float) n / (std::max (p.pitchEnvDecay, 0.002f) * sr));
        if (amp.stage == 0) { active = false; held = false; }
    }
};

// ---------------------------------------------------------------- effecten

struct DelayLine
{
    std::vector<float> buf; int w = 0;
    void resize (int n) { buf.assign ((size_t) std::max (n, 4), 0.0f); w = 0; }
    void push (float x) { buf[(size_t) w] = x; if (++w >= (int) buf.size()) w = 0; }
    float read (float delay) const
    {
        const int n = (int) buf.size();
        delay = std::clamp (delay, 1.0f, (float) (n - 2));
        float pos = (float) w - delay; if (pos < 0) pos += (float) n;
        const int i0 = (int) pos; const float fr = pos - (float) i0;
        const int i1 = (i0 + 1 >= n) ? 0 : i0 + 1;
        return buf[(size_t) i0] + (buf[(size_t) i1] - buf[(size_t) i0]) * fr;
    }
};

struct Comb
{
    std::vector<float> buf; int idx = 0; float store = 0;
    void resize (int n) { buf.assign ((size_t) std::max (n, 1), 0.0f); idx = 0; store = 0; }
    inline float process (float in, float fb, float damp)
    {
        const float out = buf[(size_t) idx];
        store = out * (1.0f - damp) + store * damp;
        buf[(size_t) idx] = in + store * fb;
        if (++idx >= (int) buf.size()) idx = 0;
        return out;
    }
};

struct Allpass
{
    std::vector<float> buf; int idx = 0;
    void resize (int n) { buf.assign ((size_t) std::max (n, 1), 0.0f); idx = 0; }
    inline float process (float in)
    {
        const float b = buf[(size_t) idx];
        buf[(size_t) idx] = in + b * 0.5f;
        if (++idx >= (int) buf.size()) idx = 0;
        return b - in;
    }
};

struct Effects
{
    float sr = 44100;
    DelayLine chL, chR, dlL, dlR;
    float chPh = 0, dlLp[2] {}, dcState[2] {}, dlHp = 0, rvHp = 0, masterSm = -1, dlTimeSm = 0;
    Comb combL[8], combR[8];
    Allpass apL[4], apR[4];

    void prepare (float sampleRate)
    {
        sr = sampleRate;
        chL.resize ((int) (sr * 0.05f)); chR.resize ((int) (sr * 0.05f));
        dlL.resize ((int) (sr * 2.6f)); dlR.resize ((int) (sr * 2.6f));
        static const int ct[8] = { 1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617 };
        static const int at[4] = { 556, 441, 341, 225 };
        const float s = sr / 44100.0f;
        for (int i = 0; i < 8; ++i) { combL[i].resize ((int) ((float) ct[i] * s)); combR[i].resize ((int) ((float) (ct[i] + 23) * s)); }
        for (int i = 0; i < 4; ++i) { apL[i].resize ((int) ((float) at[i] * s)); apR[i].resize ((int) ((float) (at[i] + 23) * s)); }
        chPh = 0; dlLp[0] = dlLp[1] = dlHp = rvHp = 0; dlTimeSm = 0; masterSm = -1; dcState[0] = dcState[1] = 0;
    }

    void process (float* L, float* R, int n, const Params& p)
    {
        static const float beats[4] = { 0.25f, 0.5f, 0.75f, 1.0f };
        const float bpm = std::clamp (p.bpm, 40.0f, 300.0f);
        const float dlTarget = std::min (beats[std::clamp ((int) std::lround (p.delayTime), 0, 3)] * 60.0f / bpm * sr, sr * 2.5f);
        if (dlTimeSm <= 0) dlTimeSm = dlTarget;
        const float masterTarget = std::pow (10.0f, (p.master + p.level) / 20.0f);
        if (masterSm < 0) masterSm = masterTarget;
        const float hpCoef = 1.0f - std::exp (-kTwoPi * 220.0f / sr);
        const float lpCoef = 1.0f - std::exp (-kTwoPi * 4500.0f / sr);
        const float rvFb = 0.72f + 0.26f * std::clamp (p.reverbSize, 0.0f, 1.0f);
        const float dcCoef = 1.0f - std::exp (-kTwoPi * 8.0f / sr);
        const float chInc = 0.55f / sr;
        const bool doCh = p.chorus > 0.001f, doDl = p.delayMix > 0.001f, doRv = p.reverbMix > 0.001f;

        for (int i = 0; i < n; ++i)
        {
            float l = L[i], r = R[i];

            // DC-blokker (8 Hz): houdt de speakers en je limiter vrij van gelijkstroom
            dcState[0] += dcCoef * (l - dcState[0]); l -= dcState[0];
            dcState[1] += dcCoef * (r - dcState[1]); r -= dcState[1];

            if (doCh)
            {
                chL.push (l); chR.push (r);
                const float base = 0.012f * sr, depth = 0.004f * sr;
                const float wl = chL.read (base + depth * std::sin (kTwoPi * chPh));
                const float wr = chR.read (base + depth * std::sin (kTwoPi * (chPh + 0.25f)));
                chPh += chInc; if (chPh >= 1.0f) chPh -= 1.0f;
                l += p.chorus * 0.7f * (wl - l * 0.3f);
                r += p.chorus * 0.7f * (wr - r * 0.3f);
            }

            if (doDl)
            {
                dlTimeSm += (dlTarget - dlTimeSm) * 0.0005f;
                const float dL = dlL.read (dlTimeSm), dR = dlR.read (dlTimeSm);
                dlLp[0] += lpCoef * (dL - dlLp[0]); dlLp[1] += lpCoef * (dR - dlLp[1]);
                float in = 0.5f * (l + r);
                dlHp += hpCoef * (in - dlHp); in -= dlHp; // geen laag in de delay: de bas blijft strak
                dlL.push (in + dlLp[1] * p.delayFb);      // ping-pong
                dlR.push (dlLp[0] * p.delayFb);
                l += dL * p.delayMix; r += dR * p.delayMix;
            }

            if (doRv)
            {
                float in = 0.5f * (l + r);
                rvHp += hpCoef * (in - rvHp); in = (in - rvHp) * 0.03f;
                float wl = 0, wr = 0;
                for (int c = 0; c < 8; ++c) { wl += combL[c].process (in, rvFb, 0.35f); wr += combR[c].process (in, rvFb, 0.35f); }
                for (int a = 0; a < 4; ++a) { wl = apL[a].process (wl); wr = apR[a].process (wr); }
                l += wl * p.reverbMix * 1.6f; r += wr * p.reverbMix * 1.6f;
            }

            masterSm += (masterTarget - masterSm) * 0.002f;
            l *= masterSm; r *= masterSm;

            // Zachte begrenzer: tot 0.8 onaangetast, daarboven vloeiend naar max 1.0
            auto clip = [] (float x)
            {
                const float ax = std::fabs (x);
                if (ax <= 0.8f) return x;
                const float y = 0.8f + 0.2f * std::tanh ((ax - 0.8f) * 5.0f);
                return x < 0 ? -y : y;
            };
            L[i] = clip (l); R[i] = clip (r);
        }
    }
};

// ---------------------------------------------------------------- synth

class Synth
{
public:
    Params p;

    void prepare (float sampleRate)
    {
        sr = sampleRate;
        fx.prepare (sr);
        for (auto& v : voices) v = Voice();
        uint32_t seed = 0x9E3779B9u;
        for (auto& v : voices) { v.rng = seed; seed = seed * 1664525u + 1013904223u; }
        stackSize = 0; cutoffSm = p.cutoff; lfoPh = 0; bend = 0; pedal = false; clock = 0;
    }

    void noteOn (int key, float vel)
    {
        const MappedKey m = mapKey (key, (int) std::lround (p.root), (int) std::lround (p.scale), (int) std::lround (p.keyMode));

        if (p.mono > 0.5f)
        {
            removeFromStack (key);
            if (stackSize < kStack) { stackKeys[stackSize] = key; stackNotes[stackSize] = m.note; ++stackSize; }
            Voice& v = voices[0];
            for (int i = 1; i < kMaxVoices; ++i) if (voices[i].active && voices[i].held) voices[i].release();
            if (v.active && v.held && p.glide > 0.001f) { v.target = (float) m.note; v.key = key; } // legato
            else v.start ((float) m.note, key, vel, p, ++clock, p.glide > 0.001f);
            return;
        }

        int notes[5];
        const int count = buildChord (m, (int) std::lround (p.scale), (int) std::lround (p.chord), (int) std::lround (p.chordFollow), notes);
        for (int i = 0; i < count; ++i)
            allocate().start ((float) std::clamp (notes[i], 0, 127), key, vel, p, ++clock, false);
    }

    void noteOff (int key)
    {
        if (p.mono > 0.5f)
        {
            const bool wasTop = stackSize > 0 && stackKeys[stackSize - 1] == key;
            removeFromStack (key);
            Voice& v = voices[0];
            if (! (v.active && v.held && v.key == key) && ! wasTop) return;
            if (stackSize > 0) { v.target = (float) stackNotes[stackSize - 1]; v.key = stackKeys[stackSize - 1];
                                 if (p.glide <= 0.001f) v.start (v.target, v.key, v.vel, p, ++clock, false); }
            else v.release();
            return;
        }
        for (auto& v : voices)
            if (v.active && v.held && v.key == key)
            {
                if (pedal) v.sustained = true; else v.release();
            }
    }

    void setPedal (bool down)
    {
        pedal = down;
        if (! down) for (auto& v : voices) if (v.active && v.sustained) v.release();
    }

    void setBend (float semitones) { bend = semitones; }

    void allNotesOff()
    {
        for (auto& v : voices) if (v.active) v.release();
        stackSize = 0; pedal = false;
    }

    // Schrijft n samples naar L/R (overschrijft de buffers).
    void render (float* L, float* R, int n)
    {
        std::fill (L, L + n, 0.0f); std::fill (R, R + n, 0.0f);
        int done = 0;
        while (done < n)
        {
            const int len = std::min (kCtrl, n - done);
            const float lfo = std::sin (kTwoPi * lfoPh);
            lfoPh += p.lfoRate * (float) len / sr; lfoPh -= std::floor (lfoPh);
            cutoffSm += (p.cutoff - cutoffSm) * 0.25f;
            for (auto& v : voices)
                if (v.active) v.render (L + done, R + done, len, p, sr, lfo, cutoffSm, bend);
            done += len;
        }
        fx.process (L, R, n, p);
    }

private:
    static constexpr int kStack = 16;
    float sr = 44100, cutoffSm = 20000, lfoPh = 0, bend = 0;
    bool pedal = false;
    uint64_t clock = 0;
    Voice voices[kMaxVoices];
    Effects fx;
    int stackKeys[kStack] {}, stackNotes[kStack] {}, stackSize = 0;

    void removeFromStack (int key)
    {
        int j = 0;
        for (int i = 0; i < stackSize; ++i)
            if (stackKeys[i] != key) { stackKeys[j] = stackKeys[i]; stackNotes[j] = stackNotes[i]; ++j; }
        stackSize = j;
    }

    Voice& allocate()
    {
        for (auto& v : voices) if (! v.active) return v;
        Voice* best = nullptr;
        for (auto& v : voices) if (! v.held && (best == nullptr || v.amp.level < best->amp.level)) best = &v;
        if (best != nullptr) return *best;
        best = &voices[0];
        for (auto& v : voices) if (v.age < best->age) best = &v;
        return *best;
    }
};

} // namespace kelder
