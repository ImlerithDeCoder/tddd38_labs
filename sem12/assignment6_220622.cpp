#include <cassert>
#include <iostream>
#include <list>
#include <string>
#include <vector>


template <typename Container, typename Val>
auto prepend_helper(Container& obj, Val&& v, int, int)
-> decltype(obj.push_front(v), std::declval<void>()){
  obj.push_front(std::forward<Val>(v));
}

template <typename Container, typename Val>
auto prepend_helper(Container& obj, Val&& v, int, float)
-> decltype(v + obj, std::declval<void>())
{
  obj = std::forward<Val>(v) + obj;
}

template <typename Container, typename Val>
auto prepend_helper(Container& obj, Val&& v, float, float)
  -> decltype(obj.insert(std::begin(obj), v), std::declval<void>())
{
  obj.insert(std::begin(obj), std::forward<Val>(v));
}

template <typename Container, typename Val>
auto prepend(Container& obj, Val&& v) {
  prepend_helper(obj, std::forward<Val>(v), 0, 0);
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
