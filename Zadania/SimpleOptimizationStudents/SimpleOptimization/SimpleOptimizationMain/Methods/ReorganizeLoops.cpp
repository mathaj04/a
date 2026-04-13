#include <iostream>
#include <math.h>

#include "..\Stopwatch.h"
#include "..\Global.h"

#include "ReorganizeLoops.h"

// Reorganizacja pêtli
// ----------------------------------------------------------------------------------------------

int InitLoopCall_Worse = 0;
int InitLoopCall_Better = 0;

int OpenLoop(versionType pVersionType)
{
    int count;

    if (pVersionType == worse)
        InitLoopCall_Worse++;

    if (pVersionType == better)
        InitLoopCall_Better++;


    for (count = 0; count < 10000; count++);

    return count < 100;
}

double CalculateSum_ReorganizeLoops_Worse()
{
    double res = 0;

    for (int i = OpenLoop(worse); i < __MAX_FIRST_LOOP_I; i++)
        for (int j = OpenLoop(worse); j < __MAX_SECOND_LOOP_J; j++)
            for (int k = OpenLoop(worse); k < __MAX_THIRD_LOOP_K; k++)
                res += i;
    return res;
}

double CalculateSum_ReorganizeLoops_Better()
{
    double res = 0;

    for (int k = OpenLoop(better); k < __MAX_THIRD_LOOP_K; k++)
        for (int j = OpenLoop(better); j < __MAX_SECOND_LOOP_J; j++)
            for (int i = OpenLoop(better); i < __MAX_FIRST_LOOP_I; i++)
                res += k;
    return res;
}

void ReorganizeLoops_Test()
{
    std::cout << "Reorganizacja petli" << std::endl;
    std::cout << "..................." << std::endl << std::endl;

    // Zmienne
    double sumOfSomeElements;
    double worse_time, better_time;
    double worse_time_sum = 0.0, better_time_sum = 0.0;

    std::cout << "Test poprawnoœci" << std::endl;
    std::cout << "Suma (wersja lepsza) = " << CalculateSum_ReorganizeLoops_Better() << std::endl;
    std::cout << "Suma (wersja gorsza) = " << CalculateSum_ReorganizeLoops_Worse() << std::endl;
    std::cout << std::endl;

    // Reset liczników otwarcia przed w³aœciwym pomiarem
    InitLoopCall_Worse = 0;
    InitLoopCall_Better = 0;

    // Wyznaczanie œredniej 
    for (int i = 0; i <= __NUMBER_OF_MEAN_ELEMENTS; i++)
    {
        // Pomiar wersja lepsza
        stopwatch.Start();
        sumOfSomeElements = CalculateSum_ReorganizeLoops_Worse();
        stopwatch.Stop();
        worse_time_sum += worse_time = stopwatch.Get_elapsed_milliseconds();
        std::cout << "Czas trawania (wersja gorsza) = " << worse_time << std::endl;

        // Pomiar wersja gorsza
        stopwatch.Start();
        sumOfSomeElements = CalculateSum_ReorganizeLoops_Better();
        stopwatch.Stop();
        better_time_sum += better_time = stopwatch.Get_elapsed_milliseconds();
        std::cout << "Czas trawania (wersja lepsza) = " << stopwatch.Get_elapsed_milliseconds() << std::endl;
    }

    std::cout << std::endl;
    std::cout << "Reorganizacja petli - podsumowanie" << std::endl;
    std::cout << "Liczba otwarc petli (wersja gorsza) = " << InitLoopCall_Worse << std::endl;
    std::cout << "Sredni czas trawania (wersja gorsza) = " << worse_time_sum / (double)__NUMBER_OF_MEAN_ELEMENTS << std::endl;
    std::cout << "Liczba otwarc petli (wersja lepsza) = " << InitLoopCall_Better << std::endl;
    std::cout << "Sredni czas trawania (wersja lepsza) = " << better_time_sum / (double)__NUMBER_OF_MEAN_ELEMENTS << std::endl;

    std::cin.get();

}