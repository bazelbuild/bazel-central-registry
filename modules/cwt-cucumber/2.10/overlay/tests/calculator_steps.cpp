#include "cucumber.hpp"

struct Calculator {
    int result = 0;
};

GIVEN(a_new_calculator, "A new calculator") {
    cuke::context<Calculator>().result = 0;
}

WHEN(add_numbers, "I add {int} and {int}") {
    const int a = CUKE_ARG(1);
    const int b = CUKE_ARG(2);
    cuke::context<Calculator>().result = a + b;
}

THEN(check_result, "The result is {int}") {
    const int expected = CUKE_ARG(1);
    cuke::equal(cuke::context<Calculator>().result, expected);
}
