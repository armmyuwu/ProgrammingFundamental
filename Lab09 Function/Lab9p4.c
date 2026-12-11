#include <stdio.h>
int char_string(char *, int);

int main() {
    char str[100];
    int result, i = 0, check = 0, num;
    printf("Enter a message : ");
    fgets(str, sizeof(str), stdin);
    printf("Enter Mode (0 or 1) : ");
    scanf("%d", &num);
    // while (str[i] != '\0' && check == 0) {
    //     if (str[i] == '\n') {
    //         str[i] = '\0';
    //         check = 1;
    //     }
    //     i++;
    // }
    result = char_string(str, num);
    if (num == 0) {
        printf("characters in the string is : %d\n", result);
    } 
    else if (num == 1) {
        printf("vowels in the string is : %d\n", result);
    } 
    else {
        printf("Invalid mode\n");
    }
    return 0;
}

int char_string(char *str, int mode) {
    int i, count = 0;
    if (mode == 0) {
        for (i = 0; str[i] != '\0'; i++) {
            if (str[i] >= 'a' && str[i] <= 'z' || 
                str[i] >= 'A' && str[i] <= 'Z') {
                count++;
            }
        }
    } else if (mode == 1) {
        for (i = 0; str[i] != '\0'; i++) {
            if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u' ||
                str[i] == 'A' || str[i] == 'E' || str[i] == 'I' || str[i] == 'O' || str[i] == 'U') {
                count++;
            }
        }
    }
    return count;
}