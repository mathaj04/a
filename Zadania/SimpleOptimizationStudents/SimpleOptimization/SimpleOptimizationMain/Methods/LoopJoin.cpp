#include <iostream>
#include <math.h>
#include <cstdlib>

#include "../Stopwatch.h"
#include "../Global.h"

#include "LoopJoinSplitCommon.h"
#include "LoopJoin.h"

// £¹czenie pêtli - definicje
// ----------------------------------------------------------------------------------------------

double CalculateSum_LoopJoin_Worse()
{

    double res = 0;

    for (int i = 0; __A_HEAVY_LOOP_CONDITION(__X, __N) && i < __MAX_I; i++)
        res += i;

    for (int i = 0; __A_HEAVY_LOOP_CONDITION(__X, __N) && i < __MAX_I; i++)
        res -= 0.5 * (double)i;

    return res;
}

double CalculateSum_LoopJoin_Better()
{
    double res = 0;

    for (int i = 0; __A_HEAVY_LOOP_CONDITION(__X, __N) && i < __MAX_I; i++)
    {
        res += i;
        res -= 0.5 * (double)i;
    }

    return res;
}

void JoinLoops_Test()
{
    std::cout << "Laczenie petli" << std::endl;
    std::cout << ".............." << std::endl << std::endl;

    // Zmienne
    double sumOfSomeElements;
    double worse_time, better_time;
    double worse_time_sum = 0.0, better_time_sum = 0.0;

    std::cout << "Test poprawnoœci" << std::endl;
    std::cout << "Suma (wersja gorsza) = " << CalculateSum_LoopJoin_Worse() << std::endl;
    std::cout << "Suma (wersja lepsza) = " << CalculateSum_LoopJoin_Better() << std::endl;
    std::cout << std::endl;

    // Wyznaczanie œredniej 
    for (int i = 0; i <= __NUMBER_OF_MEAN_ELEMENTS; i++)
    {
        // Pomiar wersja lepsza
        stopwatch.Start();
        sumOfSomeElements = CalculateSum_LoopJoin_Worse();
        stopwatch.Stop();
        worse_time_sum += worse_time = stopwatch.Get_elapsed_milliseconds();
        std::cout << "Czas trawania (wersja gorsza) = " << worse_time << std::endl;

        // Pomiar wersja gorsza
        stopwatch.Start();
        sumOfSomeElements = CalculateSum_LoopJoin_Better();
        stopwatch.Stop();
        better_time_sum += better_time = stopwatch.Get_elapsed_milliseconds();
        std::cout << "Czas trawania (wersja lepsza) = " << stopwatch.Get_elapsed_milliseconds() << std::endl;
    }

    std::cout << std::endl;
    std::cout << "Laczenie petli - podsumowanie" << std::endl;
    std::cout << "Sredni czas trawania (wersja gorsza) = " << worse_time_sum / (double)__NUMBER_OF_MEAN_ELEMENTS << std::endl;
    std::cout << "Sredni czas trawania (wersja lepsza) = " << better_time_sum / (double)__NUMBER_OF_MEAN_ELEMENTS << std::endl;

    std::cin.get();
    system("cls");
}