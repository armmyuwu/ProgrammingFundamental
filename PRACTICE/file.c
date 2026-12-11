#include <stdio.h>

#define MAX_STUDENTS 100

struct student{
    int id;
    char name[20], surname[20];
    float gpa;
};

void table(struct student std[], int n);
int input(void);
int modify_students(struct student std[], int count, int choice);
void clear_input(void);
int load_students(struct student std[]);
void save_students(struct student std[], int count);

int main(void){
    struct student std[MAX_STUDENTS];
    int count = load_students(std);

    while (1) {
        table(std, count);
        int choice = input();

        if (choice == 0) {
            save_students(std, count);
            break;
        }
        if (choice == -1) continue;

        count = modify_students(std, count, choice);
        save_students(std, count);
    }
    return 0;
}

int load_students(struct student std[]){
    FILE *file = fopen("students.txt", "r");
    if (file == NULL) {
        return 0;
    }

    int count = 0;
    while (count < MAX_STUDENTS &&
           fscanf(file, "%d %19s %19s %f",
                  &std[count].id,
                  std[count].name,
                  std[count].surname,
                  &std[count].gpa) == 4) {
        count++;
    }

    fclose(file);
    return count;
}

void save_students(struct student std[], int count){
    FILE *file = fopen("students.txt", "w");
    if (file == NULL) {
        printf("Could not open students.txt for saving.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%d %s %s %.2f\n",
                std[i].id,
                std[i].name,
                std[i].surname,
                std[i].gpa);
    }

    fclose(file);
}

void table(struct student std[], int n){
    printf("-------------------------------------------\n");
    printf("| %-5s | %-10s | %-10s | %-5s |\n", "ID", "Name", "Surname", "GPA");
    printf("-------------------------------------------\n");
    for(int i = 0; i < n; i++){
        printf("| %-5d | %-10s | %-10s | %-5.2f |\n", std[i].id, std[i].name, std[i].surname, std[i].gpa);
    }
    printf("-------------------------------------------\n");
}

void clear_input(void){
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int input(void){
    int choice;
    printf("Enter 0 to exit.\nEnter 1 to add student information.\nEnter 2 to remove student information.\n:>");

    if(scanf("%d", &choice) != 1) {
        clear_input();
        printf("Invalid input.\n");
        return -1;
    }
    if (choice != 0 && choice != 1 && choice != 2) {
        printf("Invalid choice.\n");
        return -1;
    }
    return choice;
}

int modify_students(struct student std[], int count, int choice){
    if (choice == 1) {
        int amount;
        printf("Enter the amount to add: ");
        if (scanf("%d", &amount) != 1 || amount < 1) {
            clear_input();
            printf("Invalid amount.\n");
            return count;
        }
        if (count + amount > MAX_STUDENTS) {
            printf("Not enough storage. Maximum is %d students.\n", MAX_STUDENTS);
            return count;
        }

        for (int i = 0; i < amount; i++) {
            printf("Enter student %d ID: ", count + 1);
            if (scanf("%d", &std[count].id) != 1) {
                clear_input();
                printf("Invalid ID.\n");
                return count;
            }
            printf("Enter student %d name: ", count + 1);
            if (scanf("%19s", std[count].name) != 1) {
                clear_input();
                printf("Invalid name.\n");
                return count;
            }
            printf("Enter student %d surname: ", count + 1);
            if (scanf("%19s", std[count].surname) != 1) {
                clear_input();
                printf("Invalid surname.\n");
                return count;
            }
            printf("Enter student %d GPA: ", count + 1);
            if (scanf("%f", &std[count].gpa) != 1) {
                clear_input();
                printf("Invalid GPA.\n");
                return count;
            }
            count++;
        }
    }
    else if (choice == 2) {
        int id;
        printf("Enter student ID to remove: ");
        if (scanf("%d", &id) != 1) {
            clear_input();
            printf("Invalid ID.\n");
            return count;
        }

        for (int i = 0; i < count; i++) {
            if (std[i].id == id) {
                for (int j = i; j < count - 1; j++) {
                    std[j] = std[j + 1];
                }
                count--;
                printf("Student removed.\n");
                return count;
            }
        }
        printf("Student ID not found.\n");
    }
    return count;
}