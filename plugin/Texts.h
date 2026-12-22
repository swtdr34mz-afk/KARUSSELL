/* the tooltips and the short offline manual */
#pragma once
#include "SwtdHelp.h"
static const swtd::TipText kTips[] = {
    { "SPEED A", u8"The speed of the phaser." },
    { "DEPTH A", u8"How far the phaser travels." },
    { "PHASER", u8"How much phaser." },
    { "FEEDBACK", u8"Both get sharper: right metallic, left hollow." },
    { "SPEED B", u8"The speed of the flanger." },
    { "DEPTH B", u8"How far the flanger travels." },
    { "FLANGER", u8"How much flanger." },
    { "MIX", u8"Dry to wet." },
    { "DISPLAY", u8"The outer ring is the phaser, the inner one the flanger. In the middle the notches they cut." },
    { "PRESET", u8"Click: the list, save and folder. The arrows: the one before, the next." },
    { "PRO", u8"Every control. The same sound, only more knobs." },
};
static const swtd::ManLine kManual[] = {
    { 'P', u8"A phaser and a flanger on one merry-go-round, each at its own speed.", u8"" },
    { 'H', u8"All aboard", u8"" },
    { 'R', u8"STEP 1", u8"Load it on a pad, an electric piano or a guitar (maker swtdr34mz)." },
    { 'R', u8"STEP 2", u8"PHASER for the slow swirl, FLANGER for the jet." },
    { 'R', u8"STEP 3", u8"PRO: give them different speeds, then it never repeats." },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"Right-click a knob for MIDI Learn. Double-click: back to the default. Cmd/Ctrl-click: type a value. Shift while turning: fine.", u8"" },
    { 0, nullptr, nullptr },
};
