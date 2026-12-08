#include "LinkedList.h"

template<typename T>
LinkedList<T>::LinkedList() : first(nullptr) {}

template<typename T>
void LinkedList<T>::push_front(const T& f) {
    Node<T>* n = new Node<T>();
    n->val = f;
    n->next = first;     
    first = n;           
    ++length;
}

template<typename T>
void LinkedList<T>::push_back(const T& f){
    
    Node<T> * new_element = new Node<T>();
    new_element->val = f;
    new_element->next = nullptr;
    if (first==nullptr){    
        first = new_element;
    }
    else {
        Node<T>* current = first;
        while(current->next!=nullptr){
            current = current -> next;
        }
        current->next = new_element;
    }
    ++length;

}  

template<typename T>
const T& LinkedList<T>::front(){
    if (first==nullptr){
        throw std::range_error("liste vide");
    }
    else {
        return first->val;
    }
} // return the first element of the linked list, if not empty otherwise undefined behavior


template<typename T>
const Node<T>* LinkedList<T>::headNode(){
    return first;
} // return a pointer to the first node of the list to allow iteration over the list, return a null pointer if the list is empty


template<typename T>
LinkedList<T>::LinkedList(const LinkedList& other) : first(nullptr) {
    for (const Node<T>* p = other.first; p != nullptr; p = p->next) {
        push_back(p->val);
    }
}// create a new linkedlist by copying entries from the other linkedlist

template<typename T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList& other){
    length = other.length;
    first = other.first;
}


int main(){
    return 0;
}