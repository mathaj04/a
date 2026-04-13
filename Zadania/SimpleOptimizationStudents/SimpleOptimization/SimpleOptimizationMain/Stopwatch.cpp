#include "Stopwatch.h"

void Stopwatch::Start()
{
    start_time = std::chrono::high_resolution_clock::now();
    running = true;
}

void Stopwatch::Stop()
{
    end_time = std::chrono::high_resolution_clock::now();
    running = false;
}

double Stopwatch::Get_elapsed_seconds() const
{
    if (running) {
        return std::chrono::duration<double>
            (std::chrono::high_resolution_clock::now() - start_time).count();
    }
    else
    {
        return std::chrono::duration<double>(end_time - start_time).count();
    }
}

double Stopwatch::Get_elapsed_milliseconds() const
{
    if (running)
    {
        return std::chrono::duration<double, std::milli>(std::chrono::high_resolution_clock::now() - start_time).count();
    }
    else
    {
        return std::chrono::duration<double, std::milli>(end_time - start_time).count();
    }
}
