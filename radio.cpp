#include "radio.hpp"

#include <cmath>
#include <cstdio>

Radio::Radio() {
    Reset();
}

Radio::Radio(double freq, int volume) {
    Reset();
    Power = true;
    if (freq >= MIN_FREQ && freq <= MAX_FREQ) Frequency = freq;
    Volume = (volume < 0) ? 0 : (volume > 10 ? 10 : volume);
}

Radio::Radio(const Radio& other) {
    Power = other.Power;
    Frequency = other.Frequency;
    StationName = other.StationName;
    Volume = other.Volume;
    Tuning = other.Tuning;
    SavedVolume = other.SavedVolume;
    StationCount = other.StationCount;
    for (int i = 0; i < StationCount; i++) {
        Names[i] = other.Names[i];
        Freqs[i] = other.Freqs[i];
    }
}

Radio::~Radio() {
}

void Radio::Reset() {
    Power = false;
    Frequency = MIN_FREQ;
    StationName = "";
    Volume = 0;
    Tuning = 0;
    SavedVolume = 0;
    StationCount = 0;
}

bool Radio::AddStation(const std::string& name, double freq) {
    if (StationCount >= MAX_STATIONS || freq < MIN_FREQ || freq > MAX_FREQ) return false;
    Names[StationCount] = name;
    Freqs[StationCount] = freq;
    StationCount++;
    return true;
}

void Radio::UpdateStation() {
    StationName = "";
    for (int i = 0; i < StationCount; i++)
        if (std::fabs(Freqs[i] - Frequency) < 0.01) StationName = Names[i];
}

void Radio::TurnOn() {
    Power = true;
    Volume = 5;
    Frequency = MIN_FREQ;
    Tuning = 0;
    UpdateStation();
}

void Radio::TurnOff() {
    Power = false;
    Volume = 0;
    Tuning = 0;
    StationName = "";
}

bool Radio::SelectStation(const std::string& name) {
    if (!Power || Tuning) return false;
    for (int i = 0; i < StationCount; i++)
        if (Names[i] == name) {
            Frequency = Freqs[i];
            StationName = Names[i];
            return true;
        }
    throw StationNotFoundException(name);
}

bool Radio::StartTuneUp() {
    if (!Power || Frequency + STEP > MAX_FREQ + 1e-9) return false;
    if (!Tuning) SavedVolume = Volume;
    Tuning = 1;
    Volume = 0;
    Frequency += STEP;
    StationName = "";
    return true;
}

bool Radio::StartTuneDown() {
    if (!Power || Frequency - STEP < MIN_FREQ - 1e-9) return false;
    if (!Tuning) SavedVolume = Volume;
    Tuning = -1;
    Volume = 0;
    Frequency -= STEP;
    StationName = "";
    return true;
}

bool Radio::StopTune() {
    if (!Power || !Tuning) return false;
    Tuning = 0;
    Volume = SavedVolume;
    UpdateStation();
    return true;
}

bool Radio::VolumeUp() {
    if (!Power || Tuning || Volume >= 10) return false;
    Volume++;
    return true;
}

bool Radio::VolumeDown() {
    if (!Power || Tuning || Volume <= 0) return false;
    Volume--;
    return true;
}

std::string Radio::State() const {
    char buf[160];
    std::snprintf(buf, sizeof buf, "[%s] %.1f МГц, станція: %s, гучність: %d%s",
                  Power ? "УВІМК" : "ВИМК", Frequency,
                  StationName.empty() ? "-" : StationName.c_str(), Volume,
                  Tuning ? (Tuning > 0 ? " (налаштування вгору)" : " (налаштування вниз)") : "");
    return buf;
}
