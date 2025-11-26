/******************************************************************************
# Author:           Angel Lule
# Assignment:       CS162 - Assignment 4 (Farms App)
# Date:             2025-11-03
# Description:      Interactive text menu for managing a list of farms near
#                   Portland. Loads from "farms.txt" at start, then allows
#                   viewing, adding, removing, and searching. Saves on quit.
# Input:            
# Output:           
# Sources:          Assignment and style guide.
#******************************************************************************/
#include "main.h"
#include <iostream>
#include <cctype>
#include <cstring>

using namespace std;

int main()  {
   const char DATA_FILE[] = "farms.txt";
   FarmList farmList;
   bool running = true;

   printWelcome();
   if (!farmList.loadFromFile(DATA_FILE)) {
      cout << "No existing data found. Starting with an empty list.\n\n";
   }

   while (running) {
      printMenu();
      char choice = readMenuChoice();

      switch (choice) {
         case 'a': {
            cout << "\nAdd a new farm\n";
            Farm newFarm = promptFarm();
            farmList.insertSorted(newFarm);
            cout << "Farm added.\n\n";
            break;
         }
         case 'b': {
            farmList.listAllSorted(cout);
            break;
         }
         case 'c': {
            char city[MAX_LINE] = {0};
            readLine(city, MAX_LINE, "Enter city: ");
            farmList.listByCity(cout, city);
            break;
         }
         case 'd': {
            if (farmList.size() <= 0) {
               cout << "List is empty.\n\n";
            }
            else {
               int indexToRemove = readIntInRange(
                  "Enter index to remove: ", 0, farmList.size() - 1);
               if (farmList.removeAt(indexToRemove)) {
                  cout << "Removed index " << indexToRemove << ".\n\n";
               }
               else {
                  cout << "Invalid index.\n\n";
               }
            }
            break;
         }
         case 'e': {
            int produceId = readProduceIdByName("Enter produce name to search: ");
            if (produceId == PROD_INVALID) {
               cout << "Unknown produce.\n\n";
            }
            else {
               farmList.listByProduce(cout, produceId);
            }
            break;
         }
         case 'q': {
            cout << "Saving data...\n";
            if (farmList.saveToFile(DATA_FILE)) {
               cout << "Saved to " << DATA_FILE << ". Goodbye!\n";
            }
            else {
               cout << "Error saving to " << DATA_FILE << ".\n";
            }
            running = false;
            break;
         }
         default: {
            // Should not occur due to validation
            cout << "Unknown choice.\n\n";
            break;
         }
      }
   }

   return 0;
}

//Name:   printWelcome()
//Desc:   Prints the introduction message.
void printWelcome()  {
   cout << "Welcome!\n"
        << "This program will help you manage the local farms.\n\n";
}

//Name:   printMenu()
//Desc:   Displays the main menu options.
void printMenu()  {
   cout << "Pick an option from below:\n\n"
        << "(a) Add a new farm\n"
        << "(b) List farms by name with indices\n"
        << "(c) Search farms by location\n"
        << "(d) Remove a farm by index\n"
        << "(e) Search farms by produce name\n"
        << "(q) Quit\n";
}

//Name:   readMenuChoice()
//Desc:   Reads a validated menu choice.
char readMenuChoice()   {
   char buffer[MAX_LINE] = {0};
   char choice = ' ';
   bool ok = false;

   while (!ok) {
      cout << "Enter choice (a/b/c/d/e/q): ";
      cin.getline(buffer, MAX_LINE);
      if (strlen(buffer) == 1U) {
         choice = (char)tolower((unsigned char)buffer[0]);
         if (choice == 'a' || choice == 'b' || choice == 'c' ||
             choice == 'd' || choice == 'e' || choice == 'q') {
            ok = true;
         }
      }
      if (!ok) {
         cout << "Invalid choice. Please try again.\n";
      }
   }
   return choice;
}

//Name:   readLine(char*, int, const char*)
//Desc:   Prompt and read a full line into outBuffer (max outSize-1).
//input:  outBuffer, outSize, prompt
//output: 
void readLine(char* outBuffer, int outSize, const char* prompt)   {
   cout << prompt;
   cin.getline(outBuffer, outSize);
}

//Name:   readIntInRange(const char*, int, int)
//Desc:   Prompt until user enters an integer in [lowerBound, upperBound].
//input:  prompt, lowerBound, upperBound
//return: validated integer
int readIntInRange(const char* prompt, int lowerBound, int upperBound)  {
   int value = 0;
   bool valid = false;
   char line[MAX_LINE] = {0};

   while (!valid) {
      cout << prompt;
      cin.getline(line, MAX_LINE);

      bool anyDigit = false;
      int sign = 1;
      int index = 0;
      if (line[0] == '-' || line[0] == '+') {
         if (line[0] == '-') {
            sign = -1;
         }
         index = 1;
      }
      long accumulator = 0;
      while (line[index] != '\0' && isdigit((unsigned char)line[index])) {
         anyDigit = true;
         accumulator = accumulator * 10 + (line[index] - '0');
         index = index + 1;
      }
      if (line[index] == '\0' && anyDigit) {
         long signedValue = sign * accumulator;
         if (signedValue >= lowerBound && signedValue <= upperBound) {
            value = (int)signedValue;
            valid = true;
         }
      }
      if (!valid) {
         cout << "Please enter an integer between "
              << lowerBound << " and " << upperBound << ".\n";
      }
   }
   return value;
}

//Name:   readProduceIdByName(const char*)
//Desc:   Reads a produce name and converts to id (case-insensitive).
//return: produce id or PROD_INVALID
int readProduceIdByName(const char* prompt)  {
   char produceName[MAX_LINE] = {0};
   cout << prompt;
   cin.getline(produceName, MAX_LINE);
   return produceIdFromName(produceName);
}

//Name:   promptFarm()
//Desc:   Interactively prompt the user for all Farm fields.
//return: Farm object
Farm promptFarm() {
   Farm farm;
   char nameBuffer[MAX_LINE] = {0};
   char cityBuffer[MAX_LINE] = {0};

   readLine(nameBuffer, MAX_LINE, "Enter farm name: ");
   farm.setName(nameBuffer);

   readLine(cityBuffer, MAX_LINE, "Enter city: ");
   farm.setLocation(cityBuffer);

   int ratingValue = readIntInRange("Enter rating (1-5): ",
                                    MIN_RATING, MAX_RATING);
   farm.setRating(ratingValue);

   cout << "Enter produce items by name (type 'done' to finish).\n";
   cout << "Known examples: strawberry, tomato, cucumber, pumpkin, apple,\n"
        << "                berry, peach, pear, plum, cherry, grape, melon\n";

   bool done = false;
   while (!done) {
      char inputBuffer[MAX_LINE] = {0};
      cout << "Produce name (or 'done'): ";
      cin.getline(inputBuffer, MAX_LINE);

      if (ciCompare(inputBuffer, "done") == 0) {
         done = true;
      }
      else {
         int produceId = produceIdFromName(inputBuffer);
         if (produceId == PROD_INVALID) {
            cout << "Unknown produce. Try again.\n";
         }
         else {
            if (farm.addProduce(produceId)) {
               cout << "Added " << produceNameFromId(produceId) << ".\n";
            }
            else {
               cout << "Already present.\n";
            }
         }
      }
   }

   return farm;
}
