#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50
#define MAX_PHONE 15
#define MAX_EMAIL 50

struct Contact {
    char name[MAX_NAME];
    char phone[MAX_PHONE];
    char email[MAX_EMAIL];
};

// Function to add a contact
void addContact() {
    FILE *file = fopen("contacts.dat", "ab");
    struct Contact contact;

    printf("Enter Name: ");
    scanf(" %[^\n]", contact.name);
    printf("Enter Phone: ");
    scanf(" %[^\n]", contact.phone);
    printf("Enter Email: ");
    scanf(" %[^\n]", contact.email);

    fwrite(&contact, sizeof(struct Contact), 1, file);
    fclose(file);
    printf("Contact added successfully!\n");
}

// Function to display all contacts
void listContacts() {
    FILE *file = fopen("contacts.dat", "rb");
    struct Contact contact;

    if (!file) {
        printf("No contacts found!\n");
        return;
    }

    printf("\n--- Contact List ---\n");
    while (fread(&contact, sizeof(struct Contact), 1, file)) {
        printf("Name: %s\nPhone: %s\nEmail: %s\n\n", contact.name, contact.phone, contact.email);
    }

    fclose(file);
}

// Function to export contacts to CSV
void exportToCSV() {
    FILE *file = fopen("contacts.dat", "rb");
    FILE *csvFile = fopen("contacts.csv", "w");
    struct Contact contact;

    if (!file || !csvFile) {
        printf("Error opening files!\n");
        return;
    }

    fprintf(csvFile, "Name,Phone,Email\n"); // CSV header
    while (fread(&contact, sizeof(struct Contact), 1, file)) {
        fprintf(csvFile, "%s,%s,%s\n", contact.name, contact.phone, contact.email);
    }

    fclose(file);
    fclose(csvFile);
    printf("Contacts exported to contacts.csv successfully!\n");
}

// Function to delete a contact
void deleteContact() {
    FILE *file = fopen("contacts.dat", "rb");
    FILE *tempFile = fopen("temp.dat", "wb");
    struct Contact contact;
    char targetName[MAX_NAME];
    int found = 0;

    if (!file || !tempFile) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter the name of the contact to delete: ");
    scanf(" %[^\n]", targetName);

    while (fread(&contact, sizeof(struct Contact), 1, file)) {
        if (strcmp(contact.name, targetName) != 0) {
            fwrite(&contact, sizeof(struct Contact), 1, tempFile);
        } else {
            found = 1;
        }
    }

    fclose(file);
    fclose(tempFile);
    remove("contacts.dat");
    rename("temp.dat", "contacts.dat");

    if (found)
        printf("Contact deleted successfully!\n");
    else
        printf("Contact not found!\n");
}

// Main function
int main() {
    int choice;
    
    while (1) {
        printf("\n=== Contact Management System ===\n");
        printf("1. Add Contact\n");
        printf("2. View Contacts\n");
        printf("3. Export to CSV\n");
        printf("4. Delete Contact\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addContact(); break;
            case 2: listContacts(); break;
            case 3: exportToCSV(); break;
            case 4: deleteContact(); break;
            case 5: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
