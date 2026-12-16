#include <stdlib.h>
#include <unistd.h>

#include <iostream>

#include "driver_api.h"

int main(void)
{
    int a = 10;
    int b = 5;

    int sum = calculate_sum(a, b);
    int subtraction = calculate_subtraction(a, b);

    std::cout << "Sum: " << sum << std::endl;
    std::cout << "Subtraction: " << subtraction << std::endl;
    
    return EXIT_SUCCESS;
}
