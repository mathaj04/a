#pragma once
#include <iostream>
#include <chrono>

class Stopwatch 
{

    private:
        std::chrono::high_resolution_clock::time_point start_time;
        std::chrono::high_resolution_clock::time_point end_time;
    
        bool running;

    public:
        Stopwatch() : start_time{}, end_time{}, running(false) {}

        void Start();
        void Stop();

        double Get_elapsed_seconds() const;
        double Get_elapsed_milliseconds() const;
};

