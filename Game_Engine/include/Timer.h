#pragma once

class Timer {
public:
    Timer(const float& max);
    float GetCurrentTimer();
    const float GetCurrentTimer() const;
    float GetMinTimer();
    const float GetMinTimer() const;
    float GetMaxTimer();
    const float GetMaxTimer() const;
    void SetMinTimer(const float& val);
    void SetMaxTimer(const float& val);
    void Next(const float& deltatime);
    void Previous(const float& deltatime);
    void ResetBegin();
    void ResetEnd();
    bool IsEnd();
    bool IsBegin();
    float GetAutoTimerMinToMax(const float& deltatime);
    float GetAutoTimerMaxToMin(const float& deltatime);
    float GetTimerMinToMax(const float& min, const float& max, const float& deltatime);
    float GetTimerMaxToMin(const float& min, const float& max, const float& deltatime);
    bool AutoIsTimeMinToMax(const float& deltatime);
    bool AutoIsTimeMaxToMin(const float& deltatime);
    bool IsTimeMinToMax(const float& min, const float& max, const float& deltatime);
    bool IsTimeMaxToMin(const float& min, const float& max, const float& deltatime);
    void Increment(const float& add, const float& deltatime);
    void Decrement(const float& remove, const float& deltatime);

private:
    void VerifyMax();
    void VerifyMin();
    void VerifyMax(const float& max);
    void VerifyMin(const float& min);

    float m_maxTimer;
    float m_minTimer;
    float m_currentTimer;
};