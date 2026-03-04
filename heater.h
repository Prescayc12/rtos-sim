#pragma once

class Heater {
public:
    Heater(float startTemp, float incrementRate, float decrementRate);

    void update();
    float getTemperature() const;
    void setCooling(bool cooling);

private:
    float m_temperature;
    float m_incrementRate;
    float m_decrementRate;
    bool m_cooling;
};

extern Heater g_heater;