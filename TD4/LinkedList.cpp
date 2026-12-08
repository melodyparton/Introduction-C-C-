#include "LinkedList.h"

LinkedList::LinkedList() : length(0), first(nullptr) {}


int LinkedList::size() const{
    return length;
};

void LinkedList::push_front(const MyPair& f) {
    Node* n = new Node();
    n->val = f;
    n->next = first;     
    first = n;           
    ++length;
}

void LinkedList::push_back(const MyPair& f){
    
    Node * new_element = new Node();
    new_element->val = f;
    new_element->next = nullptr;
    if (first==nullptr){    
        first = new_element;
    }
    else {
        Node* current = first;
        while(current->next!=nullptr){
            current = current -> next;
        }
        current->next = new_element;
    }
    ++length;

}  


const MyPair& LinkedList::front(){
    if (first==nullptr){
        throw std::range_error("liste vide");
    }
    else {
        return first->val;
    }
} // return the first element of the linked list, if not empty otherwise undefined behavior



const Node* LinkedList::headNode(){
    return first;
} // return a pointer to the first node of the list to allow iteration over the list, return a null pointer if the list is empty


LinkedList::LinkedList(const LinkedList& other) : length(0), first(nullptr) {
    for (const Node* p = other.first; p != nullptr; p = p->next) {
        push_back(p->val);
    }
}// create a new linkedlist by copying entries from the other linkedlist

LinkedList& LinkedList::operator=(const LinkedList& other){
    length = other.length;
    first = other.first;
}
