#include "LinkedList.h"

template <class T>
void display(const T& container) {
    for (auto iter = container.begin(); iter!=container.end(); ++iter) {
        std::cout << *iter << ", " ;
    }
}

int main(){
    return 0;
}