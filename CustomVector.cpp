#include<iostream>
#include<utility>
#include<stdexcept>

template <typename T>
class CustomVector {
private:
    T* _data;
    size_t _capacity;
    size_t _size;

    void reallocate(size_t newCapacity)
    {
        T* newData = new T[newCapacity];
        for (size_t i = 0;i < _size;++ i)
        {
            newData[i] = std::move(_data[i]);
        }
        delete[] _data;
        _capacity = newCapacity;
        _data = newData;
    }

public:
    CustomVector(size_t capacity = 1) : _capacity(capacity), _size(0), _data(new T[capacity]) 
    { 
        
    }

    ~CustomVector()
    {
        delete[] _data;
    }

    T& operator[](size_t index)
    {
        if (index >= _size) {
            throw std::out_of_range("Index out of range");
        }
        return _data[index];
    }

    CustomVector<T>& operator=(const CustomVector<T>& other)
    {
        if(this != &other)
        {
            delete[] _data;
            _capacity = other._capacity;
            _size = other._size;
            _data = new T[_capacity];
            for(size_t i = 0;i < _size;++ i)
            {
                _data[i] = other._data[i];
            }
        }
        return *this;
    }

    void push_back(const T& data)
    {
        if(_size == _capacity)
        {
            if(_capacity == 0) reallocate(1);
            else reallocate(_capacity * 2);
        }
        _data[_size] = data;
        _size ++;
    }

    void pop_back()
    {
        if(_size > 0)
        {
            _size --;
        }
    }

    size_t size() const
    {
        return _size;
    }

    size_t capacity() const
    {
        return _capacity;
    }
 
    bool empty() const
    {
        return _size == 0;
    }
};

int main() {
    CustomVector<int> test;
    test.push_back(1);
    test.push_back(2);
    test.push_back(3);
    for(int i = 0;i < test.size();++ i) std::cout<<test[i]<<'\n';
    return 0;             
}