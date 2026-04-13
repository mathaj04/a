#include <iostream>
#include <math.h>
#include <cstdlib>

#include "Stopwatch.h"
#include "Global.h"



// Zmniejszanie si³y operacji - definicje
// ----------------------------------------------------------------------------------------------

double Instrukcje_Worse(double pValue, int pNumberOfSumElements)
{
    double res = 0.0;

    if (pValue == 0) {
        res = 0;
    }
    if (pValue == 1) {
        res = 1;
    }
    if (pValue == 2) {
        res = 2;
    }
    return res;
}

double Instrukcje_Better(double pValue, int pNumberOfSumElements)
{
    double res = 0.0;

    if (pValue == 0) {
        res = 0;
    }
    else if (pValue == 1) {
        res = 1;
    }
    else if (pValue == 2) {
        res = 2;
    }
    return res;
}



void Instrukcje_Warunkowe_Test()
{
    std::cout << "Zmniejszanie sily operacji" << std::endl;
    std::cout << ".........................." << std::endl << std::endl;

    // Sta³e
    const int _NumberOfSumElements = 10000;
    const double _Base = 1.0001; // Wystarczaj¹co ma³a wartoœæ, ¿eby nie przekroczyæ zakresu

    // Zmienne
    double Instrukcje;
    double worse_time, better_time;
    double worse_time_sum = 0.0, better_time_sum = 0.0;

    std::cout << "Test poprawnoœci" << std::endl;
    std::cout << "Suma kwadratow (wersja gorsza) = " << Instrukcje_Worse(_Base, _NumberOfSumElements) << std::endl;
    std::cout << "Suma kwadratow (wersja lepsza) = " << Instrukcje_Better(_Base, _NumberOfSumElements) << std::endl;
    std::cout << std::endl;

    // Wyznaczanie œredniej
    for (int i = 0; i <= __NUMBER_OF_MEAN_ELEMENTS; i++)
    {
        // Pomiar wersja lepsza
        stopwatch.Start();
        Instrukcje = Instrukcje_Worse(_Base, _NumberOfSumElements);
        stopwatch.Stop();
        worse_time_sum += worse_time = stopwatch.Get_elapsed_milliseconds();
        std::cout << "Czas trawania (wersja gorsza) = " << worse_time << std::endl;

        // Pomiar wersja gorsza
        stopwatch.Start();
        Instrukcje = Instrukcje_Better(_Base, _NumberOfSumElements);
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