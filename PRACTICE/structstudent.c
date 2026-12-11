#include <stdio.h>
int main() {
    int N;
    scanf("%d", &N);
    struct student {
        int id;
        char name[20];
        int g[3];
        float avg;
    } s[100], temp;

    for (int i = 0; i<N; i++) {
        scanf("%d %s %d %d %d", &s[i].id, s[i].name, &s[i].g[0], &s[i].g[1], &s[i].g[2]);
        s[i].avg = s[i].g[0] + s[i].g[1] + s[i].g[2];
        s[i].avg = s[i].avg/3.00;
    }
    for (int i = 0; i<N-1; i++) {
        for (int j = i+1; j<N; j++) {
            if (s[i].avg < s[j].avg) {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
    printf("-----------------------------------\n");
    for (int i = 0; i<N; i++) {
        printf("%d %s %.2f\n", s[i].id, s[i].name, s[i].avg);
    }
    return 0;
}