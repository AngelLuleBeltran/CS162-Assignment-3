/******************************************************************************
# Author:           Angel Lule
# Assignment:       CS162 - Assignment 4 (Farms App)
# Date:             2025-11-03
# Description:      Farm class implementation.
#******************************************************************************/
#include "farm.h"
#include <cstdlib>

using namespace std;

//-------------------------- Produce name tables -------------------------------
static const char* PRODUCE_NAMES[] = {
   "invalid",
   "strawberry",
   "tomato",
   "cucumber",
   "pumpkin",
   "apple",
   "berry",
   "peach",
   "pear",
   "plum",
   "cherry",
   "grape",
   "melon"
};
static const int PRODUCE_NAMES_COUNT =
   (int)(sizeof(PRODUCE_NAMES) / sizeof(PRODUCE_NAMES[0]));

const char* produceNameFromId(int id)  {
   const char* name = "invalid";
   if (id >= 1 && id < PRODUCE_NAMES_COUNT) {
      name = PRODUCE_NAMES[id];
   }
   return name;
}

int produceIdFromName(const char* name)   {
   int resultId = PROD_INVALID;
   if (name != nullptr) {
      for (int index = 1; index < PRODUCE_NAMES_COUNT; ++index) {
         if (ciCompare(name, PRODUCE_NAMES[index]) == 0) {
            resultId = index;
         }
      }
   }
   return resultId;
}

//----------------------------- Helpers ----------------------------------------
int ciCompare(const char* a, const char* b)  {
   int diff = 0;
   size_t index = 0U;
   while (diff == 0 && a != nullptr && b != nullptr &&
          a[index] != '\0' && b[index] != '\0') {
      unsigned char charA = (unsigned char)tolower(a[index]);
      unsigned char charB = (unsigned char)tolower(b[index]);
      if (charA < charB) {
         diff = -1;
      }
      else {
         if (charA > charB) {
            diff = 1;
         }
      }
      index = index + 1;
   }
   if (diff == 0 && a != nullptr && b != nullptr) {
      if (a[index] == '\0' && b[index] == '\0') {
         diff = 0;
      }
      else {
         if (a[index] == '\0') {
            diff = -1;
         }
         else {
            diff = 1;
         }
      }
   }
   return diff;
}

char* Farm::allocCopy(const char* src) {
   char* copy = nullptr;
   if (src != nullptr) {
     size_t len = strlen(src);
     copy = new char[len + 1];
     strncpy(copy, src, len + 1);
   }
   return copy;
}

char* Farm::allocLowerCopy(const char* src)  {
   char* copy = nullptr;
   if (src != nullptr) {
      size_t len = strlen(src);
      copy = new char[len + 1];
      for (size_t index = 0; index < len; ++index) {
         copy[index] = (char)tolower((unsigned char)src[index]);
      }
      copy[len] = '\0';
   }
   return copy;
}

Farm::Farm()
: farmName(nullptr), farmLocation(nullptr), farmRating(MIN_RATING),
  produceArray(nullptr), produceCount(0), produceCapacity(0)   {
}

Farm::Farm(const Farm& other)
: farmName(nullptr), farmLocation(nullptr), farmRating(MIN_RATING),
  produceArray(nullptr), produceCount(0), produceCapacity(0)
{
   setName(other.getName());
   setLocation(other.getLocation());
   setRating(other.getRating());
   if (other.getProduceCount() > 0) {
      ensureProduceCapacity(other.getProduceCount());
      produceCount = other.getProduceCount();
      for (int index = 0; index < produceCount; ++index) {
         produceArray[index] = other.getProduceArray()[index];
      }
   }
}

Farm& Farm::operator=(const Farm& other)  {
   if (this != &other) {
      setName(other.getName());
      setLocation(other.getLocation());
      setRating(other.getRating());
      clearProduce();
      if (other.getProduceCount() > 0) {
         ensureProduceCapacity(other.getProduceCount());
         produceCount = other.getProduceCount();
         for (int index = 0; index < produceCount; ++index) {
            produceArray[index] = other.getProduceArray()[index];
         }
      }
   }
   return *this;
}

Farm::~Farm()  {
   freeAll();
}

void Farm::freeAll() {
   if (farmName != nullptr) {
      delete [] farmName;
      farmName = nullptr;
   }
   if (farmLocation != nullptr) {
      delete [] farmLocation;
      farmLocation = nullptr;
   }
   if (produceArray != nullptr) {
      delete [] produceArray;
      produceArray = nullptr;
   }
   farmRating = MIN_RATING;
   produceCount = 0;
   produceCapacity = 0;
}

//------------------------------ Mutators --------------------------------------
void Farm::setName(const char* newName)   {
   if (farmName != nullptr) {
      delete [] farmName;
      farmName = nullptr;
   }
   if (newName != nullptr) {
      farmName = allocCopy(newName);
   }
}

void Farm::setLocation(const char* newLocation) {
   if (farmLocation != nullptr) {
      delete [] farmLocation;
      farmLocation = nullptr;
   }
   if (newLocation != nullptr) {
      farmLocation = allocCopy(newLocation);
   }
}

void Farm::setRating(int newRating) {
   int validatedRating = newRating;
   if (validatedRating < MIN_RATING) {
      validatedRating = MIN_RATING;
   }
   if (validatedRating > MAX_RATING) {
      validatedRating = MAX_RATING;
   }
   farmRating = validatedRating;
}

void Farm::ensureProduceCapacity(int neededCapacity)  {
   if (neededCapacity <= produceCapacity) {
      // nothing
   }
   else {
      int newCapacity = (produceCapacity == 0) ? 4 : produceCapacity;
      while (newCapacity < neededCapacity) {
         newCapacity = newCapacity * 2;
      }
      int* newArray = new int[newCapacity];
      for (int index = 0; index < produceCount; ++index) {
         newArray[index] = (produceArray != nullptr) ? produceArray[index] : 0;
      }
      if (produceArray != nullptr) {
         delete [] produceArray;
      }
      produceArray = newArray;
      produceCapacity = newCapacity;
   }
}

void Farm::clearProduce()  {
   if (produceArray != nullptr) {
      delete [] produceArray;
      produceArray = nullptr;
   }
   produceCount = 0;
   produceCapacity = 0;
}

bool Farm::addProduce(int produceId)   {
   bool added = false;
   if (produceId > 0) {
      bool exists = hasProduce(produceId);
      if (!exists) {
         ensureProduceCapacity(produceCount + 1);
         produceArray[produceCount] = produceId;
         produceCount = produceCount + 1;
         added = true;
      }
   }
   return added;
}

bool Farm::hasProduce(int produceId) const   {
   bool found = false;
   int index = 0;
   while (!found && index < produceCount) {
      if (produceArray[index] == produceId) {
         found = true;
      }
      index = index + 1;
   }
   return found;
}

//------------------------------ Accessors -------------------------------------
const char* Farm::getName() const   {
   return (farmName == nullptr) ? "" : farmName;
}

const char* Farm::getLocation() const  {
   return (farmLocation == nullptr) ? "" : farmLocation;
}

int Farm::getRating() const   {
   return farmRating;
}

int Farm::getProduceCount() const   {
   return produceCount;
}

const int* Farm::getProduceArray() const  {
   return produceArray;
}

bool Farm::readFromLine(const char* line) {
   
   bool parsedOk = false;

   if (line != nullptr) {
      
      char buffer[MAX_LINE] = {0};
      strncpy(buffer, line, MAX_LINE - 1);

      char* nameToken = strtok(buffer, ";");
      char* locationToken  = strtok(nullptr, ";");
      char* ratingToken = strtok(nullptr, ";");
      char* countToken  = strtok(nullptr, ";");
      char* listToken = strtok(nullptr, "\r\n");

      if (nameToken != nullptr && locationToken != nullptr &&
          ratingToken != nullptr && countToken != nullptr && listToken != nullptr) {
         int ratingValue = atoi(ratingToken);

         setName(nameToken);
         setLocation(locationToken);
         setRating(ratingValue);
         clearProduce();

         // Parse comma-separated ids (may end with trailing comma)
         char listCopy[MAX_LINE] = {0};
         strncpy(listCopy, listToken, MAX_LINE - 1);

         char* idToken = strtok(listCopy, ",");
         while (idToken != nullptr) {
            int id = atoi(idToken);
            if (id > 0) {
               addProduce(id);
            }
            idToken = strtok(nullptr, ",");
         }
         parsedOk = (strlen(getName()) > 0U && strlen(getLocation()) > 0U);
      }
   }
   return parsedOk;
}

void Farm::writeToStream(ostream& out) const {
   
   out << getName() << ';'
       << getLocation() << ';'
       << getRating() << ';'
       << getProduceCount() << ';';

   int index = 0;
   while (index < produceCount) {
      out << produceArray[index] << ',';
      index = index + 1;
   }
   out << '\n';
}
