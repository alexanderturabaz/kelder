# Kelder

House bass- en stab-synth (VST3 / AU / standalone) voor jackin house, tech house, UK house en garage.
24 presets, een key-systeem voor alle 12 toonsoorten en 8 toonladders, en alle klanken zijn volledig aan te passen.

## Wat zit erin

- **24 presets** in vier stijlen, per stijl 3 bassen en 3 stabs.
- **Key-systeem** (blijft staan als je van preset wisselt):
  - *Key*: C t/m B. *Scale*: Minor, Major, Dorian, Phrygian, Lydian, Mixolydian, Harmonic Minor, Melodic Minor.
  - *Key Lock – Snap to key*: een toets buiten de toonladder zakt naar de dichtstbijzijnde lagere toon in je key.
  - *Key Lock – White keys*: de witte toetsen zijn de 7 trappen van je toonladder, C is altijd de grondtoon.
  - *Key Lock – Off*: gewoon chromatisch spelen.
- **Akkoorden met één vinger** (Chord: Triad, 7th of 9th):
  - *Diatonic*: het akkoord volgt de toonladder, dus mineur of majeur naargelang de trap.
  - *Parallel*: het tonica-akkoord als vaste vorm die meeschuift, zoals een gesamplede house-stab.
- **Synth**: 2 oscillatoren, unison tot 7 stemmen, sub, ruis, FM, pitch-punch, 12/24 dB filter met drive,
  2 envelopes, LFO, mono met glide.
- **Effecten**: chorus, tempo-gesynchroniseerde ping-pong delay, reverb, zachte begrenzer.

De bassen staan op Octave -2 of -1: speel ze rond C5 in de FL Studio piano roll (MIDI-noot 60).

## Bouwen via GitHub (geen programmeerkennis nodig)

1. Maak een gratis account op github.com en maak een nieuwe (private) repository.
2. Upload de volledige inhoud van deze map, inclusief de map `.github`.
3. Open het tabblad **Actions**. De build start vanzelf en duurt ongeveer 10 minuten.
4. Klik op de afgeronde build en download onderaan **Kelder-Mac** (of **Kelder-Windows**).

## Installeren op Mac

De Mac-build is universeel (Apple Silicon en Intel) en werkt vanaf macOS 10.15.

1. Pak de download uit. Daarin zit `Kelder-Mac.zip`; pak die ook uit.
2. Open Terminal, typ `bash ` (met een spatie erachter), sleep `Installeer_op_Mac.command` in het venster
   en druk op Enter. Het script zet de VST3 en de AU op de juiste plek en haalt de macOS-blokkade eraf.
3. Open FL Studio: Options > Manage plugins > Find installed plugins. Kelder staat daarna bij de generators.

Handmatig kan ook: kopieer `Kelder.vst3` naar `~/Library/Audio/Plug-Ins/VST3` en `Kelder.component` naar
`~/Library/Audio/Plug-Ins/Components`, en voer daarna in Terminal uit:

    xattr -cr ~/Library/Audio/Plug-Ins/VST3/Kelder.vst3 ~/Library/Audio/Plug-Ins/Components/Kelder.component

De plugin is niet door Apple ondertekend (daarvoor is een betaald Apple Developer-account nodig). Daarom is
die Terminal-stap nodig; dubbelklikken op het script blokkeert macOS meestal.

## Installeren op Windows

Kopieer de map `Kelder.vst3` naar `C:\Program Files\Common Files\VST3` en laat FL Studio opnieuw zoeken.

## Zelf bouwen

Nodig: CMake 3.22+, en Visual Studio 2022 (Windows) of Xcode (Mac).

    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release

De plugin staat daarna in `build/Kelder_artefacts/Release`.

## Presets aanpassen of toevoegen

Alle presets staan in `Source/Presets.h` als een lijst met parameterwaarden. Kopieer een bestaande preset,
geef hem een nieuwe naam en pas de waarden aan. De parameternamen staan in `Source/Engine.h`.

## Licentie

Kelder gebruikt JUCE 8. Voor eigen gebruik is dat gratis. Wil je de plugin verkopen of verspreiden,
lees dan eerst de licentievoorwaarden van JUCE op juce.com.
