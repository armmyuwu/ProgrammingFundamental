#include<stdio.h>
FILE *fp;
char name[20],surname[20];
int id;
void input_student_info(int);
void show_student_info(void);

int main() {
    int ch;
    fp = fopen("DataRecord.txt","r");
    if (fp != NULL) {
        printf("Can open file (read)\n");
        ch = getc(fp);
        if (ch == EOF) {
            printf("No data in file\n");
            if (!fclose(fp))
                printf("Close file\n");
            input_student_info(1);
        }
        else {
            if (!fclose(fp))
                printf("Close file\n");
            show_student_info();      /* เลือกแสดงข้อมูลได้ */
            input_student_info(0);
        }
    }
    else
        input_student_info(1);
    return 0;
}

/* เมนูเลือกการแสดงผลข้อมูลนักศึกษา */
void show_student_info(void) {
    int choice, search, found;

    do {
        printf("\n1 = Show all students\n");
        printf("2 = Search student by ID\n");
        printf("0 = Skip\n");
        printf("Select : ");
        scanf("%d", &choice);

        if (choice == 1 || choice == 2) {
            if (choice == 2) {
                printf("Enter ID to search : ");
                scanf("%d", &search);
            }

            found = 0;
            fp = fopen("DataRecord.txt", "r");
            printf("--------------------------------------------------\n");
            while (fscanf(fp, "%s %s %d", name, surname, &id) == 3) {
                /* choice 1 แสดงทุกคน, choice 2 แสดงเฉพาะ ID ที่ตรงกัน */
                if (choice == 1 || id == search) {
                    printf("ID : %d  Name : %s  Surname : %s\n", id, name, surname);
                    found = 1;
                }
            }
            if (!found)
                printf("Search not found\n");
            printf("--------------------------------------------------\n");
            fclose(fp);
        }
        else if (choice != 0) {
            printf("Invalid choice\n");
        }
    } while (choice != 0);
}

void input_student_info(int mode) {
    if (mode==1) {
        fp = fopen("DataRecord.txt","w");
        printf("Can open file (overwrites)\n");
    }
    else {
        fp = fopen("DataRecord.txt","a");
        printf("Can open file (append)\n");
    }
    printf ("Enter ID : ");
    scanf ("%d",&id);
    printf ("Enter Name : ");
    scanf ("%s",name);
    printf ("Enter Surname : ");
    scanf ("%s",surname);
    fprintf(fp,"%s %s %d\n",name, surname, id);
    if (!fclose(fp))
        printf("Close file\n");
}