#include <stdio.h>
int main() {
    int a=5, b;
    printf("a = %d, b = %d\n", a, b);
    b=++a+a++;
    printf("a = %d, b = %d\n", a, b);
}