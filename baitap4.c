#include <stdio.h>


struct Book {
    char title[100];  
    char author[50];   
    float price;       
};

int main() {
    struct Book books[3]; 

  
    for (int i = 0; i < 3; i++) {
        printf("Nhap thong tin cho cuon sach thu %d:\n", i + 1);

        printf("Ten sach: ");
        getchar(); 
        fgets(books[i].title, sizeof(books[i].title), stdin);

        printf("Tac gia: ");
        fgets(books[i].author, sizeof(books[i].author), stdin);

        printf("Gia sach: ");
        scanf("%f", &books[i].price);
    }

    
    printf("\n--- Danh sach cac cuon sach ---\n");
    for (int i = 0; i < 3; i++) {
        printf("Cuon sach thu %d:\n", i + 1);
        printf("Ten sach: %s", books[i].title);
        printf("Tac gia: %s", books[i].author);
        printf("Gia sach: %.2f\n", books[i].price);
        printf("-----------------------------\n");
    }

    return 0;
}
