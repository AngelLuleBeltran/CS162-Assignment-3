/******************************************************************************
# Author:           Angel Lule
# Assignment:       CS162 - Assignment 4 (Farms App)
# Date:             2025-11-03
# Description:      Prototypes for UI helpers and input validation.
#******************************************************************************/
#ifndef MAIN_H
#define MAIN_H

#include "farmlist.h"

using namespace std;

// Menu/UI
void printWelcome();
void printMenu();
char readMenuChoice();

// Input reading / validation
void readLine(char* outBuffer, int outSize, const char* prompt);
int  readIntInRange(const char* prompt, int lowerBound, int upperBound);
int  readProduceIdByName(const char* prompt);

// Build a Farm from user input
Farm promptFarm();

#endif // MAIN_H
