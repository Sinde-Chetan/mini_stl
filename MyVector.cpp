#include <cstddef>
#include <iostream>
#include <string>
#include <utility>

template <typename T> class MyVector {
  T *element;
  std::size_t size_;
  std::size_t capacity_;

public:
  MyVector(std::size_t size = 0, const T &value = T{})
      : element{new T[size]}, size_{size}, capacity_{size} {
    for (std::size_t i = 0; i < size; i++)
      element[i] = value;
  }

  // copy constructor
  MyVector(const MyVector &other)
      : element{new T[other.capacity_]}, size_{other.size_},
        capacity_{other.capacity_} {
    for (std::size_t i = 0; i < size_; i++)
      element[i] = other.element[i];
  }

  // move constructor
  MyVector(MyVector &&other) noexcept
      : element{other.element}, size_{other.size_}, capacity_{other.capacity_} {
    other.element = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  ~MyVector() { delete[] element; }

  MyVector &operator=(const MyVector &other) {
    if (this == &other)
      return *this;
    T *newData = new T[other.capacity_]; // allocate first
    for (std::size_t i = 0; i < other.size_; i++)
      newData[i] = other.element[i];
    delete[] element; // then free old
    element = newData;
    size_ = other.size_;
    capacity_ = other.capacity_;
    return *this;
  }

  MyVector &operator=(MyVector &&other) noexcept {
    if (this == &other)
      return *this;
    delete[] element;
    element = other.element;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.element = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
    return *this;
  }

  std::size_t size() const { return size_; }
  std::size_t capacity() const { return capacity_; }

  // copy first, so push_back(v[0]) is safe even when we reallocate
  void push_back(const T &value) {
    T copy = value;
    push_back(std::move(copy));
  }

  void push_back(T &&value) {
    if (size_ == capacity_) {
      std::size_t newCap = (capacity_ == 0) ? 1 : capacity_ * 2;
      T *newData = new T[newCap];
      for (std::size_t i = 0; i < size_; i++)
        newData[i] = std::move(element[i]);
      delete[] element;
      element = newData;
      capacity_ = newCap;
    }
    element[size_] = std::move(value);
    size_++;
  }

  T &operator[](std::size_t i) { return element[i]; }
  const T &operator[](std::size_t i) const { return element[i]; }
};

int main() {
  // 1. push_back and growth: capacity goes 0 -> 1 -> 2 -> 4 -> 8
  MyVector<int> a;
  std::cout << "empty: size=" << a.size() << " cap=" << a.capacity() << "\n";
  for (int i = 1; i <= 5; i++) {
    a.push_back(i * 10);
    std::cout << "push " << i * 10 << ": size=" << a.size()
              << " cap=" << a.capacity() << "\n";
  }

  // 2. operator[] (read and write)
  a[0] = 99;
  std::cout << "a[0]=" << a[0] << " a[4]=" << a[4] << "\n";

  // 3. copy constructor: b must be independent of a
  MyVector<int> b = a;
  b[0] = -1;
  std::cout << "after copy ctor: a[0]=" << a[0] << " b[0]=" << b[0] << "\n";

  // 4. copy assignment: also independent
  MyVector<int> c;
  c = a;
  c.push_back(777);
  std::cout << "after copy assign: a.size=" << a.size()
            << " c.size=" << c.size() << "\n";

  // 5. self-assignment must not break anything
  c = c;
  std::cout << "after c = c: c.size=" << c.size() << " c[5]=" << c[5] << "\n";

  // 6. move constructor: source becomes empty
  MyVector<int> d = std::move(b);
  std::cout << "after move ctor: d.size=" << d.size() << " b.size=" << b.size()
            << "\n";

  // 7. move assignment: source becomes empty
  MyVector<int> e;
  e = std::move(c);
  std::cout << "after move assign: e.size=" << e.size()
            << " c.size=" << c.size() << "\n";

  // 8. a moved-from vector is still usable
  b.push_back(5);
  std::cout << "moved-from b reused: size=" << b.size() << " b[0]=" << b[0]
            << "\n";

  // 9. aliasing: push own element when the vector is full
  MyVector<std::string> s;
  s.push_back("x");
  s.push_back("y");  // size=2 cap=2 -> full
  s.push_back(s[0]); // must reallocate and still copy "x" correctly
  std::cout << "aliasing: size=" << s.size() << " s[2]=" << s[2] << "\n";

  // 10. a vector of vectors (exercises move on growth)
  MyVector<MyVector<int>> grid;
  for (int i = 0; i < 3; i++) {
    MyVector<int> row;
    for (int j = 0; j <= i; j++)
      row.push_back(i * 10 + j);
    grid.push_back(std::move(row));
  }
  std::cout << "grid sizes: " << grid[0].size() << " " << grid[1].size() << " "
            << grid[2].size() << " grid[2][2]=" << grid[2][2] << "\n";
}
