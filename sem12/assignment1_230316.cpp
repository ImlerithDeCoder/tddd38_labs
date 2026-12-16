#include <string>
#include <cassert>
#include <iostream>

// Implement Shared_Pointer here
template <class T>
class Shared_Pointer {
public:

  Shared_Pointer() = default;

  template <class... pack>
  Shared_Pointer(pack&& ...p) // default constructor
    : ptr{ new T( std::forward<pack>(p)... ) }, counter{ new int{ 1 } } {}

  Shared_Pointer(Shared_Pointer const& other) // copy constructor
    : ptr{ other.ptr }, counter{ other.counter } {
     // now they should point to the same numer, right?
    if (counter != nullptr) {
      (*counter)++;
    }
  }

  Shared_Pointer(Shared_Pointer& other)
    : Shared_Pointer{ const_cast<Shared_Pointer const&>(other) }
  {}

  Shared_Pointer& operator=(Shared_Pointer const& other) { // copy assignment
    auto tmp = Shared_Pointer{ other };
    std::swap(this->ptr, tmp.ptr);
    std::swap(this->counter, tmp.counter);
    return *this;
  }

  Shared_Pointer(Shared_Pointer&& other) : ptr{ other.ptr }, counter{ other.counter }{ // move constructor
    other.ptr = nullptr;
    other.counter = nullptr;
  }

  Shared_Pointer& operator=(Shared_Pointer&& other) { // move assignment
    auto tmp{ Shared_Pointer(std::move(other)) }; // för att undvika att other får o initierat bös på sig, eller om den skulle tilldela sig själv
    std::swap(this->ptr, tmp.ptr);
    std::swap(this->counter, tmp.counter);
    return *this;
  }

  ~Shared_Pointer() {
    if (ptr == nullptr) {
      return;

    } else if (*counter == 1){
      delete ptr;
      delete counter;
      return;
    }
    *counter -= 1;
  }

  T& operator*() const {
    return *ptr;
  }

  T* operator->() const {
    return ptr;
  }

  int count() const {
    if (counter != nullptr ) {
      return *counter;
    }
    return 0;
  }



private:

  T* ptr{ nullptr };
  int* counter{ nullptr };
};

template <class T, class... pack>
Shared_Pointer<T> make_shared(pack&& ...p) {
  return Shared_Pointer<T>( std::forward<pack>(p)... );
}


int main()
{
    // Check that the behaviour of default initialized shared pointers is correct
    Shared_Pointer<int> ptr0;
    assert( ptr0.count() == 0 );

    // General functionality test
    {
        auto ptr1 = make_shared<std::string>(3, ' ');

        // Check that operator* works
        assert( *ptr1 == "   " );

        // Check that we have one reference to this object
        assert( ptr1.count() == 1 );

        // Check that operator-> works
        assert( ptr1->size() == 3 );

        // Temporarily add one more reference
        {
            // Testing copy constructor
      
            auto ptr2 = ptr1;
            assert( ptr2.count() == 2 );

            // Modify the underlying data
            *ptr2 = std::string(4, '+');
        }

        // The underlying data should have changed
        assert( *ptr1 == "++++" );
        assert( ptr1.count() == 1 );
    }

    // Test assignments
    {
        Shared_Pointer<int> ptr3 { make_shared<int>(5) };
        assert( *ptr3 == 5 );
        assert( ptr3.count() == 1 );

        // Test copy assignment
        Shared_Pointer<int> ptr4;
        ptr4 = ptr3;

        assert( ptr3.count() == ptr4.count() );
        assert( ptr3.count() == 2 );
        assert( *ptr3 == *ptr4 );

        Shared_Pointer<int> ptr5 { make_shared<int>(6) };

        // Test move assignment
        ptr5 = std::move(ptr4);

        assert( ptr5.count() == ptr3.count() );
        assert( ptr5.count() == 2 );
    }

    // Test that const works properly
    Shared_Pointer<std::string> const ptr6 { make_shared<std::string>("abc") };
    assert( *ptr6 == "abc" );
    assert( ptr6->size() == 3 );
    assert( ptr6.count() == 1 );
}
