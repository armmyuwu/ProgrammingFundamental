#include <stdio.h>
void reverse(int arr[], int start, int end) {
    while (start < end) {
        int temp = arr[start];
        arr[start] = arr[end];
        arr[end] = temp;
        start++;
        end--;
    }
}

int main() {
    int n, k;
    scanf("%d", &n);
    int num[n];
    for (int i = 0; i < n; i++) {
        scanf("%d", &num[i]);
    }
    scanf("%d", &k);

    k = k % n;            

    if (k > 0) {            
        reverse(num, 0, n - 1);   
        reverse(num, 0, n - k - 1);   
        reverse(num, n - k, n - 1);   
    }
    for (int i = 0; i < n; i++) {
        printf("%d", num[i]);
        if (i < n - 1) printf(" ");
    }
    printf("\n");

    return 0;
}