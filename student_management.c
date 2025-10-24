#include <stdio.h>
#include <string.h>

#define MAX 100  // Maximum number of students

// Structure to represent a student
struct Student {
    int rollNo;
    char name[50];
    int age;
    char grade[10];
};

// Function prototypes
void addStudent(struct Student students[], int *count);
void viewStudents(struct Student students[], int count);
void searchStudent(struct Student students[], int count);
void deleteStudent(struct Student students[], int *count);

int main() {
    struct Student students[MAX];
    int count = 0;
    int choice;

    do {
        printf("\n===== Student Management System =====\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent(students, &count);
                break;
            case 2:
                viewStudents(students, count);
                break;
            case 3:
                searchStudent(students, count);
                break;
            case 4:
                deleteStudent(students, &count);
                break;
            case 5:
                printf("? Exiting program... Thank you!\n");
                break;
            default:
                printf("?? Invalid choice! Try again.\n");
        }
    } while (choice != 5);

    return 0;
}

// Function to add a student
void addStudent(struct Student students[], int *count) {
    if (*count >= MAX) {
        printf("?? Student list is full!\n");
        return;
    }

    struct Student s;
    printf("Enter Roll No: ");
    scanf("%d", &s.rollNo);
    getchar(); // consume newline

    printf("Enter Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0'; // remove newline

    printf("Enter Age: ");
    scanf("%d", &s.age);
    getchar();

    printf("Enter Grade: ");
    fgets(s.grade, sizeof(s.grade), stdin);
    s.grade[strcspn(s.grade, "\n")] = '\0';

    students[*count] = s;
    (*count)++;
    printf("? Student added successfully!\n");
}

// Function to view all students
void viewStudents(struct Student students[], int count) {
    int i;

    if (count == 0) {
        printf("?? No students found!\n");
        return;
    }

    printf("\n--- Student List ---\n");
    for (i = 0; i < count; i++) {
        printf("Roll No: %d | Name: %s | Age: %d | Grade: %s\n",
               students[i].rollNo, students[i].name, students[i].age, students[i].grade);
    }
}

// Function to search a student by Roll No
void searchStudent(struct Student students[], int count) {
    int roll, found = 0;
    int i;

    printf("Enter Roll No to search: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {
            printf("? Student found!\n");
            printf("Roll No: %d | Name: %s | Age: %d | Grade: %s\n",
                   students[i].rollNo, students[i].name, students[i].age, students[i].grade);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("? Student not found!\n");
}

// Function to delete a student by Roll No (fixed and error-free)
void deleteStudent(struct Student students[], int *count) {
    int roll, found = 0;
    int i, j;

    printf("Enter Roll No to delete: ");
    scanf("%d", &roll);

    for (i = 0; i < *count; i++) {
        if (students[i].rollNo == roll) {
            // Shift all remaining students left by one
            for (j = i; j < (*count - 1); j++) {
                students[j] = students[j + 1];
            }
            (*count)--;
            found = 1;
            printf("? Student deleted successfully!\n");
            break;
        }
    }

    if (!found)
        printf("? Student not found!\n");
}

