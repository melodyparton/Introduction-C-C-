#include <cassert>

template<typename T, int SIZE>
class Array 
    {
    public:
        using TType = T;
        unsigned int size() const { return SIZE; }
        const T& operator[](unsigned int i)const
        {
        assert(i<SIZE);
        return m_array[i];
        }
        T& operator[] (unsigned int i)
        {
        assert(i<SIZE);
        return m_array[i];
        }
    private:
        T m_array[SIZE];
};


template<class TArray, typename TValue>
void swap(const TArray &tab, int i, int j) {

    assert (i >= 0 && i < tab.size());
    assert (j >= 0 && j < tab.size());

    TValue tmp = tab[i];
    tab[i] = tab[j];
    tab[j] = tmp;

}


int main() {
    return 0;
}