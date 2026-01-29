#include "header.h"

Timer CreateTimer() {
    return (Timer){
        .endTime = 0,
        .isRunning = false
    };
}

void StartTimer(Timer *timer, double duration)
{
    timer->endTime = GetTime() + duration;
    timer->isRunning = true;
}

void StopTimer(Timer *timer){
    timer->isRunning = false;
}

/**
 * Returns the remaining seconds until the timer elapses.
 * If the timer has elapsed, returns 0, otherwise > 0.
 */
double TimerTimeLeft(Timer *timer)
{
    double elapsedTime = timer->endTime - GetTime();
    if(elapsedTime < 0) elapsedTime = 0;
    return elapsedTime;
}

/**
 * Returns true if the timer has fully elapsed and is active, otherwise false.
 * If ended succesfully, sets active to false.
 */
bool IsTimerElapsed(Timer *timer)
{
    return TimerTimeLeft(timer) <= 0;
}

bool IsTimerRunning(Timer *timer)
{
    return timer->isRunning;
}