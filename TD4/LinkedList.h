#pragma once
#include <iostream>
#include "Node.h"


class LinkedList {
    public : 
        LinkedList(); // default constructor (initializing an empty vector)
        ~LinkedList(); // destructor 

        int size() const; // return number of elements
        void push_front(const MyPair& f); // adds an element at the end of the range, reallocate memory if needed
        void push_back(const MyPair& f); // adds an element at the end of the range, reallocate memory if needed
        const MyPair& front(); // return the first element of the linked list, if not empty otherwise undefined behavior
        const Node* headNode(); // return a pointer to the first node of the list to allow iteration over the list, return a null pointer if the list is empty
        LinkedList(const LinkedList& other); // create a new linkedlist by copying entries from the other linkedlist, this is the method called when doing :
		LinkedList& operator=(const LinkedList& other);

    private : 

        int length;
        Node * first;

        

};
