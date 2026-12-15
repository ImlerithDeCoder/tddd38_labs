#include <cassert>
#include <iostream>
#include <list>
#include <string>
#include <vector>


template <typename Container, typename Val>
auto prepend(Container& obj, Val&& v) -> decltype(obj.push_front(v)){
  obj.push_front(std::forward<Val>(v));
}

template <typename Container, typename Val>
auto prepend(Container& obj, Val&& v) -> decltype(v + obj) {
  obj = std::forward<Val>(v) + obj;
}

template <typename Container, typename Val>
auto prepend(Container& obj, Val&& v) -> decltype(std::declval<void>(obj.insert(std::begin(obj), v))) {
  obj.insert(std::begin(obj), std::forward<Val>(v));
  return;
}







int main()
{
    std::vector<int> v { 1, 2, 3 };

    assert(v.front() == 1);
    prepend(v, 0);
    assert(v.front() == 0);
    
    std::list<float> d { 1.2f, 3.45f, 67.8f, 9.0f };

    assert(d.front() == 1.2f);
    prepend(d, 0);
    assert(d.front() == 0.0f);

    std::string s { "ello world!" };

    assert(s.front() == 'e');
    prepend(s, 'H');
    assert(s.front() == 'H');
}
