#include <stdio.h>
#include <string.h>

#define MAX 100

struct Product {
    char id[20];
    char name[50];
    float importPrice;
    float salePrice;
    int quantity;
};

void displayProduct(struct Product p) {
    printf("Ma SP: %s\n", p.id);
    printf("Ten SP: %s\n", p.name);
    printf("Gia nhap: %.2f\n", p.importPrice);
    printf("Gia ban: %.2f\n", p.salePrice);
    printf("So luong: %d\n", p.quantity);
    printf("-----------------------------\n");
}

void displayProducts(struct Product products[], int n) {
    for (int i = 0; i < n; i++) {
        printf("San pham thu %d:\n", i + 1);
        displayProduct(products[i]);
    }
}

int findProduct(struct Product products[], int n, char id[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(products[i].id, id) == 0) return i;
    }
    return -1;
}

void sortProducts(struct Product products[], int n, int asc) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((asc && products[i].salePrice > products[j].salePrice) ||
                (!asc && products[i].salePrice < products[j].salePrice)) {
                struct Product tmp = products[i];
                products[i] = products[j];
                products[j] = tmp;
            }
        }
    }
}

int main() {
    struct Product products[MAX];
    int n = 0;
    float revenue = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap so luong va thong tin san pham\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham\n");
        printf("4. Cap nhat thong tin san pham\n");
        printf("5. Sap xep san pham theo gia (tang/giam)\n");
        printf("6. Tim kiem san pham\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf("9. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Nhap so luong san pham: ");
            scanf("%d", &n);
            getchar();
            for (int i = 0; i < n; i++) {
                printf("Nhap thong tin san pham thu %d:\n", i + 1);
                printf("Ma SP: ");
                fgets(products[i].id, sizeof(products[i].id), stdin);
                products[i].id[strcspn(products[i].id, "\n")] = '\0';

                printf("Ten SP: ");
                fgets(products[i].name, sizeof(products[i].name), stdin);
                products[i].name[strcspn(products[i].name, "\n")] = '\0';

                printf("Gia nhap: ");
                scanf("%f", &products[i].importPrice);

                printf("Gia ban: ");
                scanf("%f", &products[i].salePrice);

                printf("So luong: ");
                scanf("%d", &products[i].quantity);
                getchar();

                revenue -= products[i].importPrice * products[i].quantity;
            }
        } else if (choice == 2) {
            displayProducts(products, n);
        } else if (choice == 3) {
            struct Product newP;
            getchar();
            printf("Nhap ma SP: ");
            fgets(newP.id, sizeof(newP.id), stdin);
            newP.id[strcspn(newP.id, "\n")] = '\0';

            int idx = findProduct(products, n, newP.id);
            if (idx != -1) {
                printf("San pham da ton tai. Nhap so luong them: ");
                int addQty;
                scanf("%d", &addQty);
                products[idx].quantity += addQty;
                revenue -= products[idx].importPrice * addQty;
            } else {
                printf("Ten SP: ");
                fgets(newP.name, sizeof(newP.name), stdin);
                newP.name[strcspn(newP.name, "\n")] = '\0';

                printf("Gia nhap: ");
                scanf("%f", &newP.importPrice);

                printf("Gia ban: ");
                scanf("%f", &newP.salePrice);

                printf("So luong: ");
                scanf("%d", &newP.quantity);
                getchar();

                products[n++] = newP;
                revenue -= newP.importPrice * newP.quantity;
            }
        } else if (choice == 4) {
            char id[20];
            getchar();
            printf("Nhap ma SP can cap nhat: ");
            fgets(id, sizeof(id), stdin);
            id[strcspn(id, "\n")] = '\0';
            int idx = findProduct(products, n, id);
            if (idx != -1) {
                printf("Nhap ten moi: ");
                fgets(products[idx].name, sizeof(products[idx].name), stdin);
                products[idx].name[strcspn(products[idx].name, "\n")] = '\0';

                printf("Nhap gia nhap moi: ");
                scanf("%f", &products[idx].importPrice);

                printf("Nhap gia ban moi: ");
                scanf("%f", &products[idx].salePrice);

                printf("Nhap so luong moi: ");
                scanf("%d", &products[idx].quantity);
                getchar();
                printf("Cap nhat thanh cong!\n");
            } else {
                printf("Khong tim thay san pham!\n");
            }
        } else if (choice == 5) {
            int asc;
            printf("Nhap 1 de sap xep tang, 0 de sap xep giam: ");
            scanf("%d", &asc);
            sortProducts(products, n, asc);
            printf("Da sap xep xong!\n");
        } else if (choice == 6) {
            char name[50];
            getchar();
            printf("Nhap ten SP can tim: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0';
            int found = 0;
            for (int i = 0; i < n; i++) {
                if (strcmp(products[i].name, name) == 0) {
                    displayProduct(products[i]);
                    found = 1;
                }
            }
            if (!found) printf("Khong tim thay san pham!\n");
        } else if (choice == 7) {
            char id[20];
            int sellQty;
            getchar();
            printf("Nhap ma SP can ban: ");
            fgets(id, sizeof(id), stdin);
            id[strcspn(id, "\n")] = '\0';
            int idx = findProduct(products, n, id);
            if (idx != -1) {
                if (products[idx].quantity == 0) {
                    printf("Het hang!\n");
                } else {
                    printf("Nhap so luong can ban: ");
                    scanf("%d", &sellQty);
                    if (sellQty > products[idx].quantity) {
                        printf("Khong con du hang!\n");
                    } else {
                        products[idx].quantity -= sellQty;
                        revenue += products[idx].salePrice * sellQty;
                        printf("Ban thanh cong!\n");
                    }
                }
            } else {
                printf("Khong tim thay san pham!\n");
            }
        } else if (choice == 8) {
            printf("Doanh thu hien tai: %.2f\n", revenue);
        } else if (choice == 9) {
            printf("Thoat chuong trinh.\n");
        } else {
            printf("Lua chon khong hop le!\n");
        }
    } while (choice != 9);

    return 0;
}
