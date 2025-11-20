#include <stdio.h>
#include <string.h>

#define MAX 100

struct Book {
    char id[20];
    char title[100];
    char author[50];
    float price;
    char category[50];
};

void displayBook(struct Book b) {
    printf("Ma sach: %s\n", b.id);
    printf("Ten sach: %s\n", b.title);
    printf("Tac gia: %s\n", b.author);
    printf("Gia tien: %.2f\n", b.price);
    printf("The loai: %s\n", b.category);
    printf("-----------------------------\n");
}

void displayBooks(struct Book books[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Sach thu %d:\n", i + 1);
        displayBook(books[i]);
    }
}

void insertBook(struct Book books[], int *n, struct Book newBook, int pos) {
    if (*n >= MAX || pos < 0 || pos > *n) {
        printf("Khong the them sach!\n");
        return;
    }
    for (int i = *n; i > pos; i--) {
        books[i] = books[i - 1];
    }
    books[pos] = newBook;
    (*n)++;
}

void deleteBook(struct Book books[], int *n, char id[]) {
    int found = -1;
    for (int i = 0; i < *n; i++) {
        if (strcmp(books[i].id, id) == 0) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        printf("Khong tim thay sach co ma %s\n", id);
        return;
    }
    for (int i = found; i < *n - 1; i++) {
        books[i] = books[i + 1];
    }
    (*n)--;
    printf("Da xoa sach co ma %s\n", id);
}

void updateBook(struct Book books[], int n, char id[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(books[i].id, id) == 0) {
            printf("Nhap ten moi: ");
            getchar();
            fgets(books[i].title, sizeof(books[i].title), stdin);
            books[i].title[strcspn(books[i].title, "\n")] = '\0';

            printf("Nhap tac gia moi: ");
            fgets(books[i].author, sizeof(books[i].author), stdin);
            books[i].author[strcspn(books[i].author, "\n")] = '\0';

            printf("Nhap gia moi: ");
            scanf("%f", &books[i].price);
            getchar();

            printf("Nhap the loai moi: ");
            fgets(books[i].category, sizeof(books[i].category), stdin);
            books[i].category[strcspn(books[i].category, "\n")] = '\0';

            printf("Cap nhat thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay sach co ma %s\n", id);
}

void sortBooks(struct Book books[], int n, int ascending) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((ascending && books[i].price > books[j].price) ||
                (!ascending && books[i].price < books[j].price)) {
                struct Book temp = books[i];
                books[i] = books[j];
                books[j] = temp;
            }
        }
    }
}

void searchBookByTitle(struct Book books[], int n, char title[]) {
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Tim thay sach:\n");
            displayBook(books[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("Khong tim thay sach co ten %s\n", title);
    }
}

int main() {
    struct Book books[MAX];
    int n = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma sach\n");
        printf("5. Cap nhat thong tin sach theo ma sach\n");
        printf("6. Sap xep sach theo gia (tang/giam)\n");
        printf("7. Tim kiem sach theo ten sach\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Nhap so luong sach: ");
            scanf("%d", &n);
            getchar();
            for (int i = 0; i < n; i++) {
                printf("Nhap thong tin sach thu %d:\n", i + 1);
                printf("Ma sach: ");
                fgets(books[i].id, sizeof(books[i].id), stdin);
                books[i].id[strcspn(books[i].id, "\n")] = '\0';

                printf("Ten sach: ");
                fgets(books[i].title, sizeof(books[i].title), stdin);
                books[i].title[strcspn(books[i].title, "\n")] = '\0';

                printf("Tac gia: ");
                fgets(books[i].author, sizeof(books[i].author), stdin);
                books[i].author[strcspn(books[i].author, "\n")] = '\0';

                printf("Gia tien: ");
                scanf("%f", &books[i].price);
                getchar();

                printf("The loai: ");
                fgets(books[i].category, sizeof(books[i].category), stdin);
                books[i].category[strcspn(books[i].category, "\n")] = '\0';
            }
        } else if (choice == 2) {
            displayBooks(books, n);
        } else if (choice == 3) {
            struct Book newBook;
            int pos;
            getchar();
            printf("Nhap thong tin sach moi:\n");
            printf("Ma sach: ");
            fgets(newBook.id, sizeof(newBook.id), stdin);
            newBook.id[strcspn(newBook.id, "\n")] = '\0';

            printf("Ten sach: ");
            fgets(newBook.title, sizeof(newBook.title), stdin);
            newBook.title[strcspn(newBook.title, "\n")] = '\0';

            printf("Tac gia: ");
            fgets(newBook.author, sizeof(newBook.author), stdin);
            newBook.author[strcspn(newBook.author, "\n")] = '\0';

            printf("Gia tien: ");
            scanf("%f", &newBook.price);
            getchar();

            printf("The loai: ");
            fgets(newBook.category, sizeof(newBook.category), stdin);
            newBook.category[strcspn(newBook.category, "\n")] = '\0';

            printf("Nhap vi tri muon them: ");
            scanf("%d", &pos);
            insertBook(books, &n, newBook, pos);
        } else if (choice == 4) {
            char id[20];
            getchar();
            printf("Nhap ma sach can xoa: ");
            fgets(id, sizeof(id), stdin);
            id[strcspn(id, "\n")] = '\0';
            deleteBook(books, &n, id);
        } else if (choice == 5) {
            char id[20];
            getchar();
            printf("Nhap ma sach can cap nhat: ");
            fgets(id, sizeof(id), stdin);
            id[strcspn(id, "\n")] = '\0';
            updateBook(books, n, id);
        } else if (choice == 6) {
            int asc;
            printf("Nhap 1 de sap xep tang, 0 de sap xep giam: ");
            scanf("%d", &asc);
            sortBooks(books, n, asc);
            printf("Da sap xep xong!\n");
        } else if (choice == 7) {
            char title[100];
            getchar();
            printf("Nhap ten sach can tim: ");
            fgets(title, sizeof(title), stdin);
            title[strcspn(title, "\n")] = '\0';
            searchBookByTitle(books, n, title);
        } else if (choice == 8) {
            printf("Thoat chuong trinh.\n");
        } else {
            printf("Lua chon khong hop le!\n");
        }
    } while (choice != 8);

    return 0;
}
