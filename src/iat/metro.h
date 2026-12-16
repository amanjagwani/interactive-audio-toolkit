#ifndef METRO_H
#define METRO_H

#include <Arduino.h>
#include <ArduinoJson.h>
#include <atomic>

namespace iat
{

class Metro
{
    std::atomic<unsigned long> lastClick;
    std::atomic<bool> isRunning;
    std::atomic<float> millisPerBeat;
    std::atomic<bool> click;
    std::atomic<uint32_t> clickCount{0};
    std::atomic<int> bpm;

  public:
    Metro(int bpm) : lastClick(0), isRunning(0), bpm(bpm)
    {
        millisPerBeat = 60000.0f / bpm;
    }

    void start()
    {
        isRunning = 1;
        lastClick = millis();
    }
    void setSavedBpm()
    {
        millisPerBeat = 60000.0f / (bpm + 0.000001);
        Serial.print("Metro loaded saved BPM: ");
        Serial.println(bpm.load());
    }
    void setBpm(int globBpm)
    {
        bpm = globBpm;
        millisPerBeat = 60000.0f / (globBpm + 0.000001);
    }

    int getBpm()
    {
        return bpm;
    }

    bool getClick()
    {
        unsigned long now = millis();
        if (isRunning && (now - lastClick) >= millisPerBeat)
        {
            click = 1;
            unsigned long next = lastClick + (unsigned long)millisPerBeat;
            lastClick = (now - next >= (unsigned long)millisPerBeat) ? now : next;
            clickCount.store(clickCount.load(std::memory_order_relaxed) + 1, std::memory_order_relaxed);
        }
        else
        {
            click = 0;
        }

        return click;
    }

    bool clickSince(uint32_t &lastSeen)
    {
        uint32_t count = clickCount.load(std::memory_order_relaxed);
        if (count == lastSeen)
        {
            return false;
        }
        lastSeen = count;
        return true;
    }

    void stop()
    {
        isRunning = 0;
        click = 0;
    }

    bool getStatus()
    {
        return isRunning;
    }
};

}

#endif
