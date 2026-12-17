# M5Clock (legacy)

Multi-app firmware for the M5Stack (ESP32), written in C++ with the Arduino framework.

## History

I wrote this firmware in 2020-2021, before AI coding tools. I published it in December 2026 from my local files.

- The code is unchanged, including its bugs, except that I removed Wi-Fi credentials from two commented-out lines.
- Each version has its own commit. The commit message gives the date the original file was last modified.
- Claude Code helped prepare this repository and README, and checked the code for borrowed parts. It did not write or change the firmware, apart from removing those credentials.

## What's inside

**`M5Clock/`**: the M5Stack firmware (January to August 2020, V1 to V6). V6 contains:

- analogue and digital clock
- calculator
- stopwatch, timer and alarm
- colour themes
- MP3/WAV player for files on an SD card

**`TWatch_port/`**: an unfinished port to the LilyGO T-Watch (February 2021). It maps the touchscreen to the three M5Stack buttons, and adds saved Wi-Fi networks, on-screen text entry and time sync over NTP. The player is not included.

I continued on the T-Watch with a separate project, [MClock](https://github.com/MINIAProgramStudio/Mclock).

## Status

Archived and not maintained. I have not rebuilt or tested the code since 2021, and I don't remember how well every feature worked.

## Borrowed code

- The MP3 playback setup is adapted from M5Stack's [PlayMP3FromSDToDAC](https://github.com/m5stack/M5Stack/tree/master/examples/Advanced/Audio/PlayMP3FromSDToDAC) example (MIT License, Copyright (c) 2017 M5Stack).
- `printDirectory` is adapted from the Arduino SD library's [listfiles](https://github.com/arduino-libraries/SD/tree/master/examples/listfiles) example.
- I may have adapted the calculator's parsing code (`findSign` and `calc`/`calculate`) from another source, but I don't remember and could not find one. If you recognise it, please open an issue and I will add credit.

Libraries used include M5Stack, ESP8266Audio and, in the port, TTGO TWatch Library, NTPClient and Time.
