#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char filename[100];
    FILE *fp;
    int c;
    long chars = 0, words = 0, sentences = 0;
    int inWord = 0;        // 1 = กำลังอยู่ในคำ
    int lineHasText = 0;   // 1 = บรรทัดนี้มีตัวอักษร (ไม่ใช่บรรทัดว่าง)

    printf("Enter file name: ");
    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        return 1;
    }
    filename[strcspn(filename, "\r\n")] = '\0';

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Cannot open file '%s'\n", filename);
        return 1;
    }
    
    while ((c = fgetc(fp)) != EOF) {
        // นับตัวอักษร (รวมช่องว่างและ Tab แต่ไม่นับการขึ้นบรรทัดใหม่)
        if (c != '\n' && c != '\r') {
            chars++;
        }

        // นับคำ: คำแยกด้วย space, tab, newline (เว้นหลายช่องก็นับคำเดียว)
        if (isspace(c)) {
            inWord = 0;
        } else {
            if (!inWord) {
                words++;
                inWord = 1;
            }
            lineHasText = 1;
        }

        // นับประโยค: ประโยคแยกด้วยการขึ้นบรรทัดใหม่ (ข้ามบรรทัดว่าง)
        if (c == '\n') {
            if (lineHasText) {
                sentences++;
            }
            lineHasText = 0;
        }
    }
    // บรรทัดสุดท้ายที่ไม่มี '\n' ปิดท้าย
    if (lineHasText) {
        sentences++;
    }

    fclose(fp);

    printf("\n--- Result ---\n");
    printf("Characters : %ld\n", chars);
    printf("Words      : %ld\n", words);
    printf("Sentences  : %ld\n", sentences);

    return 0;
}