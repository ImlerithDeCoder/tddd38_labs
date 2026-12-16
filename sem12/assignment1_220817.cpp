#include <cassert> // assert
#include <utility> // std::move

template <typename T>
class Counted_Pointer {
public:

  Counted_Pointer() : block{ nullptr } { }

  template <typename... Pack>
  Counted_Pointer(Pack&& ...p) :
    block{ new Counted_Block{ T{std::forward<Pack>(p)...}, 1} } {}

  Counted_Pointer(Counted_Pointer const& other) { // copy constructor
    if (this == &other) { return; } // cant copy ourselvs
    this->block = other.block;
    if (other.block != nullptr) {
      block->count++;
    }
  }

  Counted_Pointer(Counted_Pointer& other) :
    Counted_Pointer{
      const_cast<Counted_Pointer const&>(other)
    } { } // other version of copy constructor

  Counted_Pointer(Counted_Pointer&& other) : block{ nullptr } { // move constructor
    std::swap(this->block, other.block);
  }

  Counted_Pointer& operator=(Counted_Pointer const& other) { // copy assignment
    this->block = other.block;
    if (block != nullptr) {
      block->count++;
    }
    return *this;
  }

  Counted_Pointer& operator=(Counted_Pointer&& other) { // move assignment
    std::swap(this->block, other.block);
    return *this;
  }

  ~Counted_Pointer() { // destructor
    if (block == nullptr) {
      return;
    }
    if (block->count == 1) {
      delete block;
      return;
    }
    block->count -= 1;
  }


  T& operator*() {
    return block->data;
  }

  T& operator*() const {
    return block->data;
  }

  T* operator->() const {
    return &block->data;
  }

  T* operator->() {
    return &block->data;
  }

  int count() const {
    if (block != nullptr) {
      return block->count;
    } else {
      return 0;
    }
  }


private:
  struct Counted_Block {
    T data;
    int count;
  };
  Counted_Block* block;

  
};


template <typename T, typename... pack>
Counted_Pointer<T> make_counted(pack&& ...p) {
  return Counted_Pointer<T>{ std::forward<pack>(p)... };
}


// Start of testcases (no modification should be needed beyond this point)

struct X { int a; int b; };

Counted_Pointer<int> test(Counted_Pointer<int> ptr)
{
    return ptr;
}

int main()
{
    // Create a counted_pointer to an X object
    auto ptr1 = make_counted<X>(3, 5);

    // Check that the data and count is correct
    assert(ptr1->a == 3);
    assert(ptr1->b == 5);
    assert(ptr1.count() == 1);
    {
	// Create a const copy and check that the count is increased
	// This will call the non-const overload of the copy constructor
        Counted_Pointer<X> const cpy1 = ptr1;
	assert(ptr1.count() == 2);
	assert(cpy1.count() == 2);

	// Check that the data is the same
	assert(cpy1->a == 3);
	assert(cpy1->b == 5);

	// Modify the original pointer...
	++ptr1->a;
	++ptr1->b;

	// ... and check that the change occurs in cpy1
	assert(cpy1->a == 4);
	assert(cpy1->b == 6);

	// Make another copy to check that both copy constructors works
	// This will call the const overload of the copy constructor
	{
	    auto cpy2 = cpy1;
	    assert(ptr1.count() == 3);
	    assert(cpy1.count() == 3);
	    assert(cpy2.count() == 3);
	}

	assert(ptr1.count() == 2);
    }

    // Create an empty pointer
    Counted_Pointer<X> other { };
    assert(other.count() == 0);

    // Test the move assignment
    other = std::move(ptr1);
    assert(ptr1.count() == 0);
    assert(other.count() == 1);

    assert(other->a == 4);
    assert(other->b == 6);

    {
	// Test the move constructor
	auto ptr2 = test(Counted_Pointer<int>{8});
	assert(ptr2.count() == 1);
	assert(*ptr2 == 8);
	
	// Try the const version as well
	Counted_Pointer<int> const ptr3 = ptr2;
	assert(ptr3.count() == 2);
	assert(*ptr3 == 8);
	
	*ptr2 = 1;
	assert(*ptr3 == 1);
    }
    
    // Check with the terminal command:
    // valgrind ./a.out
    // That no memory is leaked.
}
