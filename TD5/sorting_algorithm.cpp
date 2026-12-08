#include "Span.h"

struct FunctorDecreasing {
    bool operator() (int a, int b) {
        return a>b;
    }
};


template<typename T, int SIZE>
void sort_algo(Span<T, SIZE> span, FunctorDecreasing comparator) {
    for (int i = 0; i < span.size(); ++i) {
        for (int j = 0; j < span.size() - 1; ++j) {
            if (comparator(span[j], span[j + 1])) {
                swap(span[j], span[j + 1]);
            }
        }
    }
}



int main(){
    return 0;
}
