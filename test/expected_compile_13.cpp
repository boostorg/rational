// Distributed under the Boost Software License, Version 1.0.
// See accompanying LICENSE or https://www.boost.org/LICENSE_1_0.txt

// Regression for https://github.com/boostorg/rational/issues/44

#include <boost/rational.hpp>
#include <type_traits>

void test(void (*)());
void test(const boost::rational<int>&);
void fun();

static_assert(!std::is_constructible<boost::rational<int>, void (&)()>::value,
    "A function is not an integer");
static_assert(!std::is_constructible<boost::rational<int>, int (&)(int)>::value,
    "A function with a return value and parameters is not an integer");
static_assert(!std::is_constructible<boost::rational<int>, void (*)()>::value,
    "A function pointer is not an integer");
static_assert(!std::is_constructible<boost::rational<int>, const char (&)[4]>::value,
    "An array is not an integer");
static_assert(std::is_constructible<boost::rational<int>, short>::value,
    "Compatible integer conversions remain valid");
static_assert(std::is_constructible<boost::rational<int>, long>::value,
    "Backward-compatible integer conversions remain valid");

int main()
{
    test(fun);
    test(&fun);
    test(1);
}
