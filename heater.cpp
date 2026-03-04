#include "heater.h"

Heater::Heater(float startTemp, float incrementRate, float decrementRate)
    : m_temperature(startTemp)
    , m_incrementRate(incrementRate)
    , m_decrementRate(decrementRate)
    , m_cooling(false)
{
}

void Heater::update()
{
    if (m_cooling)
        m_temperature -= m_decrementRate;
    else
        m_temperature += m_incrementRate;
}

float Heater::getTemperature() const
{
    return m_temperature;
}

void Heater::setCooling(bool cooling)
{
    m_cooling = cooling;
}

Heater g_heater(20.0f, 0.5f, 1.0f);