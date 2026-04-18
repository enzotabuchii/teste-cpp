#include <iostream>
#include <stdexcept>

template <typename T>
class MyVector {
private:
    T* data;          // ponteiro para os dados
    size_t size_;     // quantidade de elementos
    size_t capacity_; // capacidade alocada

    void resize(size_t new_capacity) {
        T* new_data = new T[new_capacity];

        for (size_t i = 0; i < size_; i++) {
            new_data[i] = data[i]; // cópia
        }

        delete[] data;
        data = new_data;
        capacity_ = new_capacity;
    }

public:
    // Construtor padrão
    MyVector() : data(nullptr), size_(0), capacity_(0) {}

    // Destrutor
    ~MyVector() {
        delete[] data;
    }

    // Construtor de cópia (Regra dos 3)
    MyVector(const MyVector& other) {
        size_ = other.size_;
        capacity_ = other.capacity_;
        data = new T[capacity_];

        for (size_t i = 0; i < size_; i++) {
            data[i] = other.data[i];
        }
    }

    // Operador de atribuição
    MyVector& operator=(const MyVector& other) {
        if (this == &other) return *this;

        delete[] data;

        size_ = other.size_;
        capacity_ = other.capacity_;
        data = new T[capacity_];

        for (size_t i = 0; i < size_; i++) {
            data[i] = other.data[i];
        }

        return *this;
    }

    // Adicionar elemento
    void push_back(const T& value) {
        if (size_ == capacity_) {
            size_t new_capacity = (capacity_ == 0) ? 1 : capacity_ * 2;
            resize(new_capacity);
        }

        data[size_] = value;
        size_++;
    }

    // Remover último elemento
    void pop_back() {
        if (size_ == 0) {
            throw std::out_of_range("Vector vazio");
        }

        size_--;
    }

    // Acesso com verificação
    T& at(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index fora do limite");
        }
        return data[index];
    }

    // Acesso sem verificação (como operator[])
    T& operator[](size_t index) {
        return data[index];
    }

    size_t size() const {
        return size_;
    }

    size_t capacity() const {
        return capacity_;
    }
};