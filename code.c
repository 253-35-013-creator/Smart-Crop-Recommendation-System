#include <stdio.h>
#include <string.h>

#define MAX 100


typedef struct {
    int id;
    char name[50];
    char specialization[50];
} Doctor;

typedef struct {
    int id;
    char name[50];
    int age;
    char disease[100];
} Patient;



Doctor doctors[MAX];
int doctorCount = 0;


Patient waitingQueue[MAX];
int front = 0;
int rear = -1;


Patient admittedPatients[MAX];
int admittedCount = 0;


Patient dischargeStack[MAX];
int top = -1;



void addDoctor() {

    if (doctorCount >= MAX) {
        printf("\nDoctor storage is full!\n");
        return;
    }

    Doctor d;

    printf("\nEnter Doctor ID: ");
    scanf("%d", &d.id);

    printf("Enter Doctor Name: ");
    scanf(" %[^\n]", d.name);

    printf("Enter Specialization: ");
    scanf(" %[^\n]", d.specialization);

    doctors[doctorCount] = d;
    doctorCount++;

    printf("\nDoctor added successfully!\n");
}


void displayDoctors() {

    if (doctorCount == 0) {
        printf("\nNo doctors available.\n");
        return;
    }

    printf("\n========== DOCTORS ==========\n");

    for (int i = 0; i < doctorCount; i++) {

        printf("\nID: %d", doctors[i].id);
        printf("\nName: %s", doctors[i].name);
        printf("\nSpecialization: %s\n",
               doctors[i].specialization);
    }
}



void registerPatient() {

    if (rear >= MAX - 1) {
        printf("\nWaiting queue is full!\n");
        return;
    }

    Patient p;

    printf("\nEnter Patient ID: ");
    scanf("%d", &p.id);

    printf("Enter Patient Name: ");
    scanf(" %[^\n]", p.name);

    printf("Enter Age: ");
    scanf("%d", &p.age);

    printf("Enter Disease: ");
    scanf(" %[^\n]", p.disease);

    
    rear++;
    waitingQueue[rear] = p;

    printf("\nPatient registered successfully!\n");
    printf("Patient added to waiting queue.\n");
}


void displayWaitingPatients() {

    if (front > rear) {
        printf("\nNo patients waiting.\n");
        return;
    }

    printf("\n========== WAITING PATIENTS ==========\n");

    for (int i = front; i <= rear; i++) {

        printf("\nPatient ID: %d", waitingQueue[i].id);
        printf("\nName: %s", waitingQueue[i].name);
        printf("\nAge: %d", waitingQueue[i].age);
        printf("\nDisease: %s\n", waitingQueue[i].disease);
    }
}



void serveNextPatient() {

    if (front > rear) {
        printf("\nNo patients in waiting queue.\n");
        return;
    }

    Patient p = waitingQueue[front];

    printf("\n========== NEXT PATIENT ==========\n");

    printf("Patient ID: %d\n", p.id);
    printf("Name: %s\n", p.name);
    printf("Age: %d\n", p.age);
    printf("Disease: %s\n", p.disease);

    front++;

    printf("\nPatient has been served.\n");
}



void admitPatient() {

    if (admittedCount >= MAX) {
        printf("\nHospital has no available beds!\n");
        return;
    }

    Patient p;

    printf("\nEnter Patient ID: ");
    scanf("%d", &p.id);

    printf("Enter Patient Name: ");
    scanf(" %[^\n]", p.name);

    printf("Enter Age: ");
    scanf("%d", &p.age);

    printf("Enter Disease: ");
    scanf(" %[^\n]", p.disease);

    admittedPatients[admittedCount] = p;
    admittedCount++;

    printf("\nPatient admitted successfully!\n");
}


void displayAdmittedPatients() {

    if (admittedCount == 0) {
        printf("\nNo admitted patients.\n");
        return;
    }

    printf("\n========== ADMITTED PATIENTS ==========\n");

    for (int i = 0; i < admittedCount; i++) {

        printf("\nPatient ID: %d", admittedPatients[i].id);
        printf("\nName: %s", admittedPatients[i].name);
        printf("\nAge: %d", admittedPatients[i].age);
        printf("\nDisease: %s\n", admittedPatients[i].disease);
    }
}




void dischargePatient() {

    if (admittedCount == 0) {
        printf("\nNo admitted patients.\n");
        return;
    }

    int id;

    printf("\nEnter Patient ID to discharge: ");
    scanf("%d", &id);

    int found = -1;

    
    for (int i = 0; i < admittedCount; i++) {

        if (admittedPatients[i].id == id) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("\nPatient not found.\n");
        return;
    }

    Patient p = admittedPatients[found];

    
    top++;
    dischargeStack[top] = p;

    
    for (int i = found; i < admittedCount - 1; i++) {
        admittedPatients[i] = admittedPatients[i + 1];
    }

    admittedCount--;

    printf("\nPatient discharged successfully!\n");
}




void displayDischargeHistory() {

    if (top == -1) {
        printf("\nNo discharge history.\n");
        return;
    }

    printf("\n========== DISCHARGE HISTORY ==========\n");

    for (int i = top; i >= 0; i--) {

        printf("\nPatient ID: %d", dischargeStack[i].id);
        printf("\nName: %s", dischargeStack[i].name);
        printf("\nAge: %d", dischargeStack[i].age);
        printf("\nDisease: %s\n", dischargeStack[i].disease);
    }
}



void searchPatient() {

    int id;

    printf("\nEnter Patient ID: ");
    scanf("%d", &id);

    
    for (int i = 0; i < admittedCount; i++) {

        if (admittedPatients[i].id == id) {

            printf("\n========== PATIENT FOUND ==========\n");

            printf("ID: %d\n", admittedPatients[i].id);
            printf("Name: %s\n", admittedPatients[i].name);
            printf("Age: %d\n", admittedPatients[i].age);
            printf("Disease: %s\n",
                   admittedPatients[i].disease);

            return;
        }
    }

    
    for (int i = front; i <= rear; i++) {

        if (waitingQueue[i].id == id) {

            printf("\n========== PATIENT FOUND ==========\n");

            printf("ID: %d\n", waitingQueue[i].id);
            printf("Name: %s\n", waitingQueue[i].name);
            printf("Age: %d\n", waitingQueue[i].age);
            printf("Disease: %s\n",
                   waitingQueue[i].disease);

            return;
        }
    }

    printf("\nPatient not found.\n");
}




void hospitalStatistics() {

    printf("\n========== HOSPITAL STATISTICS ==========\n");

    printf("\nTotal Doctors: %d", doctorCount);

    printf("\nWaiting Patients: %d",
           rear - front + 1);

    printf("\nAdmitted Patients: %d",
           admittedCount);

    printf("\nDischarged Patients: %d",
           top + 1);

    printf("\n");
}




int main() {

    int choice;

    while (1) {

        printf("\n\n");
        printf("========================================\n");
        printf("       HOSPITAL MANAGEMENT SYSTEM       \n");
        printf("========================================\n");

        printf("\n1. Add Doctor");
        printf("\n2. Display Doctors");

        printf("\n\n3. Register Patient");
        printf("\n4. Display Waiting Patients");
        printf("\n5. Serve Next Patient");

        printf("\n\n6. Admit Patient");
        printf("\n7. Display Admitted Patients");

        printf("\n\n8. Discharge Patient");
        printf("\n9. Display Discharge History");

        printf("\n\n10. Search Patient");

        printf("\n\n11. Hospital Statistics");

        printf("\n0. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addDoctor();
                break;

            case 2:
                displayDoctors();
                break;

            case 3:
                registerPatient();
                break;

            case 4:
                displayWaitingPatients();
                break;

            case 5:
                serveNextPatient();
                break;

            case 6:
                admitPatient();
                break;

            case 7:
                displayAdmittedPatients();
                break;

            case 8:
                dischargePatient();
                break;

            case 9:
                displayDischargeHistory();
                break;

            case 10:
                searchPatient();
                break;

            case 11:
                hospitalStatistics();
                break;

            case 0:
                printf("\nThank you for using Hospital Management System.\n");
                return 0;

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}