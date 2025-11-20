#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

void searchStudent(struct Student students[], int size, char searchName[]) {
    int found = 0;
    for (int i = 0; i < size; i++) {
        if (strcmp(students[i].name, searchName) == 0) {
            printf("\n--- Thong tin hoc sinh tim thay ---\n");
            printf("Ten: %s\n", students[i].name);
            printf("Tuoi: %d\n", students[i].age);
            printf("Diem trung binh: %.2f\n", students[i].grade);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("\nKhong tim thay hoc sinh co ten: %s\n", searchName);
    }
}

int main() {
    struct Student students[5];
    char searchName[50];

    for (int i = 0; i < 5; i++) {
        printf("Nhap thong tin cho hoc sinh thu %d:\n", i + 1);

        getchar();
        printf("Ten: ");
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")] = '\0';

        printf("Tuoi: ");
        scanf("%d", &students[i].age);

        printf("Diem trung binh: ");
        scanf("%f", &students[i].grade);
    }

    getchar();
    printf("\nNhap ten hoc sinh can tim: ");
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = '\0';

    searchStudent(students, 5, searchName);

    return 0;
}
