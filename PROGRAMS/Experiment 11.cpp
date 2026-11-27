
#include <stdio.h>
#include <string.h>

struct Symbol {
    char name[30];
};

struct Symbol table[50];
int n = 0;

void insert() {
    char name[30];

    printf("Enter symbol: ");
    scanf("%29s", name);

    for (int i = 0; i < n; i++) {
        if (strcmp(table[i].name, name) == 0) {
            printf("Symbol already exists\n");
            return;
        }
    }

    if (n >= 50) {
        printf("Symbol table is full\n");
        return;
    }

    strcpy(table[n].name, name);
    n++;

    printf("Symbol inserted successfully\n");
}

void search() {
    char name[30];

    printf("Enter symbol to search: ");
    scanf("%29s", name);

    for (int i = 0; i < n; i++) {
        if (strcmp(table[i].name, name) == 0) {
            printf("Symbol found\n");
            return;
        }
    }

    printf("Symbol not found\n");
}

void deleteSymbol() {
    char name[30];

    printf("Enter symbol to delete: ");
    scanf("%29s", name);

    for (int i = 0; i < n; i++) {
        if (strcmp(table[i].name, name) == 0) {
            for (int j = i; j < n - 1; j++) {
                table[j] = table[j + 1];
            }

            n--;
            printf("Symbol deleted successfully\n");
            return;
        }
    }

    printf("Symbol not found\n");
}

void display() {
    printf("\nSymbol Table:\n");

    for (int i = 0; i < n; i++) {
        printf("%s\n", table[i].name);
    }
}

int main() {
    int choice;

    do {
        printf("\n1. Insert\n");
        printf("2. Search\n");
        printf("3. Delete\n");
        printf("4. Display\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                insert();
                break;

            case 2:
                search();
                break;

            case 3:
                deleteSymbol();
                break;

            case 4:
                display();
                break;

            case 5:
                printf("Program terminated\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice != 5);

    return 0;
}

