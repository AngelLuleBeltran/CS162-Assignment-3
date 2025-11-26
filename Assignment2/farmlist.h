/******************************************************************************
# Author:           Angel Lule
# Assignment:       CS162 - Assignment 4 (Farms App)
# Date:             2025-11-03
# Description:      FarmList manages a linear linked list of Farm nodes.
#                   Provides sorted insertion by name, remove-by-index,
#                   searches, and file I/O.
#******************************************************************************/
#ifndef FARMLIST_H
#define FARMLIST_H

#include "farm.h"
#include <iostream>

using namespace std;

class FarmList {
public:

   FarmList();
   FarmList(const FarmList& other);
   FarmList& operator=(const FarmList& other);
   ~FarmList();

   // Size of the list
   int size() const;

   // Sorted insert by name
   void insertSorted(const Farm& farmToInsert);

   // Remove by index 
   bool removeAt(int indexToRemove);

   // Access by index (const)
   const Farm* at(int index) const;

   // Searches / reporting
   void listAllSorted(ostream& out) const;
   void listByCity(ostream& out, const char* city) const;
   void listByProduce(ostream& out, int produceId) const;

   // File IO
   bool loadFromFile(const char* fileName);
   bool saveToFile(const char* fileName) const;

private:
   // Node for the singly linked list
   struct Node {
      Farm data;
      Node* next;

      Node(const Farm& aFarm)
      : data(aFarm), next(nullptr) {
      }
   };

   Node* head;    // first node in the list (or nullptr if empty)
   int   farmCount;

   void freeAll();                 // delete all nodes
   void copyFrom(const FarmList& other); // deep copy from another list
};

#endif // FARMLIST_H
