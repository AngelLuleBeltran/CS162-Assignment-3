/******************************************************************************
# Author:           Angel Lule
# Assignment:       CS162 - Assignment 4 (Farms App)
# Date:             2025-11-03
# Description:      FarmList implementation using a linear linked list of Farm.
#******************************************************************************/
#include "farmlist.h"
#include <fstream>

using namespace std;

FarmList::FarmList()
: head(nullptr), farmCount(0) {
}

FarmList::FarmList(const FarmList& other)
: head(nullptr), farmCount(0) {
   copyFrom(other);
}

FarmList& FarmList::operator=(const FarmList& other) {
   if (this != &other) {
      freeAll();
      copyFrom(other);
   }
   return *this;
}

FarmList::~FarmList() {
   freeAll();
}

// Delete all nodes in the list
void FarmList::freeAll() {
   Node* curr = head;
   while (curr != nullptr) {
      Node* nextNode = curr->next;
      delete curr;
      curr = nextNode;
   }
   head = nullptr;
   farmCount = 0;
}

// Deep copy from another FarmList
void FarmList::copyFrom(const FarmList& other) {
   Node* otherCurr = other.head;
   Node* prevNew = nullptr;

   while (otherCurr != nullptr) {
      Node* newNode = new Node(otherCurr->data);

      if (prevNew == nullptr) {
         head = newNode;
      } else {
         prevNew->next = newNode;
      }

      prevNew = newNode;
      otherCurr = otherCurr->next;
   }

   farmCount = other.farmCount;
}

int FarmList::size() const {
   return farmCount;
}

// Insert a Farm so that list remains sorted by farm name (case-insensitive)
void FarmList::insertSorted(const Farm& farmToInsert) {
   Node* newNode = new Node(farmToInsert);

   const char* newName = farmToInsert.getName();
   Node* prev = nullptr;
   Node* curr = head;

   // Find first node whose name is >= newName
   while (curr != nullptr &&
          ciCompare(curr->data.getName(), newName) < 0) {
      prev = curr;
      curr = curr->next;
   }

   if (prev == nullptr) {
      // Insert at head
      newNode->next = head;
      head = newNode;
   } else {
      // Insert between prev and curr
      newNode->next = curr;
      prev->next = newNode;
   }

   farmCount = farmCount + 1;
}

// Remove node at index (0-based)
bool FarmList::removeAt(int indexToRemove) {
   bool removed = false;

   if (indexToRemove >= 0 && indexToRemove < farmCount) {
      Node* prev = nullptr;
      Node* curr = head;
      int index = 0;

      while (curr != nullptr && index < indexToRemove) {
         prev = curr;
         curr = curr->next;
         index = index + 1;
      }

      if (curr != nullptr) {
         if (prev == nullptr) {
            // Removing head
            head = curr->next;
         } else {
            prev->next = curr->next;
         }
         delete curr;
         farmCount = farmCount - 1;
         removed = true;
      }
   }

   return removed;
}

// Return pointer to Farm at index (or nullptr if out of range)
const Farm* FarmList::at(int index) const {
   const Farm* pointer = nullptr;

   if (index >= 0 && index < farmCount) {
      Node* curr = head;
      int currentIndex = 0;

      while (curr != nullptr && currentIndex < index) {
         curr = curr->next;
         currentIndex = currentIndex + 1;
      }

      if (curr != nullptr) {
         pointer = &(curr->data);
      }
   }

   return pointer;
}

// List all farms with their index (based on position in the linked list)
void FarmList::listAllSorted(ostream& out) const {
   out << "\nFarms by name:\n";

   Node* curr = head;
   int index = 0;

   while (curr != nullptr) {
      const Farm& farm = curr->data;

      out << "  [" << index << "] "
          << farm.getName() << " ("
          << farm.getLocation() << "), rating "
          << farm.getRating() << ", produce: ";

      int produceIndex = 0;
      while (produceIndex < farm.getProduceCount()) {
         int id = farm.getProduceArray()[produceIndex];
         out << produceNameFromId(id);
         if (produceIndex < farm.getProduceCount() - 1) {
            out << ", ";
         }
         produceIndex = produceIndex + 1;
      }
      out << '\n';

      curr = curr->next;
      index = index + 1;
   }

   out << '\n';
}

// List all farms in a specific city (exact, case-insensitive match)
void FarmList::listByCity(ostream& out, const char* city) const {
   out << "\nFarms in " << city << ":\n";

   Node* curr = head;
   while (curr != nullptr) {
      const Farm& farm = curr->data;

      if (ciCompare(farm.getLocation(), city) == 0) {
         out << "  - " << farm.getName()
             << " (rating " << farm.getRating() << ")\n";
      }

      curr = curr->next;
   }

   out << '\n';
}

// List all farms that grow the given produce id
void FarmList::listByProduce(ostream& out, int produceId) const {
   out << "\nFarms with " << produceNameFromId(produceId) << ":\n";

   Node* curr = head;
   while (curr != nullptr) {
      const Farm& farm = curr->data;

      if (farm.hasProduce(produceId)) {
         out << "  - " << farm.getName()
             << " (" << farm.getLocation() << ")\n";
      }

      curr = curr->next;
   }

   out << '\n';
}

// Load farms from file into a sorted linked list
bool FarmList::loadFromFile(const char* fileName) {
   bool loaded = false;
   ifstream in(fileName);

   if (in) {
      freeAll();

      char line[MAX_LINE] = {0};
      while (in.getline(line, MAX_LINE)) {
         Farm farm;
         if (farm.readFromLine(line)) {
            insertSorted(farm);
         }
      }

      loaded = true;
   }

   return loaded;
}

// Save farms to file in the specified format
bool FarmList::saveToFile(const char* fileName) const {
   bool saved = false;
   ofstream out(fileName);

   if (out) {
      Node* curr = head;
      while (curr != nullptr) {
         curr->data.writeToStream(out);
         curr = curr->next;
      }
      saved = true;
   }

   return saved;
}
