#include <cstring>
#include <iostream>
#include <utility>
#include <vector>

class MyString {
  char *data;

public:
  MyString(const char *s) {
    data = new char[std::strlen(s) + 1];
    std::strcpy(data, s);
  }

  MyString(const MyString &other) {
    std::cout << "Copied\n";
    if (other.data) { // other may be moved-from
      data = new char[std::strlen(other.data) + 1];
      std::strcpy(data, other.data);
    } else {
      data = nullptr;
    }
  }

  MyString(MyString &&other) noexcept {
    std::cout << "Moved\n";
    data = other.data;
    other.data = nullptr;
  }

  MyString &operator=(const MyString &other) {
    std::cout << "Copy assignment used\n";
    if (this == &other) {
      return *this;
    }
    char *newData = nullptr;
    if (other.data) {
      newData = new char[std::strlen(other.data) + 1]; // allocate first
      std::strcpy(newData, other.data);
    }
    delete[] data; // then free the old one
    data = newData;
    return *this;
  }

  MyString &operator=(MyString &&other) noexcept {
    std::cout << "Move assignment used\n";
    if (this == &other) {
      return *this;
    }
    delete[] data;
    data = other.data;
    other.data = nullptr;
    return *this;
  }

  ~MyString() { delete[] data; }
};

int main() {
  MyString a("hello");
  MyString b("");

  b = a;

  std::vector<MyString> v;
  v.push_back(MyString("hello"));
  v.push_back(a);
}
