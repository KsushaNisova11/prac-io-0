#include <iostream>
#include <stdexcept>

template <typename T>
class MultiSet {
    public:
    MultiSet();/////////
    MultiSet(const MultiSet<T> &, int new_cap = -1);//////
    MultiSet<T> & operator=(const MultiSet<T> &);/////
    ~MultiSet();////////
    void clear();////
    int sizear() const;////
    T& operator[](int i);/////
    const T& operator[](int i) const;/////
    void add(const T &t);
    T del (int index);
    private:
    int cap;
    int size;
    T* arr;
};
template <typename T>
MultiSet<T>::MultiSet() {
    arr = nullptr;
    cap = 0;
    size = 0;
}
template <typename T>
MultiSet<T>::MultiSet(const MultiSet<T> &obj, int new_cap) {
    size = obj.size;
    if (new_cap >= 0 && new_cap >= obj.size) {
        cap = new_cap;
    } else {
        cap = obj.cap;
    }
    arr = new T[cap];
    for (int i = 0; i < obj.size; ++i) {
        arr[i] = obj.arr[i];
    }
}
template <typename T>
MultiSet<T>& MultiSet<T>::operator=(const MultiSet<T> & obj) {
    if (&obj == this) {
        return *this;
    }
    delete []arr;
    size = obj.size;
    cap = obj.cap;
    arr = new T[cap];
    for (int i = 0; i < size; ++i) {
        arr[i] = obj.arr[i];
    }
    return *this;
}
template <typename T>
MultiSet<T>::~MultiSet() {
    delete []arr;
}
template <typename T>
void MultiSet<T>::clear() {
    size = 0;
}
template <typename T>
int MultiSet<T>::sizear() const{
    return size;
}
template <typename T>
T& MultiSet<T>::operator[](int i) {
    if (i < 0 || i >= size) {
        throw std::out_of_range("ну йоу");
    }
    return arr[i];
}
template <typename T>
const T& MultiSet<T>::operator[](int i) const {
    if (i < 0 || i >= size) {
        throw std::out_of_range("ну йоу");
    }
    return arr[i];
}
template <typename T>
void MultiSet<T>::add(const T &t) {
    if (size == cap) {
        cap == 0 ? cap = 4096 : cap *= 2;
        T* arrn = new T[cap];
        for (int i = 0; i < size; ++i) {
            arrn[i] = arr[i];
        }
        delete []arr;
        arr = arrn;
    }
    arr[size++] = t;
}
template <typename T>
T MultiSet<T>::del(int index) {
    T myelem = (*this)[index];
    arr[index] = arr[size - 1];
    size -= 1;
    return myelem;
}

int main(){
    MultiSet<int> obj;

    std::cout << "size: " << obj.sizear() << '\n';

    obj.add(0);
    obj.add(1);
    obj.add(2);
    obj.add(3);

    std::cout << "size: " << obj.sizear() << '\n';

    obj.del(1);

    std::cout << "size: " << obj.sizear() << '\n';

    std::cout << obj[0] << '\n';
    std::cout << obj[1] << '\n';
    std::cout << obj[2] << '\n';
    std::cout << obj[3] << '\n';
    std::cout << obj[4] << '\n';

    return 0;
}