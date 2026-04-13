#include <iostream>
#include <math.h>
#include <cstdlib>

#include "..\Stopwatch.h"
#include "..\Global.h"

// Usuwanie wyra¿eñ niezmienniczych
// ----------------------------------------------------------------------------------------------

double SumOfSines_Worse(double pSineArgument, int pNumberOfSumElements)
{
    double res = 0.0;

    for (int i = 0; i < pNumberOfSumElements; i++)
    {
        res += std::sin(pSineArgument);
    }

    return res;
}

double SumOfSines_Better(double pSineArgument, int pNumberOfSumElements)
{
    double res = 0.0;
    auto sina = sin(pSineArgument);
    for (int i = 0; i < pNumberOfSumElements; i++)
    {
        res += sina;
    }

    return res;
}

void RemoveInvariants_Test()
{
    std::cout << "Usuwanie wyrazen niezmienniczych" << std::endl;
    std::cout << "................................" << std::endl << std::endl;

    // Sta³e
    const int _NumberOfSumElements = 10000;
    const double _SineArgument = 3.14159265358979323846 / 2.0;

    // Zmienne
    double sumOfSines;
    double worse_time, better_time;
    double worse_time_sum = 0.0, better_time_sum = 0.0;

    std::cout << "Test poprawnoœci" << std::endl;
    std::cout << "Suma sinusow (wersja gorsza) = " << SumOfSines_Worse(_SineArgument, _NumberOfSumElements) << std::endl;
    std::cout << "Suma sinusow (wersja lepsza) = " << SumOfSines_Better(_SineArgument, _NumberOfSumElements) << std::endl;
    std::cout << std::endl;

    // Wyznaczanie œredniej 
    for (int i = 0; i <= __NUMBER_OF_MEAN_ELEMENTS; i++)
    {
        // Pomiar wersja lepsza
        stopwatch.Start();
        sumOfSines = SumOfSines_Worse(_SineArgument, _NumberOfSumElements);
        stopwatch.Stop();
        worse_time_sum += worse_time = stopwatch.Get_elapsed_milliseconds();
        std::cout << "Czas trawania (wersja gorsza) = " << worse_time << std::endl;

        // Pomiar wersja gorsza
        stopwatch.Start();
        sumOfSines = SumOfSines_Better(_SineArgument, _NumberOfSumElements);
        stopwatch.Stop();
        better_time_sum += better_time = stopwatch.Get_elapsed_milliseconds();
        std::cout << "Czas trawania (wersja lepsza) = " << stopwatch.Get_elapsed_milliseconds() << std::endl;
    }

    std::cout << std::endl;
    std::cout << "Usuwanie wyrazen niezmienniczych - podsumowanie" << std::endl;
    std::cout << "Sredni czas trawania (wersja gorsza) = " << worse_time_sum / (double)__NUMBER_OF_MEAN_ELEMENTS << std::endl;
    std::cout << "Sredni czas trawania (wersja lepsza) = " << better_time_sum / (double)__NUMBER_OF_MEAN_ELEMENTS << std::endl;

    std::cin.get();
    system("cls");
}