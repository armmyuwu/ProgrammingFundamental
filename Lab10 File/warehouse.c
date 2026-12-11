#include <stdio.h>
#include <string.h>
#define MAX 100

struct shop {
    char name[20];
    float price;
    int amount;
};

void menu(void);
void table(struct shop *, int);
void process(struct shop *, int *, int);

int main(void) {
    struct shop s[MAX];
    int n = 3;
    int choice;
    int check;
    FILE *fp;

    /* Load products from file */
    fp = fopen("file.txt", "r");

    if (fp != NULL) {
        n = 0;

        while (n < MAX &&
               fscanf(fp, "%19s %f %d",
                      s[n].name,
                      &s[n].price,
                      &s[n].amount) == 3) {
            n++;
        }

        fclose(fp);
    } else {
        /* Create file with default products */
        fp = fopen("file.txt", "w");

        if (fp != NULL) {
            for (int i = 0; i < n; i++) {
                fprintf(fp, "%s %.2f %d\n",
                        s[i].name,
                        s[i].price,
                        s[i].amount);
            }

            fclose(fp);
        } else {
            printf("Cannot create file.txt\n");
            return 1;
        }
    }

    do {
        table(s, n);
        menu();

        do {
            check = 0;

            if (scanf("%d", &choice) != 1) {
                printf("========= TRY AGAIN =========\n");

                while (getchar() != '\n');

                menu();
            } else if (choice >= 0 && choice <= 3) {
                check = 1;
            } else {
                printf("========= TRY AGAIN =========\n");
                menu();
            }

        } while (check == 0);

        if (choice != 0) {
            process(s, &n, choice);
        }

    } while (choice != 0);

    printf("======= END PROGRAM =======\n");

    return 0;
}

void menu(void) {
    printf("\n========== MENU ==========\n");
    printf(" 1 : Buy Product\n");
    printf(" 2 : Add Product\n");
    printf(" 3 : Remove Product\n");
    printf(" 0 : Exit\n");
    printf("==========================\n");
    printf("Select: ");
}

void table(struct shop *p, int n) {
    printf("\n+------+----------------------+--------------+--------------+\n");
    printf("| %-4s | %-20s | %-12s | %-12s |\n",
           "No.", "Name", "Price", "Amount");
    printf("+------+----------------------+--------------+--------------+\n");

    for (int i = 0; i < n; i++) {
        printf("| %-4d | %-20s | %-12.2f | %-12d |\n",
               i + 1, p[i].name, p[i].price, p[i].amount);
    }

    printf("+------+----------------------+--------------+--------------+\n");
}


void process(struct shop *p, int *n, int mode) {
    int index, quantity;
    int valid;
    char name[20];
    FILE *fp;

    if (mode == 1) {
        /* Buy Product */
        table(p, *n);

        if (*n == 0) {
            printf("No products available.\n");
            return;
        }

        printf("Enter product name: ");
        if (scanf("%19s", name) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
            return;
        }

        /* Search product by name */
        index = -1;

        for (int i = 0; i < *n; i++) {
            if (strcmp(p[i].name, name) == 0) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            printf("Product not found.\n");
            return;
        }

        printf("Enter quantity: ");

        if (scanf("%d", &quantity) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
            return;
        }

        if (quantity <= 0) {
            printf("Quantity must be greater than 0.\n");
            return;
        }

        if (quantity > p[index].amount) {
            printf("Not enough products in stock.\n");
            return;
        }

        p[index].amount -= quantity;

        printf("Purchase successful!\n");
        printf("Total price: %.2f\n",
               p[index].price * quantity);

        /* Automatically remove product when amount is 0 */
        if (p[index].amount == 0) {
            printf("%s is out of stock and will be removed.\n",
                   p[index].name);

            for (int i = index; i < *n - 1; i++) {
                p[i] = p[i + 1];
            }

            (*n)--;
        }

    } else if (mode == 2) {
        /* Add Product */
        if (*n >= MAX) {
            printf("Product list is full.\n");
            return;
        }

        printf("Enter product name (no spaces): ");

        if (scanf("%19s", p[*n].name) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
            return;
        }

        printf("Enter price: ");

        if (scanf("%f", &p[*n].price) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
            return;
        }

        printf("Enter amount: ");

        if (scanf("%d", &p[*n].amount) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
            return;
        }

        if (p[*n].price < 0 || p[*n].amount <= 0) {
            printf("Price must be non-negative and amount must be greater than 0.\n");
            return;
        }

        /* Prevent duplicate product names */
        for (int i = 0; i < *n; i++) {
            if (strcmp(p[i].name, p[*n].name) == 0) {
                printf("Product already exists.\n");
                return;
            }
        }

        (*n)++;

        printf("Product added successfully!\n");

    } else if (mode == 3) {
        /* Remove Product */
        table(p, *n);

        if (*n == 0) {
            printf("No products to remove.\n");
            return;
        }

        printf("Enter product name to remove: ");

        if (scanf("%19s", name) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n' && getchar() != EOF);
            return;
        }

        index = -1;

        for (int i = 0; i < *n; i++) {
            if (strcmp(p[i].name, name) == 0) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            printf("Product not found.\n");
            return;
        }

        for (int i = index; i < *n - 1; i++) {
            p[i] = p[i + 1];
        }

        (*n)--;

        printf("Product removed successfully!\n");
    }

    /* Save products to file.txt */
    fp = fopen("file.txt", "w");

    if (fp == NULL) {
        printf("Error: Cannot save file.txt\n");
        return;
    }

    for (int i = 0; i < *n; i++) {
        fprintf(fp, "%s %.2f %d\n",
                p[i].name,
                p[i].price,
                p[i].amount);
    }

    fclose(fp);

    printf("Data saved to file.txt\n");
}

