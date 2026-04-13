#pragma once

// Reorganizacja pêtli - nag³ówki
// ----------------------------------------------------------------------------------------------

// Zakresy pêtli
#define __MAX_FIRST_LOOP_I 20
#define __MAX_SECOND_LOOP_J 10
#define __MAX_THIRD_LOOP_K 5

extern int InitLoopCall_Worse;
extern int InitLoopCall_Better;

typedef enum { worse = 1, better = 2 } versionType;

int OpenLoop(versionType pVersionType);

double CalculateSum_ReorganizeLoops_Worse();

double CalculateSum_ReorganizeLoops_Better();

void ReorganizeLoops_Test();