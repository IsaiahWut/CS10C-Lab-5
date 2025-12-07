#include <iostream>
#include "Heap.h"

using namespace std;

Heap::Heap()
  : numItems(0)
{
}

// Destructor
Heap::~Heap(){
  for(int i = 0; i < numItems; i++){
    delete heap[i];
  }
}

// check for overflow
// add the job to the array, and then percolate up to restore the heap property
void Heap::enqueue(PrintJob* job) {
  //if(numItems == MAX_HEAP_SIZE) throw std::runtime_error("Overflow error");
  if(numItems != MAX_HEAP_SIZE){
    heap[numItems] = job;
    percolateUp(numItems);
    numItems++;
  }
}

// We swap the last item with the root (0)
// then percolate the value down until the heap is restored
void Heap::dequeue() {
  //if(numItems == 0) throw std::runtime_error("Underflow error");
  if(numItems != 0){
    heap[0] = heap[numItems - 1];
    numItems--;
    percolateDown(0);
  }
}

PrintJob* Heap::highest() {
  // if list is empty return nullptr, if not then return the root
  if(numItems == 0) return nullptr;
  return heap[0];
}

void Heap::print() const {
  if(numItems == 0){
    cout << "Heap is empty" << endl;
  }
  else{
    // the root is the highest priority 
    PrintJob* maxValue = heap[0];
    cout << "Priority: " << maxValue->getPriority() << ", Job Number: " << maxValue->getJobNumber() << ", Number of Pages: " << maxValue->getPages() << endl;
  }
}

void Heap::percolateUp(int i){
  while(i > 0){
    int parent = (i - 1)/2;
    // compare the priorities and see which is bigger
    if(heap[i]->getPriority() <= heap[parent]->getPriority()) return;
    std::swap(heap[i], heap[parent]);
    i = parent;
  }
}

void Heap::percolateDown(int i){
  // initializing variables that will be used later
  int value;
  int maxValue;
  int maxIndex;
  int j;

  // the formula to derive the child
  int childIndex = 2 * i + 1;
  value = heap[i]->getJobNumber();

  while(childIndex < numItems){
    // find the max val between the two children
    maxValue = value;
    maxIndex = -1;
    for(j = 0; j < 2 && j + childIndex < numItems; j++){
      if(heap[j + childIndex]->getJobNumber() > maxValue){
        maxValue = heap[j + childIndex]->getJobNumber();
        maxIndex = j + childIndex;
      }
    }
    if(maxValue == value) return;
    // swap the two PrintJobs
    std::swap(heap[i], heap[maxIndex]);
    i = maxIndex;
    childIndex = 2 * i + 1;
  }
}

