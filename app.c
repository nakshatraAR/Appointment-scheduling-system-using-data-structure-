#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure to represent an appointment
struct Appointment {
    int appointmentID;
    char name[100];
    char doctorName[100];
    char date[20];
    char time[10];
    struct Appointment* left;
    struct Appointment* right;
};

// Utility function to trim newline
void trimNewline(char* str) {
    str[strcspn(str, "\n")] = '\0';
}

// Function to validate date format (very basic check)
int validateDate(const char* date) {
    if (strlen(date) != 10 || date[2] != '/' || date[5] != '/')
        return 0;
    return 1; // Add deeper check if needed
}

// Function to validate time format (very basic)
int validateTime(const char* time) {
    if (strlen(time) != 5 || time[2] != ':')
        return 0;
    return 1; // Could add more validation
}

// Function to create a new appointment node
struct Appointment* createAppointment(int appointmentID, const char* name, const char* doctorName, const char* date, const char* time) {
    struct Appointment* newAppointment = (struct Appointment*)malloc(sizeof(struct Appointment));
    newAppointment->appointmentID = appointmentID;
    strcpy(newAppointment->name, name);
    strcpy(newAppointment->doctorName, doctorName);
    strcpy(newAppointment->date, date);
    strcpy(newAppointment->time, time);
    newAppointment->left = newAppointment->right = NULL;
    return newAppointment;
}

// Insert appointment into BST
struct Appointment* insertAppointment(struct Appointment* root, int appointmentID, const char* name, const char* doctorName, const char* date, const char* time) {
    if (root == NULL) {
        return createAppointment(appointmentID, name, doctorName, date, time);
    }

    if (appointmentID < root->appointmentID) {
        root->left = insertAppointment(root->left, appointmentID, name, doctorName, date, time);
    } else if (appointmentID > root->appointmentID) {
        root->right = insertAppointment(root->right, appointmentID, name, doctorName, date, time);
    }

    return root;
}

// Search appointment by ID
struct Appointment* searchAppointment(struct Appointment* root, int appointmentID) {
    if (root == NULL || root->appointmentID == appointmentID) {
        return root;
    }

    if (appointmentID < root->appointmentID) {
        return searchAppointment(root->left, appointmentID);
    }

    return searchAppointment(root->right, appointmentID);
}

// Find min value node
struct Appointment* findMin(struct Appointment* root) {
    while (root && root->left != NULL) {
        root = root->left;
    }
    return root;
}

// Delete appointment by ID
struct Appointment* deleteAppointment(struct Appointment* root, int appointmentID) {
    if (root == NULL) {
        return root;
    }

    if (appointmentID < root->appointmentID) {
        root->left = deleteAppointment(root->left, appointmentID);
    } else if (appointmentID > root->appointmentID) {
        root->right = deleteAppointment(root->right, appointmentID);
    } else {
        if (root->left == NULL) {
            struct Appointment* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct Appointment* temp = root->left;
            free(root);
            return temp;
        }

        struct Appointment* temp = findMin(root->right);
        root->appointmentID = temp->appointmentID;
        strcpy(root->name, temp->name);
        strcpy(root->doctorName, temp->doctorName);
        strcpy(root->date, temp->date);
        strcpy(root->time, temp->time);

        root->right = deleteAppointment(root->right, temp->appointmentID);
    }

  return root;
}

// Function to update an appointment by ID
void updateAppointment(struct Appointment* root, int appointmentID) {
    struct Appointment* appointment = searchAppointment(root, appointmentID);
    if (appointment == NULL) {
        printf("Appointment with ID %d not found.\n", appointmentID);
        return;
    }

    printf("Updating Appointment ID %d\n", appointmentID);
    char buffer[100];

    printf("Enter new patient name [%s]: ", appointment->name);
    getchar();
    fgets(buffer, sizeof(buffer), stdin);
    trimNewline(buffer);
    if (strlen(buffer) > 0) strcpy(appointment->name, buffer);

    printf("Enter new doctor name [%s]: ", appointment->doctorName);
    fgets(buffer, sizeof(buffer), stdin);
    trimNewline(buffer);
    if (strlen(buffer) > 0) strcpy(appointment->doctorName, buffer);

    do {
        printf("Enter new date (DD/MM/YYYY) [%s]: ", appointment->date);
        fgets(buffer, sizeof(buffer), stdin);
        trimNewline(buffer);
        if (strlen(buffer) == 0 || validateDate(buffer)) break;
        printf("Invalid date format.\n");
    } while (1);
    if (strlen(buffer) > 0) strcpy(appointment->date, buffer);

    do {
        printf("Enter new time (HH:MM) [%s]: ", appointment->time);
        fgets(buffer, sizeof(buffer), stdin);
        trimNewline(buffer);
        if (strlen(buffer) == 0 || validateTime(buffer)) break;
        printf("Invalid time format.\n");
    } while (1);
    if (strlen(buffer) > 0) strcpy(appointment->time, buffer);

    printf("Appointment updated successfully!\n");
}

// Count total appointments
int countAppointments(struct Appointment* root) {
    if (root == NULL) return 0;
    return 1 + countAppointments(root->left) + countAppointments(root->right);
}

// Print appointments by doctor name
void printAppointmentsByDoctor(struct Appointment* root, const char* doctorName) {
    if (root == NULL) return;
    printAppointmentsByDoctor(root->left, doctorName);
    if (strcmp(root->doctorName, doctorName) == 0) {
        printf("ID: %d, Name: %s, Date: %s, Time: %s\n", root->appointmentID, root->name, root->date, root->time);
    }
    printAppointmentsByDoctor(root->right, doctorName);
}

// Inorder traversal to print all appointments
void inorder(struct Appointment* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("ID: %d, Name: %s, Doctor: %s, Date: %s, Time: %s\n", root->appointmentID, root->name, root->doctorName, root->date, root->time);
}

// Menu options extended
void displayMenu() {
    printf("\n--- Appointment Scheduling System ---\n");
    printf("1. Insert Appointment\n");
    printf("2. Delete Appointment\n");
    printf("3. Search Appointment by ID\n");
    printf("4. Display All Appointments\n");
    printf("5. Update Appointment\n");
    printf("6. Count Total Appointments\n");
    printf("7. Show Appointments by Doctor\n");
    printf("8. Exit\n");
    printf("Enter your choice: ");
}

int main() {
    struct Appointment* root = NULL;
    int choice, appointmentID;
    char name[100], doctorName[100], date[20], time[10];

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter appointment ID: ");
                scanf("%d", &appointmentID);
                getchar(); // consume newline

                printf("Enter patient name: ");
                fgets(name, sizeof(name), stdin);
                trimNewline(name);

                printf("Enter doctor name: ");
                fgets(doctorName, sizeof(doctorName), stdin);
                trimNewline(doctorName);

                do {
                    printf("Enter appointment date (DD/MM/YYYY): ");
                    fgets(date, sizeof(date), stdin);
                    trimNewline(date);
                    if (validateDate(date)) break;
                    printf("Invalid date format!\n");
                } while (1);

                do {
                    printf("Enter appointment time (HH:MM): ");
                    fgets(time, sizeof(time), stdin);
                    trimNewline(time);
                    if (validateTime(time)) break;
                    printf("Invalid time format!\n");
                } while (1);

                root = insertAppointment(root, appointmentID, name, doctorName, date, time);
                printf("Appointment inserted successfully!\n");
                break;

            case 2:
                printf("Enter appointment ID to delete: ");
                scanf("%d", &appointmentID);
                root = deleteAppointment(root, appointmentID);
                printf("Appointment deleted successfully!\n");
                break;

            case 3:
                printf("Enter appointment ID to search: ");
                scanf("%d", &appointmentID);
                struct Appointment* appointment = searchAppointment(root, appointmentID);
                if (appointment) {
                    printf("Found: ID: %d, Name: %s, Doctor: %s, Date: %s, Time: %s\n",
                           appointment->appointmentID, appointment->name, appointment->doctorName,
                           appointment->date, appointment->time);
                } else {
                    printf("Appointment not found.\n");
                }
                break;

            case 4:
                printf("All appointments:\n");
                inorder(root);
                break;

            case 5:
                printf("Enter appointment ID to update: ");
                scanf("%d", &appointmentID);
                updateAppointment(root, appointmentID);
                break;

            case 6:
                printf("Total appointments: %d\n", countAppointments(root));
                break;

            case 7:
                printf("Enter doctor name to filter: ");
                getchar(); // consume newline
                fgets(doctorName, sizeof(doctorName), stdin);
                trimNewline(doctorName);
                printf("Appointments for Dr. %s:\n", doctorName);
                printAppointmentsByDoctor(root, doctorName);
                break;

            case 8:
                printf("Exiting program...\n");
                exit(0);

            default:
                printf("Invalid choice. Try again.\n");
                break;
        }
    }

    return 0;
}
