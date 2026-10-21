#include <stdio.h>
#include <conio.h>
#include <string.h>
#define N 2
int main() {
    int i, j, buy, check, found;
    char c = 'a', pname[20];
    struct product {
        char name[20];
        float price;
        int amount;
    } p[N];
    for (int i=0; i<N; i++) {
        printf("Product %d\n", i+1);
        printf("Name : ");
        scanf("%s", p[i].name);
        do {
            check = 0;
            printf("Price : ");
            scanf("%f", &p[i].price);
            if (p[i].price < 0) {
                 printf("Invalid Try Again\n");
            } 
            else {
                check = 1;
            }
        } while(check == 0);
        do {
            check = 0;
            printf("Amount : ");
            scanf("%d", &p[i].amount);
            if (p[i].amount < 0) {
                printf("Invalid Try Again\n");
            } 
            else {
                check = 1;
            }
        } while(check == 0);
        printf("\n");
    }
    do {
        printf("\n-=-=-=-=-=-=-Product List-=-=-=-=-=-=-\n");
        for (int i=0; i<N; i++) {
            printf("%d. %s | %.2f baht | %d items\n", i+1, p[i].name, p[i].price, p[i].amount);
        }
        do {
            printf("Enter product name: ");
            scanf("%19s", pname);
            found = 0;
            for (i = 0; i < N; i++) {
                for (j = 0; pname[j] != '\0' || p[i].name[j] != '\0'; j++) {
                    if (pname[j] != p[i].name[j])
                        break;
                }
                if (pname[j] == '\0' && p[i].name[j] == '\0') {
                    found = 1;
                    break;
                }
            }
            if (found == 0) {
                printf("Invalid Try Again\n");
            }
        } while (found == 0);
        do {
            printf("How many ? : ");
            scanf("%d", &buy);
            found = 0;
            if (buy > 0) {
                if ((p[i].amount - buy) >= 0) {
                    printf("Stock of %s Remaining : %d items\n",pname, p[i].amount - buy);
                    printf("Total Price : %.2f ", p[i].price*buy);
                    p[i].amount -= buy;
                    found = 1;
                }
                else {
                    printf("Invalid Try Again\n");
                }
            }
            else {
                printf("Invalid Try Again\n");
            }
        } while(found == 0); 
        printf("\nx : exit");
        c = getch();
    } while(c != 'x');
    return 0;
}