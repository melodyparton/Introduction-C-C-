#pragma once
#include <iostream>
#include <cassert>
template<typename T, int SIZE>
class Span {    
    
    public:
        Span();
        ~Span();
        T& operator[](std::size_t i) { assert(i < SIZE && i >= 0);
            return data_[i];  }
        const T& operator[](std::size_t i) const { 
            assert(i < SIZE && i >= 0);
            return data_[i]; }

    private:

        T* data_;   // pointe vers le tableau de quelqu'un d'autre                                                                                                                                             
        int SIZE; // taille du tableau de quelqu'un d'autre
        int size() const { return SIZE; }
        bool is_empty() const { return SIZE == 0; }

   };