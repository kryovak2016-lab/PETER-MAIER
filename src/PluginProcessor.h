/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 swtdr34mz (PETER MAIER) */
#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <atomic>
#include "panflute.h"
#include "scales.h"
#include "SwtdMidiLearn.h"
#include "SwtdTuning.h"

namespace pmp {
enum Param { EDGE, AIR, WOOD, WARM, LIFE, GLISS, VIB, RATE, ROOM, SIZE, VOL, MPE, SCALE, BLACK, KIND, ROOT, NPARAM };
inline bool isSwitch(int p) { return p == MPE || p == SCALE || p == BLACK; }
constexpr int PIPES = 22, LOW = 55;      /* one pipe for every tone of G major, G3 to G6 */
inline int pipeTone(int i) { static const int M[7] = { 0, 2, 4, 5, 7, 9, 11 }; return LOW + M[i % 7] + 12 * (i / 7); }
/* the pipe a tone is blown on (semitones above the lowest): its own, or the next higher one, tilted */
inline int pipeOf(int semi) { for (int i = 0; i < PIPES; i++) if (pipeTone(i) - LOW >= semi) return i; return PIPES - 1; }
inline const char *noteName(int pc) { static const char *const N[12] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" }; return N[((pc % 12) + 12) % 12]; }
juce::String shownAs(int param, float value);
inline bool ofTheSound(int p) { return p < VOL; }        /* the scale and its root belong to the piece, not to the sound */
struct Def { const char *id, *name; float lo, hi, def; const char *unit; };
/* the start values = INIT = the first listening example, the approved sound (25.12.2026) */
inline const Def DEF[NPARAM] = {
    { "edge", "EDGE", 0, 1, .50f, "" }, { "air", "AIR", 0, 1, .50f, "" }, { "wood", "WOOD", 0, 1, .22f, "" }, { "warm", "WARM", 0, 1, .40f, "" }, { "life", "LIFE", 0, 1, .50f, "" }, { "gliss", "GLISS", 0, 1, 0, "" },
    { "vib", "VIBRATO", 0, 1, .55f, "" }, { "rate", "RATE", 2.5f, 7, 4.9f, "Hz" }, { "room", "ROOM", 0, 1, .34f, "" }, { "size", "SIZE", 0, 1, .64f, "" }, { "vol", "VOLUME", -30, 12, 0, "dB" },
    { "mpe", "MPE", 0, 1, 1, "" }, { "scale", "SCALE", 0, 1, 1, "" }, { "black", "BLACK KEYS", 0, 1, 0, "" }, { "kind", "SCALE KIND", 0, scales::NSCALES - 1, 0, "" }, { "root", "ROOT", 0, 11, 4, "" } };
struct Set { int p; float v; };
struct Preset { const char *name; std::vector<Set> set; };
inline const std::vector<Preset> &presets()
{
    static const std::vector<Preset> p {
        { "INIT", { { SCALE, 1 } } },
        /* a slow line over a valley: much breath, a wide room, a deep vibrato that takes its time */
        { "CONDOR AT DAWN", { { EDGE, .42f }, { AIR, .64f }, { WOOD, .30f }, { WARM, .48f }, { LIFE, .62f }, { GLISS, 0 }, { VIB, .68f }, { RATE, 4.4f }, { ROOM, .48f }, { SIZE, .74f } } },
        /* the deep pipes, close and round, nearly a hum */
        { "ALTIPLANO", { { EDGE, .30f }, { AIR, .56f }, { WOOD, .40f }, { WARM, .66f }, { LIFE, .40f }, { GLISS, 0 }, { VIB, .38f }, { RATE, 4.1f }, { ROOM, .40f }, { SIZE, .68f } } },
        /* he stands between two shops and gives everything: bright, near, runs over the pipes into every leap */
        { "PEDESTRIAN ZONE", { { EDGE, .68f }, { AIR, .46f }, { WOOD, .16f }, { WARM, .20f }, { LIFE, .68f }, { GLISS, .42f }, { VIB, .66f }, { RATE, 5.5f }, { ROOM, .24f }, { SIZE, .36f } } },
        /* ---- MEWING bank: 11 flute presets (added, nothing above changed) ---- */
        { "MEWING: PURRING COLD FROSTING", { { EDGE, .30f }, { AIR, .80f }, { WARM, .70f }, { LIFE, .35f }, { VIB, .70f }, { RATE, 3.6f }, { ROOM, .75f }, { SIZE, .85f } } },
        { "MEWING: DREAMY WIND CHIMES I", { { EDGE, .20f }, { AIR, .55f }, { WOOD, .10f }, { LIFE, .85f }, { VIB, .55f }, { RATE, 5.0f }, { ROOM, .85f }, { SIZE, .95f } } },
        { "MEWING: DREAMY WIND CHIMES II", { { EDGE, .18f }, { AIR, .60f }, { WOOD, .12f }, { LIFE, .80f }, { VIB, .50f }, { RATE, 5.6f }, { ROOM, .90f }, { SIZE, 1.0f } } },
        { "MEWING: DREAMY WIND CHIMES III", { { EDGE, .15f }, { AIR, .65f }, { WOOD, .10f }, { LIFE, .78f }, { VIB, .60f }, { RATE, 4.6f }, { ROOM, .95f }, { SIZE, 1.0f } } },
        { "MEWING: BATTLE KAT", { { EDGE, .35f }, { AIR, .30f }, { WOOD, .85f }, { WARM, .85f }, { LIFE, .25f }, { VIB, .30f }, { RATE, 3.2f }, { ROOM, .55f }, { SIZE, .70f }, { VOL, 2.0f } } },
        { "MEWING: HELIUM MEWTWO", { { EDGE, .85f }, { AIR, .50f }, { WOOD, .05f }, { WARM, .10f }, { LIFE, .95f }, { VIB, .85f }, { RATE, 6.6f }, { ROOM, .35f }, { SIZE, .45f } } },
        { "MEWING: MEWING FLUTE", { { EDGE, .45f }, { AIR, .45f }, { WOOD, .35f }, { WARM, .40f }, { LIFE, .70f }, { GLISS, .75f }, { VIB, .60f }, { RATE, 5.5f }, { ROOM, .55f }, { SIZE, .60f } } },
        { "MEWING: MEWKODIK", { { EDGE, .70f }, { AIR, .60f }, { WOOD, .15f }, { WARM, .65f }, { LIFE, .85f }, { VIB, .40f }, { RATE, 4.0f }, { ROOM, .95f }, { SIZE, 1.0f }, { VOL, 3.0f } } },
        { "MEWING: PURRFECTIONS", { { EDGE, .55f }, { AIR, .40f }, { WOOD, .10f }, { WARM, .15f }, { LIFE, .90f }, { VIB, .65f }, { RATE, 6.0f }, { ROOM, .30f }, { SIZE, .40f }, { VOL, 4.0f } } },
        { "MEWING: HORNGEMS", { { EDGE, .15f }, { AIR, .35f }, { WOOD, .85f }, { WARM, .80f }, { LIFE, .30f }, { VIB, .35f }, { RATE, 3.5f }, { ROOM, .50f }, { SIZE, .65f } } },
        { "MEWING: FLUTE HORNET", { { EDGE, .85f }, { AIR, .75f }, { WOOD, .20f }, { WARM, .20f }, { LIFE, .80f }, { GLISS, .55f }, { VIB, .90f }, { RATE, 6.8f }, { ROOM, .45f }, { SIZE, .55f } } } };
    return p;
}
}
class PeterMaierProcessor : public juce::AudioProcessor, public swtd::MidiLearnHost
{
public:
    swtd::MidiLearn midiLearn;
    swtd::MidiLearn &getMidiLearn() override { return midiLearn; }
    PeterMaierProcessor();
    ~PeterMaierProcessor() override = default;
    void prepareToPlay(double, int) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout &) const override;
    void processBlock(juce::AudioBuffer<float> &, juce::MidiBuffer &) override;
    using AudioProcessor::processBlock;
    juce::AudioProcessorEditor *createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "PETER MAIER"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    bool supportsMPE() const override { return true; }
    double getTailLengthSeconds() const override { return 8.0; }
    int getNumPrograms() override { return (int)pmp::presets().size(); }
    int getCurrentProgram() override { return program; }
    void setCurrentProgram(int) override;
    const juce::String getProgramName(int i) override { return i >= 0 && i < getNumPrograms() ? pmp::presets()[(size_t)i].name : ""; }
    void changeProgramName(int, const juce::String &) override {}
    void getStateInformation(juce::MemoryBlock &) override;
    void setStateInformation(const void *, int) override;
    juce::RangedAudioParameter *param(int p) const { return params[p]; }
    float value(int p) const { return raw[p]->load(); }
    uint32_t sounding() const { return tones.load(); }               /* the tones that sound right now, one bit each, C = 0 */
    int fingered() const { return fingers.load(); }                    /* semitones above the lowest pipe, -1: nobody plays */
    float breath() const { return breathShown.load(); }                /* how hard he blows, 0 to 1 */
    float trembling() const { return vibShown.load(); }                /* the vibrato, -1 to 1 */
    void touch(int pipe) { finger = pipe; }                            /* a click on a pipe blows it as long as the mouse is down; -1: let go */
    int beat() const { return blocks.load(); }                         /* counts the blocks: a host that stops asking for sound leaves everything else as it was */
    juce::String userName() const { const juce::ScopedLock l(nameLock); return user; }
    void setUserName(const juce::String &n) { const juce::ScopedLock l(nameLock); user = n; }
    double uiScale = 0.0;
    std::atomic<int> program { 0 };
    juce::AudioProcessorValueTreeState apvts;
private:
    static juce::AudioProcessorValueTreeState::ParameterLayout layout();
    void handle(const juce::MidiMessage &);
    void press(int note, float vel, int ch); void lift(int note);
    void play(int note, float vel, int ch); void stop(int note);
    /* GLISS: a bound leap runs over the pipes in between */
    void go(int key, float vel, int ch, bool bound); void nextPipe(); void hush(); struct Way { int key; float vel; } way[40]; int nway = 0, iway = 0, wayCh = 1; double wayLeft = 0, wayStep = 0; int sounds = -1;
    void silence(); void hand(); void controls(); void render(float *, float *, int);
    void tellScale();
    pm::alive::Players solo; swtd::Tuning tuning; std::atomic<int> finger { -1 }; int fingerNow = -1; scales::Tone tone[128] {}; std::atomic<uint32_t> tones { 0 };
    struct Down { int note = 0; float vel = 0; int ch = 1; };
    Down held[32]; int
