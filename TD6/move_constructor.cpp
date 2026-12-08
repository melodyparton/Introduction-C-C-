#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>
#include <utility>

#define OUR_VECTOR_CAN_MOVE

class Vector
{
public:
    Vector(int size, float value);
    Vector() : data_(new float[capacity_]) {}
    ~Vector() { 
       delete[](data_); 
    }

    Vector(const Vector& other);
    auto operator=(const Vector& other) -> Vector&;

#ifdef OUR_VECTOR_CAN_MOVE
    Vector(Vector&& other) noexcept;
    auto operator=(Vector&& other) noexcept -> Vector&;
#endif

    [[nodiscard]]
    auto size() const -> int { return size_; }

    auto operator[](const int index) -> float&  { return data_[index]; }
    auto operator[](const int index) const -> const float&  { return data_[index]; }

    void push_back(float f);

    void reserve(int new_cap);

private:
    int size_ = 0;
    int capacity_ = 16;
    float* data_ = nullptr;
};


Vector::Vector(int size, float value)
   : size_(size), capacity_(size), data_(new float[capacity_])
{
    for (int i=0; i<size_; ++i) {
        this->data_[i] = value;
    }
}

Vector::Vector(const Vector& other) {
    this->capacity_ = other.capacity_;
    this->size_ = other.size_;
    this-> data_ = new float[capacity_];
    if (other.data_!=nullptr) {
        for (int i=0; i<size_; ++i) {
            this->data_[i] = other.data_[i];
        }
    }
}

auto Vector::operator=(const Vector& other) -> Vector& {
    if (this != &other) {
        // beware of self assignment !
        this->capacity_ = other.capacity_;
        this->size_ = other.size_;
        if (this->data_!=nullptr) delete[](this->data_); //do not forget to free previous memory !
        this->data_ = new float[capacity_];
        if (other.data_!=nullptr) {
            for (int i=0; i<size_; ++i) {
                this->data_[i] = other.data_[i];
            }
        }
    }
    return *this;
}

#ifdef OUR_VECTOR_CAN_MOVE
Vector::Vector(Vector&& other) noexcept
: capacity_(std::exchange(other.capacity_, 0)),
  size_(std::exchange(other.size_, 0)),
  data_(std::exchange(other.data_, nullptr))
{}
auto Vector::operator=(Vector&& other) noexcept -> Vector&
{
    if (this != &other) {
        delete[] data_;
        capacity_ = std::exchange(other.capacity_, 0);
        size_ = std::exchange(other.size_, 0);
        data_ = std::exchange(other.data_, nullptr);
    }
    return *this;
}
#endif

void Vector::push_back(float f) {
    if (capacity_==size_) {
        reserve(2*capacity_);
    }
    data_[++size_] = f;
}

void Vector::reserve(int new_cap) {
    if (new_cap>capacity_) {
        float* new_ptr = new float[capacity_];
        for (int i=0; i<size_; ++i) {
            new_ptr[i] = this->data_[i];
        }
        delete[](this->data_); //do not forget to free previous memory !
        data_ = new_ptr;
    }
}

Vector genVecOur(std::size_t size)
{
    Vector v(size, 42.0F);
    return v;
}

std::vector<float> genVecStd(std::size_t size)
{
    std::vector<float> v(size, 42.0F);
    return v;
}
 
int main()
{
    std::cout << std::fixed << std::setprecision(9) << std::left;

    Vector vec_our;
    std::vector<float> vec_std;
    float res = 0.0F;

    for (auto size{1ul}; size < 1000000000ul; size *= 100)
    {
        const auto start_our = std::chrono::high_resolution_clock::now();
        vec_our = genVecOur(size);
        const auto end_our = std::chrono::high_resolution_clock::now();
        res += vec_our[vec_our.size()-1];
        const std::chrono::duration<double> diff_our = end_our - start_our;
        std::cout << "Time to get a Vector of " << std::setw(9)
                  << size << " ints :      " << diff_our << '\n';
 
        const auto start_std = std::chrono::high_resolution_clock::now();
        vec_std = genVecStd(size);
        const auto end_std = std::chrono::high_resolution_clock::now();
        const std::chrono::duration<double> diff_std = end_std - start_std;
        res += vec_std.back();

        std::cout << "Time to get a std::vector of " << std::setw(9)
                  << size << " ints : " << diff_std << '\n';
    }
    std::cout << res;
 
}



