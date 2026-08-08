#include <stdio.h>
#include <string.h>

#define MAX_CUSTOMERS 5
#define EXIT_CODE 0

typedef struct {
    int customerId;
    char customerName[50];
    char nic[20];
    char phoneNo[15];
    int apartmentNo;
    int usedPackage;
    int isActive;
} Customer;

Customer customers[MAX_CUSTOMERS];

void initializeCustomers();
void displayPackages();
void showAvailableApartments();
int isApartmentTaken(int apartmentNo);
void addCustomer();
void viewCustomers();
void deleteCustomer();
const char* getPackageDescription(int package);

int main() {
    int choice;

    initializeCustomers();

    do {
        printf("\n===== Apartment Management System =====\n");
        printf("1. Add Customer\n");
        printf("2. View Customers\n");
        printf("3. Delete Customer\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addCustomer();
                break;
            case 2:
                viewCustomers();
                break;
            case 3:
                deleteCustomer();
                break;
            case 4:
                printf("\n-------------------------------\n");
                printf("Exiting program...");
                printf("\n-------------------------------\n");
                break;
            default:
                printf("\n-------------------------------\n");
                printf("Invalid choice. Try again.");
                printf("\n-------------------------------\n");
        }
    } while (choice != 4);

    return 0;
}

void initializeCustomers() {
    int i;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].isActive = 0;
    }
}

void displayPackages() {
    printf("\nPackage Types:\n");
    printf("50000  - Apartment access only\n");
    printf("75000  - Apartment + Library access\n");
    printf("100000 - Apartment + Library + Gym access\n");
}

void showAvailableApartments() {
    int apartmentNo;
    int found = 0;

    printf("\n-------------------------------\n");
    printf("Available Apartments: ");
    for (apartmentNo = 1; apartmentNo <= MAX_CUSTOMERS; apartmentNo++) {
        if (!isApartmentTaken(apartmentNo)) {
            printf("%d ", apartmentNo);
            found = 1;
        }
    }
    printf("\n-------------------------------\n");

    if (!found) {
        printf("None");
    }
    printf("\n");
}

int isApartmentTaken(int apartmentNo) {
    int i;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].isActive == 1 && customers[i].apartmentNo == apartmentNo) {
            return 1;
        }
    }
    return 0;
}

void addCustomer() {
    int i;
    Customer *c = NULL;

    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].isActive == 0) {
            c = &customers[i];
            break;
        }
    }

    if (c == NULL) {
        printf("\nNo free slots. Maximum 5 customers already added.\n");
        return;
    }

    showAvailableApartments();

    printf("Enter Customer ID (or 0 to cancel): ");
    scanf("%d", &c->customerId);

    if (c->customerId == EXIT_CODE) {
        printf("Add customer cancelled. Back to menu...\n");
        return;
    }

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", c->customerName);

    printf("Enter NIC: ");
    scanf(" %19s", c->nic);

    printf("Enter Phone Number: ");
    scanf(" %14s", c->phoneNo);

    printf("Enter Apartment No (1-5, or 0 to cancel): ");
    scanf("%d", &c->apartmentNo);

    if (c->apartmentNo == EXIT_CODE) {
        printf("Add customer cancelled. Back to menu...\n");
        return;
    }

    if (c->apartmentNo < 1 || c->apartmentNo > MAX_CUSTOMERS) {
        printf("Invalid apartment number. Going back to menu...\n");
        return;
    } else if (isApartmentTaken(c->apartmentNo)) {
        printf("Apartment already allocated. Going back to menu...\n");
        return;
    }

    displayPackages();
    printf("Enter Used Package (50000 / 75000 / 100000, or 0 to cancel): ");
    scanf("%d", &c->usedPackage);

    if (c->usedPackage == EXIT_CODE) {
        printf("Add customer cancelled. Back to menu...\n");
        return;
    }

    if (c->usedPackage != 50000 && c->usedPackage != 75000 && c->usedPackage != 100000) {
        printf("Invalid package. Going back to menu...\n");
        return;
    }

    c->isActive = 1;
    printf("\n**************************************");
    printf("\n\tCustomer added successfully!\n");
    printf("**************************************\n");
}

const char* getPackageDescription(int package) {
    if (package == 50000) {
        return "Apartment access only";
    }
    if (package == 75000) {
        return "Apartment + Library access";
    }
    if (package == 100000) {
        return "Apartment + Library + Gym access";
    }
    return "Unknown package";
}

void viewCustomers() {
    int i;
    int found = 0;

    printf("\n===== Customer Details =====\n");
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].isActive == 1) {
            printf("\nCustomer %d\n", i + 1);
            printf("Customer ID   : %d\n", customers[i].customerId);
            printf("Name          : %s\n", customers[i].customerName);
            printf("NIC           : %s\n", customers[i].nic);
            printf("Phone Number  : %s\n", customers[i].phoneNo);
            printf("Apartment No  : %d\n", customers[i].apartmentNo);
            printf("Package       : %d (%s)\n", customers[i].usedPackage,
                   getPackageDescription(customers[i].usedPackage));
            found = 1;
        }
    }

    if (!found) {
        printf("\n**************************************\n");
        printf("\tNo customer records found.\n");
        printf("**************************************\n");
    }
}

void deleteCustomer() {
    int customerId;
    int i;
    int found = 0;

    printf("Enter Customer ID to delete (or 0 to cancel): ");
    scanf("%d", &customerId);

    if (customerId == EXIT_CODE) {
        printf("\n**************************************\n");
        printf("\tDelete cancelled. Back to menu...\n");
        printf("**************************************\n");
        return;
    }

    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].isActive == 1 && customers[i].customerId == customerId) {
            customers[i].isActive = 0;
            found = 1;
            printf("\n**************************************\n");
            printf("\tCustomer deleted successfully.\n");
            printf("**************************************\n");
        }
    }

    if (!found) {
        printf("\n**************************************\n");
        printf("\tCustomer ID not found. Going back to menu...\n");
        printf("**************************************\n");
    }
}
