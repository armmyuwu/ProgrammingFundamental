#include <stdio.h>
#include <limits.h>

int main() {
    int m, n;
    int a[10][10];

    scanf("%d %d", &m, &n);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &a[i][j]);
        }
    }

    // ---------- ส่วนที่ 1: แสดงตามลำดับเกลียว ----------
    int top = 0, bottom = m - 1, left = 0, right = n - 1;
    int first = 1;   // ใช้คุมการพิมพ์ช่องว่าง

    while (top <= bottom && left <= right) {
        // 1. ด้านบน: ซ้าย -> ขวา
        for (int j = left; j <= right; j++) {
            if (!first) printf(" ");
            printf("%d", a[top][j]);
            first = 0;
        }
        top++;

        // 2. ด้านขวา: บน -> ล่าง
        for (int i = top; i <= bottom; i++) {
            printf(" %d", a[i][right]);
        }
        right--;

        // 3. ด้านล่าง: ขวา -> ซ้าย (เช็กว่ายังมีแถวเหลือ)
        if (top <= bottom) {
            for (int j = right; j >= left; j--) {
                printf(" %d", a[bottom][j]);
            }
            bottom--;
        }

        // 4. ด้านซ้าย: ล่าง -> บน (เช็กว่ายังมีคอลัมน์เหลือ)
        if (left <= right) {
            for (int i = bottom; i >= top; i--) {
                printf(" %d", a[i][left]);
            }
            left++;
        }
    }
    printf("\n");

    // ---------- ส่วนที่ 2: ผลรวมสูงสุดของบล็อก 2x2 ----------
    if (m < 2 || n < 2) {
        printf("No 2x2 block\n");
    } else {
        int maxSum = INT_MIN;
        for (int i = 0; i < m - 1; i++) {
            for (int j = 0; j < n - 1; j++) {
                int sum = a[i][j] + a[i][j + 1]
                        + a[i + 1][j] + a[i + 1][j + 1];
                if (sum > maxSum) {
                    maxSum = sum;
                }
            }
        }
        printf("%d\n", maxSum);
    }

    return 0;
}