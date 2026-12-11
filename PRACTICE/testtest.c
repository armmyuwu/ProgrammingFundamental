#include <stdio.h>
#include <string.h>

struct student {
    int id;
    char name[20];
    char surname[20];
    float gpa;
};

void table(struct student *, int);        // address, student
void menu(void);
void sort(struct student *, int, int);    // address, student, mode

int main() {
    // ข้อมูลนักศึกษา: เพิ่ม/ลบได้ตามต้องการ จำนวนคนคำนวณอัตโนมัติ
    struct student s[] = {
        {6501, "Somchai", "Jaidee",     3.25f},
        {6502, "Suda",    "Rakthai",    3.80f},
        {6503, "Mana",    "Sukjai",     2.75f},
        {6504, "Anong",   "Wongsa",     3.50f},
        {6505, "Pichai",  "Srisuk",     3.10f},
        {6506, "Kanya",   "Chaiyo",     3.95f}
    };
    int n = sizeof(s) / sizeof(s[0]);
    char input[20];
    int choice;

    do {
        table(s, n);
        menu();
        scanf("%d", &choice);

        if (choice == 1 || choice == 2) {
            sort(s, n, choice);
            table(s, n);
        } else if (choice != 0) {
            puts("\n*** Try again ***");
        }
    } while (choice != 0);

    printf("\n*** End program ***\n");
    return 0;
}

void menu(void) {
    printf("========== MENU ==========\n");
    printf(" 1 : Sort name A-Z\n");
    printf(" 2 : Sort name Z-A\n");
    printf(" 0 : Exit\n");
    printf("==========================\n");
    printf("Select: ");
}

// mode 1 = A-Z, mode 2 = Z-A (เทียบชื่อก่อน ถ้าเท่ากันเทียบนามสกุล)
void sort(struct student *p, int n, int mode) {
    struct student temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n ; j++) {
            int cmp = strcmp(p[i].name, p[j].name);
            if (cmp == 0) {
                cmp = strcmp(p[i].surname, p[j].surname);
            }
            if (mode == 1 && cmp > 0) {
                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
            else if (mode == 2 && cmp < 0) {
                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

void table(struct student *p, int n) {
    printf("\n+------+----------------------+----------------------+------+\n");
    printf("| %-4s | %-20s | %-20s | %-4s |\n", "ID", "Name", "Surname", "GPA");
    printf("+------+----------------------+----------------------+------+\n");
    for (int i = 0; i < n; i++) {
        printf("| %-4d | %-20s | %-20s | %4.2f |\n",
               p[i].id, p[i].name, p[i].surname, p[i].gpa);
    }
    printf("+------+----------------------+----------------------+------+\n");
}