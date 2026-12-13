// function call: with arguments and return value
#include <stdio.h>

int jode(int a, int b) {      // "jode"   = add
    return a + b;
}

int ghataue(int a, int b) {   // "ghataue" = subtract
    return a - b;
}

int main() {
    int jod = jode(15, 10);
    int ghatau = ghataue(15, 10);

    printf("The sum is: %d\n", jod);
    printf("The difference is: %d\n", ghatau);

    return 0;
}
