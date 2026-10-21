#include <stdio.h>
int main() {
    int num, r[5] = {0, 0, 0, 0, 0}, i;
    float avg=0;
    printf("How many students : ");
    scanf("%d", &num);
    int h[num];
    for (i=1; i<=num; i++) {
        printf("Student [%d] : ", i);
        scanf("%d", &h[i]);
        if (h[i] >= 0 && h[i] <= 160) {
            r[1]++;
        }
        else if (h[i] >= 161 && h[i] <= 170) {
            r[2]++;
        }
        else if (h[i] >= 171 && h[i] <= 180) {
            r[3]++;
        }
        else if (h[i] >= 181 && h[i] <= 200) {
            r[4]++;
        }
        avg += h[i];
    }
    for (i=1; i<=4; i++) {
        printf("R%d : %d \n", i, r[i]);
    }
    printf("Average Heights : %.2f", (float)avg/num);
    return 0;
}