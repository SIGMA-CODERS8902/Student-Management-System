#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "students.txt"

// Define the student structure
typedef struct {
    int id;
    char name[50];
    int age;
    float marks;
} Student;

// Function prototypes
void addStudent();
void viewStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main() {
    int choice;

    do {
        printf("\n===== Student Management System =====\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: printf("Exiting program...\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while(choice != 6);

    return 0;
}

// Add a student
void addStudent() {
    FILE *fp = fopen(FILENAME, "a");  // append in text mode
    if (!fp) {
        printf("Unable to open file!\n");
        return;
    }

    Student s;
    printf("\nEnter Student ID: ");
    scanf("%d", &s.id);
    printf("Enter Name: ");
    getchar(); // clear newline
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0;
    printf("Enter Age: ");
    scanf("%d", &s.age);
    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fprintf(fp, "%d|%s|%d|%.2f\n", s.id, s.name, s.age, s.marks);
    fclose(fp);

    printf("Student added successfully!\n");
}

// View all students
void viewStudents() {
    FILE *fp = fopen(FILENAME, "r");
    if (!fp) {
        printf("No records found!\n");
        return;
    }

    Student s;
    printf("\nID\tName\t\tAge\tMarks\n");
    printf("-------------------------------------------\n");
    while (fscanf(fp, "%d|%49[^|]|%d|%f\n", &s.id, s.name, &s.age, &s.marks) != EOF) {
        printf("%d\t%-15s\t%d\t%.2f\n", s.id, s.name, s.age, s.marks);
    }
    fclose(fp);
}

// Search student by ID
void searchStudent() {
    FILE *fp = fopen(FILENAME, "r");
    if (!fp) {
        printf("No records found!\n");
        return;
    }

    int searchId;
    printf("Enter Student ID to search: ");
    scanf("%d", &searchId);

    Student s;
    int found = 0;
    while (fscanf(fp, "%d|%49[^|]|%d|%f\n", &s.id, s.name, &s.age, &s.marks) != EOF) {
        if (s.id == searchId) {
            printf("\nStudent Found:\nID: %d\nName: %s\nAge: %d\nMarks: %.2f\n",
                   s.id, s.name, s.age, s.marks);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student with ID %d not found!\n", searchId);

    fclose(fp);
}

// Update student record
void updateStudent() {
    FILE *fp = fopen(FILENAME, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!fp || !temp) {
        printf("Error opening file!\n");
        return;
    }

    int updateId;
    printf("Enter Student ID to update: ");
    scanf("%d", &updateId);

    Student s;
    int found = 0;
    while (fscanf(fp, "%d|%49[^|]|%d|%f\n", &s.id, s.name, &s.age, &s.marks) != EOF) {
        if (s.id == updateId) {
            printf("Enter new Name: ");
            getchar();
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = 0;
            printf("Enter new Age: ");
            scanf("%d", &s.age);
            printf("Enter new Marks: ");
            scanf("%f", &s.marks);
            found = 1;
        }
        fprintf(temp, "%d|%s|%d|%.2f\n", s.id, s.name, s.age, s.marks);
    }

    fclose(fp);
    fclose(temp);

    remove(FILENAME);
    rename("temp.txt", FILENAME);

    if (found)
        printf("Student updated successfully!\n");
    else
        printf("Student with ID %d not found!\n", updateId);
}

// Delete student record
void deleteStudent() {
    FILE *fp = fopen(FILENAME, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!fp || !temp) {
        printf("Error opening file!\n");
        return;
    }

    int deleteId;
    printf("Enter Student ID to delete: ");
    scanf("%d", &deleteId);

    Student s;
    int found = 0;
    while (fscanf(fp, "%d|%49[^|]|%d|%f\n", &s.id, s.name, &s.age, &s.marks) != EOF) {
        if (s.id != deleteId) {
            fprintf(temp, "%d|%s|%d|%.2f\n", s.id, s.name, s.age, s.marks);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove(FILENAME);
    rename("temp.txt", FILENAME);

    if (found)
        printf("Student deleted successfully!\n");
    else
        printf("Student with ID %d not found!\n", deleteId);
}
