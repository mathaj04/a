#include <iostream>
#include <math.h>
#include <cstdlib>

#include "..\Stopwatch.h"
#include "..\Global.h"

#include "LoopJoinSplitCommon.h"
#include "LoopSplit.h"

// Rozszczepianie pêtli - definicje
// ----------------------------------------------------------------------------------------------

double CalculateSum_LoopSplit_Worse()
{

    double res = 0;

    for (int i = 0; i < __MAX_I; i++)
    {
        if (__A_HEAVY_LOOP_CONDITION(__X, __N))
            res += 1;
        else
            res += 2;
    }

    return res;
}

double CalculateSum_LoopSplit_Better()
{
    double res = 0;

    if (__A_HEAVY_LOOP_CONDITION(__X, __N))
        for (int i = 0; i < __MAX_I; i++)
        {
            res += 1;
        }
    else
        for (int i = 0; i < __MAX_I; i++)
        {
            res += 2;
        }

    return res;
}

void SplitLoops_Test()
{
    std::cout << "Rozszczepianie petli" << std::endl;
    std::cout << "...................." << std::endl << std::endl;

    // Zmienne
    double sumOfSomeElements;
    double worse_time, better_time;
    double worse_time_sum = 0.0, better_time_sum = 0.0;

    std::cout << "Test poprawnoœci" << std::endl;
    std::cout << "Suma (wersja gorsza) = " << CalculateSum_LoopSplit_Worse() << std::endl;
    std::cout << "Suma (wersja lepsza) = " << CalculateSum_LoopSplit_Better() << std::endl;
    std::cout << std::endl;

    // Wyznaczanie œredniej 
    for (int i = 0; i <= __NUMBER_OF_MEAN_ELEMENTS; i++)
    {
        // Pomiar wersja lepsza
        stopwatch.Start();
        sumOfSomeElements = CalculateSum_LoopSplit_Worse();
        stopwatch.Stop();
        worse_time_sum += worse_time = stopwatch.Get_elapsed_milliseconds();
        std::cout << "Czas trawania (wersja gorsza) = " << worse_time << std::endl;

        // Pomiar wersja gorsza
        stopwatch.Start();
        sumOfSomeElements = CalculateSum_LoopSplit_Better();
        stopwatch.Stop();
        better_time_sum += better_time = stopwatch.Get_elapsed_milliseconds();
        std::cout << "Czas trawania (wersja lepsza) = " << stopwatch.Get_elapsed_milliseconds() << std::endl;
    }

    std::cout << std::endl;
    std::cout << "Rozszczepianie petli - podsumowanie" << std::endl;
    std::cout << "Sredni czas trawania (wersja gorsza) = " << worse_time_sum / (double)__NUMBER_OF_MEAN_ELEMENTS << std::endl;
    std::cout << "Sredni czas trawania (wersja lepsza) = " << better_time_sum / (double)__NUMBER_OF_MEAN_ELEMENTS << std::endl;

    std::cin.get();
    system("cls");
}