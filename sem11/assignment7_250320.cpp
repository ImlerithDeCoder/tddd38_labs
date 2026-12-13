#include <cassert>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>
#include <algorithm>

struct Variable_Error : public std::runtime_error
{ using std::runtime_error::runtime_error; };

// Implement Variable here
class Variable {
private:
  using Number = double;
  using Text = std::string;
  using List = std::vector<Variable>;

public:
  // copy constructors
  Variable(Number const& val) : value{ val } {}
  Variable(Text const& val) : value{ val } {}
  Variable(List const& val) : value{ val } {}

  // assignment operators
  Variable& operator=(Number const& val) {
    value = val;
    return *this;
  }

  Variable& operator=(Text const& val) {
    value = val;
    return *this;
  }

  Variable& operator=(List const& val) {
    value = val;
    return *this;
  }

  Variable operator+(Variable const& other) {
    if (value.index() != other.value.index()) {
      throw Variable_Error("ogabo");

    } else if (std::holds_alternative<Number>(value) && std::holds_alternative<Number>(other.value)) {
      return Variable{ std::get<Number>(value) + std::get<Number>(other.value) };

    } else if (std::holds_alternative<Text>(value) && std::holds_alternative<Text>(other.value)) {
      return Variable{ std::get<Text>(value) + std::get<Text>(other.value) };

    } else { // else its the List
      List varList = List{};
      auto adder = [&varList](Variable const& v) { varList.push_back(v); };

      List const l1 = std::get<List>(value);
      List const l2 = std::get<List>(other.value);

      std::for_each(std::begin(l1), std::end(l1), adder);
      std::for_each(std::begin(l2), std::end(l2), adder);
      return Variable{ varList };
    }
  }

  Variable operator-(Variable const& other) {
    if (std::holds_alternative<Number>(value) && std::holds_alternative<Number>(other.value)) {
      return Variable{ std::get<Number>(value) - std::get<Number>(other.value) };
    }
    throw Variable_Error("ogabo, kan endast gö detta om båda är siffror");
  }

  size_t size() {
    if (std::holds_alternative<Text>(value)) {
      return std::get<Text>(value).size();

    } else if (std::holds_alternative<List>(value)) {
      return std::get<List>(value).size();
    }
    throw Variable_Error("type does not have size");
  }

  void print(std::ostream& os) {
    if (std::holds_alternative<Number>(value)) {
      os << std::get<Number>(value);
      return;

    } else if (std::holds_alternative<Text>(value)) {
      os << "\"";
      os << std::get<Text>(value);
      os << "\"";
      return;

    } else { // we have our selvs a list ladies and gentlemen

      os << "[";
      auto list = std::get<List>(value);
      auto ogabo = [&os](Variable& v) { os << " "; v.print(os); };

      std::for_each(std::begin(list), std::end(list), ogabo);
      os << " ]";
    }
  }


private:
  std::variant<Number, Text, List> value;


};





int main()
{
    Variable v1 { 3.0 };
    Variable v2 { 5.0 };

    {
        std::ostringstream oss { };
        (v1 + v2).print(oss);

        assert( oss.str() == "8" );
    }
    
    
    // ensure that v1.size() throws a Variable_Error exception
    try { v1.size(); assert(false); }
    catch (Variable_Error& error) { }
    catch (...) { assert(false); }

    {
        std::ostringstream oss { };
        (v2 - v1).print(oss);

        assert( oss.str() == "2" );
    }

    v2 = "my text";
    assert( v2.size() == 7 );

    // ensure that variables of different types throws a Variable_Error exception
    try { (v1 + v2); assert(false); }
    catch (Variable_Error& error) { }
    catch (...) { assert(false); }

    // operator- should not work for anyting but numbers
    try { (v2 - v2); assert(false); }
    catch (Variable_Error& error) { }
    catch (...) { assert(false); }

    Variable v3 { { v1, v2 } };
    assert( v3.size() == 2 );

    {
        std::ostringstream oss { };
        v3.print(oss);
        assert( oss.str() == "[ 3 \"my text\" ]" );
    }

    v1 = { v1, v2, v3 };
    assert( v1.size() == 3 );

    {
        std::ostringstream oss { };
        v1.print(oss);

        assert( oss.str() == "[ 3 \"my text\" [ 3 \"my text\" ] ]" );
    }
}
