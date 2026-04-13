#pragma once

#include <iostream>

#include "Stopwatch.h"
#include "Global.h"

#include "Methods/ReduceOperationPower.h"
#include "Methods/RemoveInvariants.h"
#include "Methods/LoopSplit.h"
#include "Methods/LoopJoin.h"
#include "Methods/ReorganizeLoops.h"
#include "Methods/InstrukcjeWarunkowe.h"

// Main
// ----------------------------------------------------------------------------------------------
int main()
{
    std::cout << "Laboratorium inżynierii oprogramowania - optymalizacja pamięciowa" << std::endl;
    std::cout << "-----------------------------------------------------------------" << std::endl << std::endl;

    ReduceOperationPower_Test();
    RemoveInvariants_Test();
    SplitLoops_Test();
    JoinLoops_Test();
    ReorganizeLoops_Test();
    Instrukcje_Warunkowe_Test();
	
	//TO DO: Dodać test czsów działania instrukcji warunkowych
}

