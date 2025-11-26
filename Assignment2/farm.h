/******************************************************************************
# Author:           Angel Lule
# Assignment:       CS162 - Assignment 4 (Farms App)
# Date:             2025-11-03
# Description:      Farm class models a single farm using dynamically-allocated
#                   C-strings for name and location, and a dynamic array for a
#                   farm's produce list. This header declares the class and
#                   its public interface. All instance data are private and
#                   managed via the Rule of Three.
# Input:            N/A (see main.cpp for UI).
# Output:           N/A (see main.cpp for UI).
# Sources:          Course style guide and assignment spec.
#******************************************************************************/
#ifndef FARM_H
#define FARM_H

#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

//------------------------------ Constants ------------------------------------
const int MIN_RATING = 1;
const int MAX_RATING = 5;
const int MAX_LINE   = 512;   // For temporary user/file buffers

//------------------------------ Produce Enum ---------------------------------
// Update names here to grow the catalog. Values must remain 1..N.
enum ProduceType {
   PROD_INVALID = 0,
   PROD_STRAWBERRY = 1,
   PROD_TOMATO     = 2,
   PROD_CUCUMBER   = 3,
   PROD_PUMPKIN    = 4,
   PROD_APPLE      = 5,
   PROD_BERRY      = 6,
   PROD_PEACH      = 7,
   PROD_PEAR       = 8,
   PROD_PLUM       = 9,
   PROD_CHERRY     = 10,
   PROD_GRAPE      = 11,
   PROD_MELON      = 12
};

// Return a lowercased produce name string for display; caller must not free.
const char* produceNameFromId(int id);
// Convert a (case-insensitive) name to an id; returns PROD_INVALID if not found.
int produceIdFromName(const char* name);

//------------------------------ Farm Class -----------------------------------
class Farm {
public:
   // Constructors / Rule of Three / Destructor
   Farm();                                   // Default
   Farm(const Farm& other);                   // Copy
   Farm& operator=(const Farm& other);       // Assign
   ~Farm();                                  // Destructor

   // Mutators
   void setName(const char* newName);
   void setLocation(const char* newLocation);
   void setRating(int newRating);

   // Produce operations (manages dynamic int array)
   void clearProduce();
   bool addProduce(int produceId);           // Avoid duplicates, returns success
   bool hasProduce(int produceId) const;

   // Accessors
   const char* getName() const;
   const char* getLocation() const;
   int getRating() const;
   int getProduceCount() const;
   const int* getProduceArray() const;       // For serialization

   // I/O helpers (CSV-ish with ';' and ',' as per spec)
   // Format: name;location;rating;count;id,id,id,
   bool readFromLine(const char* line);      // Returns success
   void writeToStream(ostream& out) const;

private:
   // Helpers
   static char* allocCopy(const char* src);  // allocate exact-sized copy
   static char* allocLowerCopy(const char* src);

   // Instance data
   char* farmName;
   char* farmLocation;
   int farmRating;

   int* produceArray;         // dynamic array of ids
   int produceCount;
   int produceCapacity;

   void ensureProduceCapacity(int neededCapacity);
   void freeAll();
};

// Case-insensitive strcmp helper (ASCII only).
int ciCompare(const char* a, const char* b);

#endif // FARM_H
