#include "Vector.h"

template<typename T, int SIZE>
Vector<T, SIZE>::Vector() : capacity(0), value(T()){}

template<typename T, int SIZE>
Vector<T, SIZE>::Vector(int count, T value) : capacity(count*2) {
    tab = new T[count*2];
    for (int i = 0; i < count; ++i) {
        tab[i] = value;
    }
}

template<typename T, int SIZE>
Vector<T, SIZE>::~Vector(){
    delete [] tab;
}


//void push_back(const float& f); // adds an element at the end of the range, reallocate memory if needed

template<typename T, int SIZE>
void Vector<T, SIZE>::reserve(int new_cap){
    if(new_cap>=capacity){
        T* tmp = tab;
        tab = new T[new_cap];
        for (int i = 0;i<length;i++){
            tab[i]= tmp[i];
        }
        delete [] tmp;
        capacity = new_cap;
    }
}; // increase the capacity of the vector to a capacity greater or equal to new_cap

template<typename T, int SIZE>
void Vector<T, SIZE>::push_back(const T& t){
    if(length>=capacity){
        reserve(capacity*2);
    }
    tab[SIZE ]= t;
    SIZE ++;

}


template<typename T, int SIZE>
T& Vector<T, SIZE>::operator[](int index){
    if (index < SIZE){
        return tab[index];
    }
    else {
        throw std::range_error("index out of range");        
    }
} 

template<typename T, int SIZE>
const T& Vector<T, SIZE>::operator[](int index) const {
    if (index < SIZE){
        return tab[index];
    }
    else {
        throw std::range_error("index out of range");        
    }
}

template<typename T, int SIZE>
Vector<T, SIZE>::Vector(const Vector& other){
    capacity = other.capacity;
    SIZE = other.SIZE;
    tab = other.tab;

} // create a new vector by copying entries from the other vector

template<typename T, int SIZE>
Vector<T, SIZE>& Vector<T, SIZE>::operator=(const Vector& other){
    reserve(other.capacity);
    SIZE = other.SIZE;
    return *this;
}
// replace content of a vector by entries of another vector. 
//It return a reference to the modified vector, typically *this, 
//in order to allow chaining of operators tabA = tabB = tabC; 
		

