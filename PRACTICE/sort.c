#include <stdio.h>
int main() {
    int num[5] = {5, 10, 87, 1, 34}, temp, min;
    for (int i = 0; i < 4; i++) {
        for (int j = i+1; j < 5; j++) {
            if (num[i] > num[j]) {
                temp = num[i];
                num[i] = num[j];
                num[j] = temp;
            }
        }
    }
    for (int i = 0; i < 5; i++) {
        printf("%d ", num[i]);
    }
    return 0;
}