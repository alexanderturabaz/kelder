// Offline test: rendert elke preset, controleert niveaus en het key-systeem.
// Bouwen: g++ -O2 -std=c++17 -I Source Tests/render_test.cpp -o render_test
#include "Presets.h"
#include <cstdio>
#include <string>

using namespace kelder;

static void writeWav (const std::string& path, const std::vector<float>& l, const std::vector<float>& r, int sr)
{
    FILE* f = std::fopen (path.c_str(), "wb");
    if (! f) return;
    const uint32_t n = (uint32_t) l.size(), bytes = n * 4;
    auto w32 = [f] (uint32_t v) { std::fwrite (&v, 4, 1, f); };
    auto w16 = [f] (uint16_t v) { std::fwrite (&v, 2, 1, f); };
    std::fwrite ("RIFF", 1, 4, f); w32 (36 + bytes); std::fwrite ("WAVEfmt ", 1, 8, f);
    w32 (16); w16 (1); w16 (2); w32 ((uint32_t) sr); w32 ((uint32_t) sr * 4); w16 (4); w16 (16);
    std::fwrite ("data", 1, 4, f); w32 (bytes);
    for (uint32_t i = 0; i < n; ++i)
    {
        w16 ((uint16_t) (int16_t) std::lround (std::clamp (l[i], -1.0f, 1.0f) * 32767.0f));
        w16 ((uint16_t) (int16_t) std::lround (std::clamp (r[i], -1.0f, 1.0f) * 32767.0f));
    }
    std::fclose (f);
}

static int failures = 0;
static void check (bool ok, const char* what) { if (! ok) { ++failures; std::printf ("  FOUT: %s\n", what); } }

int main (int argc, char** argv)
{
    const std::string outDir = argc > 1 ? argv[1] : ".";
    const int sr = 44100;

    // --- key-systeem
    {
        // A mineur, snap: C# (61) hoort niet in A mineur en zakt naar C (60)
        check (mapKey (61, 9, 0, KeySnap).note == 60, "snap C# -> C in A mineur");
        check (mapKey (60, 9, 0, KeySnap).note == 60, "C blijft C in A mineur");
        // Elke toets moet in elke key en toonladder op een toon uit die toonladder uitkomen
        for (int root = 0; root < 12; ++root)
            for (int scale = 0; scale < 8; ++scale)
                for (int mode = KeySnap; mode <= KeyWhite; ++mode)
                    for (int key = 0; key < 128; ++key)
                    {
                        const MappedKey m = mapKey (key, root, scale, mode);
                        const int pc = ((m.note - root) % 12 + 12) % 12;
                        bool in = false;
                        for (int d = 0; d < 7; ++d) in = in || scaleIntervals (scale)[d] == pc;
                        if (! in) { check (false, "noot buiten de toonladder"); root = scale = 99; break; }
                        int ch[5];
                        const int n = buildChord (m, scale, Chord9, FollowDiatonic, ch);
                        for (int i = 0; i < n; ++i)
                        {
                            const int cpc = ((ch[i] - root) % 12 + 12) % 12;
                            bool cin = false;
                            for (int d = 0; d < 7; ++d) cin = cin || scaleIntervals (scale)[d] == cpc;
                            if (! cin) { check (false, "akkoordtoon buiten de toonladder"); root = scale = 99; break; }
                        }
                    }
        // A mineur: septiemakkoord op A = A C E G; C majeur op C = C E G B
        int ch[5];
        buildChord (mapKey (57, 9, 0, KeySnap), 0, Chord7, FollowDiatonic, ch);
        check (ch[0] == 57 && ch[1] == 60 && ch[2] == 64 && ch[3] == 67, "Am7 = A C E G");
        buildChord (mapKey (60, 0, 1, KeySnap), 1, Chord7, FollowDiatonic, ch);
        check (ch[0] == 60 && ch[1] == 64 && ch[2] == 67 && ch[3] == 71, "Cmaj7 = C E G B");
        // Witte toetsen in F# mineur: C speelt F#
        check (((mapKey (60, 6, 0, KeyWhite).note % 12) == 6), "witte toetsen: C -> F#");
        std::printf ("key-systeem gecontroleerd\n");
    }

    // --- presets bestaan en verwijzen naar bestaande parameters
    for (const auto& pr : presets())
        for (const auto& v : pr.values)
        {
            bool found = false;
            for (const auto& d : paramDefs())
                if (std::strcmp (d.id, v.first) == 0) { found = true; check (v.second >= d.min && v.second <= d.max, v.first); }
            check (found, v.first);
        }

    // --- renderen
    std::vector<float> allL, allR;
    std::printf ("%-28s %7s %7s %7s\n", "preset", "piek", "rms", "dc");
    for (const auto& pr : presets())
    {
        Synth s;
        applyPreset (s.p, pr);
        s.p.root = 9; s.p.scale = 0; s.p.keyMode = KeySnap; // A mineur
        s.prepare ((float) sr);

        const bool bass = s.p.mono > 0.5f;
        const int step = (int) (60.0 / 125.0 / 2.0 * sr); // 1/8 noot op 125 bpm
        const int keysBass[8] = { 57, 57, 60, 57, 64, 57, 62, 60 };
        const int keysStab[4] = { 57, 60, 53, 55 };
        const int total = step * 8 + sr; // 2 maten-ish plus uitklinken
        std::vector<float> l ((size_t) total), r ((size_t) total);

        int pos = 0;
        const int block = 64;
        while (pos < total)
        {
            const int n = std::min (block, total - pos);
            for (int i = 0; i < 8; ++i)
            {
                const int on = i * step, off = on + (bass ? step * 3 / 4 : step);
                if (bass)
                {
                    if (on >= pos && on < pos + n) s.noteOn (keysBass[i], 0.9f);
                    if (off >= pos && off < pos + n) s.noteOff (keysBass[i]);
                }
                else if (i % 2 == 0)
                {
                    if (on >= pos && on < pos + n) s.noteOn (keysStab[i / 2], 0.9f);
                    if (off >= pos && off < pos + n) s.noteOff (keysStab[i / 2]);
                }
            }
            s.render (l.data() + pos, r.data() + pos, n);
            pos += n;
        }

        double peak = 0, sum = 0, dc = 0; bool finite = true;
        for (int i = 0; i < total; ++i)
        {
            finite = finite && std::isfinite (l[(size_t) i]) && std::isfinite (r[(size_t) i]);
            peak = std::max (peak, (double) std::max (std::fabs (l[(size_t) i]), std::fabs (r[(size_t) i])));
            sum += 0.5 * (l[(size_t) i] * l[(size_t) i] + r[(size_t) i] * r[(size_t) i]);
            dc += l[(size_t) i];
        }
        const double rms = std::sqrt (sum / total);
        const double tail = std::fabs (l[(size_t) total - 1]) + std::fabs (r[(size_t) total - 1]);
        std::printf ("%-28s %7.3f %7.3f %7.4f\n", pr.name, peak, rms, dc / total);
        check (finite, "NaN of oneindig in de uitvoer");
        check (peak > 0.15, "te zacht");
        check (peak < 0.999, "raakt de begrenzer");
        check (std::fabs (dc / total) < 0.01, "DC-offset");
        check (tail < 0.05, "klinkt niet uit");

        std::string file = pr.name;
        for (auto& c : file) if (c == ' ') c = '_';
        writeWav (outDir + "/" + file + ".wav", l, r, sr);
        allL.insert (allL.end(), l.begin(), l.end());
        allR.insert (allR.end(), r.begin(), r.end());
    }
    writeWav (outDir + "/Kelder_alle_presets.wav", allL, allR, sr);

    // --- stemming: A (57) met octaaf 0 moet 220 Hz zijn
    {
        Synth s; s.p.waveA = WSine; s.p.keyMode = KeyOff; s.prepare ((float) sr);
        std::vector<float> l ((size_t) sr), r ((size_t) sr);
        s.noteOn (57, 1.0f); s.render (l.data(), r.data(), sr);
        int crossings = 0;
        for (int i = 1; i < sr; ++i) if (l[(size_t) i - 1] < 0 && l[(size_t) i] >= 0) ++crossings;
        std::printf ("stemming: %d Hz (verwacht 220)\n", crossings);
        check (std::abs (crossings - 220) <= 1, "stemming");
    }

    std::printf (failures == 0 ? "ALLES OK\n" : "%d FOUTEN\n", failures);
    return failures == 0 ? 0 : 1;
}
