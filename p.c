#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Cosmetic {
    int itemID;
    char name[50];
    char brand[50];
    float price;
    int quantity;
};

void addRecord();
void displayRecords();
void insertRecord();
void deleteRecord();
void searchRecord();

int main() {
    int choice;
    while (1) {
        printf("\n========== COSMETICS STORE MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Cosmetic Records\n");
        printf("2. Display All Records\n");
        printf("3. Insert New Record\n");
        printf("4. Delete a Record\n");
        printf("5. Search a Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: insertRecord(); break;
            case 4: deleteRecord(); break;
            case 5: searchRecord(); break;
            case 6: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void addRecord() {
    FILE *fp;
    struct Cosmetic c;
    char ch;
    fp = fopen("cosmetics.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    do {
        printf("\nEnter Item ID: ");
        scanf("%d", &c.itemID);
        printf("Enter Cosmetic Name (no spaces): ");
        scanf("%s", c.name);
        printf("Enter Brand Name (no spaces): ");
        scanf("%s", c.brand);
        printf("Enter Price: ");
        scanf("%f", &c.price);
        printf("Enter Quantity: ");
        scanf("%d", &c.quantity);
        fprintf(fp, "%d %s %s %.2f %d\n", c.itemID, c.name, c.brand, c.price, c.quantity);
        printf("Add another record? (y/n): ");
        scanf(" %c", &ch);
    } while (ch == 'y' || ch == 'Y');
    fclose(fp);
    printf("Record(s) added successfully!\n");
}

void displayRecords() {
    FILE *fp;
    struct Cosmetic c;
    fp = fopen("cosmetics.txt", "r");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    printf("\n%-10s %-20s %-20s %-10s %-10s\n", "ItemID", "Name", "Brand", "Price", "Quantity");
    printf("---------------------------------------------------------------\n");
    while (fscanf(fp, "%d %s %s %f %d", &c.itemID, c.name, c.brand, &c.price, &c.quantity) == 5) {
        printf("%-10d %-20s %-20s %-10.2f %-10d\n", c.itemID, c.name, c.brand, c.price, c.quantity);
    }
    fclose(fp);
}

void insertRecord() {
    addRecord();
}

void deleteRecord() {
    FILE *fp, *temp;
    struct Cosmetic c;
    int id, found = 0;
    fp = fopen("cosmetics.txt", "r");
    temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    printf("Enter Item ID to delete: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %s %f %d", &c.itemID, c.name, c.brand, &c.price, &c.quantity) == 5) {
        if (c.itemID != id)
            fprintf(temp, "%d %s %s %.2f %d\n", c.itemID, c.name, c.brand, c.price, c.quantity);
        else
            found = 1;
    }
    fclose(fp);
    fclose(temp);
    remove("cosmetics.txt");
    rename("temp.txt", "cosmetics.txt");
    if (found)
        printf("Record deleted successfully.\n");
    else
        printf("Record not found.\n");
}

void searchRecord() {
    FILE *fp;
    struct Cosmetic c;
    int id, found = 0;
    fp = fopen("cosmetics.txt", "r");
    if (fp == NULL) {
        printf("No data found!\n");
        return;
    }
    printf("Enter Item ID to search: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %s %f %d", &c.itemID, c.name, c.brand, &c.price, &c.quantity) == 5) {
        if (c.itemID == id) {
            printf("\nRecord Found:\n");
            printf("Item ID: %d\n", c.itemID);
            printf("Name: %s\n", c.name);
            printf("Brand: %s\n", c.brand);
            printf("Price: %.2f\n", c.price);
            printf("Quantity: %d\n", c.quantity);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Record not found!\n");
    fclose(fp);
}
