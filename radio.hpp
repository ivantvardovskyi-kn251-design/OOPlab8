#ifndef RADIO_HPP
#define RADIO_HPP

#include <stdexcept>
#include <string>

class RadioException : public std::runtime_error {
public:
    explicit RadioException(const std::string& msg) : std::runtime_error(msg) {}
};

class StationNotFoundException : public RadioException {
    std::string Station;

public:
    explicit StationNotFoundException(const std::string& name)
        : RadioException("Станцію \"" + name + "\" не знайдено у списку"), Station(name) {}
    const std::string& GetStation() const { return Station; }
};

class Radio {
public:
    static const int MAX_STATIONS = 10;

private:
    bool Power;
    double Frequency;
    std::string StationName;
    int Volume;

    int Tuning;
    int SavedVolume;

    std::string Names[MAX_STATIONS];
    double Freqs[MAX_STATIONS];
    int StationCount;

    void UpdateStation();

public:
    static constexpr double MIN_FREQ = 88.0;
    static constexpr double MAX_FREQ = 108.0;
    static constexpr double STEP = 0.5;

    Radio();
    Radio(double freq, int volume);
    Radio(const Radio& other);
    ~Radio();

    void Reset();
    bool AddStation(const std::string& name, double freq);

    void TurnOn();
    void TurnOff();
    bool SelectStation(const std::string& name);
    bool StartTuneUp();
    bool StartTuneDown();
    bool StopTune();
    bool VolumeUp();
    bool VolumeDown();

    bool IsOn() const { return Power; }
    double GetFrequency() const { return Frequency; }
    std::string GetStationName() const { return StationName; }
    int GetVolume() const { return Volume; }
    bool IsTuning() const { return Tuning != 0; }
    std::string State() const;
};

#endif
