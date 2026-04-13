#include <iostream>
#include <math.h>
#include <cstdlib>

#include "..\Stopwatch.h"
#include "..\Global.h"

#include "ReduceOperationPower.h"

// Zmniejszanie si³y operacji - definicje
// ----------------------------------------------------------------------------------------------

double SumOfSquares_Worse(double pValue, int pNumberOfSumElements)
{
    double res = 0.0;

    for (int i = 0; i < pNumberOfSumElements; i++)
    {
        res += std::pow(pValue, 2);
    }

    return res;
}

double SumOfSquares_Better(double pValue, int pNumberOfSumElements)
{
    double res = 0.0;

    for (int i = 0; i < pNumberOfSumElements; i++)
    {
        res += pValue*pValue;
    }

    return res;
}

void ReduceOperationPower_Test()
{
    std::cout << "Zmniejszanie sily operacji" << std::endl;
    std::cout << ".........................." << std::endl << std::endl;

    // Sta³e
    const int _NumberOfSumElements = 10000;
    const double _Base = 1.0001; // Wystarczaj¹co ma³a wartoœæ, ¿eby nie przekroczyæ zakresu

    // Zmienne
    double sumOfSquares;
    double worse_time, better_time;
    double worse_time_sum = 0.0, better_time_sum = 0.0;

    std::cout << "Test poprawnoœci" << std::endl;
    std::cout << "Suma kwadratow (wersja gorsza) = " << SumOfSquares_Worse(_Base, _NumberOfSumElements) << std::endl;
    std::cout << "Suma kwadratow (wersja lepsza) = " << SumOfSquares_Better(_Base, _NumberOfSumElements) << std::endl;
    std::cout << std::endl;

    // Wyznaczanie œredniej
    for (int i = 0; i <= __NUMBER_OF_MEAN_ELEMENTS; i++)
    {
        // Pomiar wersja lepsza
        stopwatch.Start();
        sumOfSquares = SumOfSquares_Worse(_Base, _NumberOfSumElements);
        stopwatch.Stop();
        worse_time_sum += worse_time = stopwatch.Get_elapsed_milliseconds();
        std::cout << "Czas trawania (wersja gorsza) = " << worse_time << std::endl;

        // Pomiar wersja gorsza
        stopwatch.Start();
        sumOfSquares = SumOfSquares_Better(_Base, _NumberOfSumElements);
        stopwatch.Stop();
        better_time_sum += better_time = stopwatch.Get_elapsed_milliseconds();
        std::cout << "Czas trawania (wersja lepsza) = " << stopwatch.Get_elapsed_milliseconds() << std::endl;
    }

    std::cout << std::endl;
    std::cout << "Zmniejszanie sily operacji - podsumowanie" << std::endl;
    std::cout << "Sredni czas trawania (wersja gorsza) = " << worse_time_sum / (double)__NUMBER_OF_MEAN_ELEMENTS << std::endl;
    std::cout << "Sredni czas trawania (wersja lepsza) = " << better_time_sum / (double)__NUMBER_OF_MEAN_ELEMENTS << std::endl;

    std::cin.get();
    system("cls");
}