#include <stdio.h>
#include <unistd.h>

int main() {
    printf("New Process");   // no newline: stays in the stdio buffer

    fork(); // First fork
    fork(); // Second fork
    return 0;
}
