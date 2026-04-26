#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    // Check if there are at least two arguments
    if (argc < 2) {
        printf("Usage: %s number1 [number2 number3 ...]\n", argv[0]);
        return 1;
    }

    // Initialize variable for sum
    int sum = 0;

    // Iterate through all provided arguments and sum them up
    for (int i = 1; i < argc; i++) {
        sum += atoi(argv[i]); // Convert the string to integer and add to sum
    }

    // Print the result
    printf("The sum is: %d\n", sum);

    return 0;
}
