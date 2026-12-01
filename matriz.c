#include <stdio.h>

int main() {
    int b = 12;
    int *pb = &b;

    printf("%b == %b\n", &pb, &b);
}