#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    float marks;
    int attendance;
};

struct Student students[100];
int count = 0;

void addStudent() {
    printf("\nEnter Student ID: ");
    scanf("%d", &students[count].id);

    printf("Enter Name: ");
    scanf(" %[^\n]", students[count].name);

    printf("Enter Marks: ");
    scanf("%f", &students[count].marks);

    printf("Enter Attendance: ");
    scanf("%d", &students[count].attendance);

    count++;
    printf("\nStudent Added Successfully!\n");
}


void updateStudent() {
    int id, found = 0;
    printf("\nEnter Student ID to Update: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            found = 1;

            printf("Enter New Name: ");
            scanf(" %[^\n]", students[i].name);

            printf("Enter New Marks: ");
            scanf("%f", &students[i].marks);

            printf("Enter New Attendance: ");
            scanf("%d", &students[i].attendance);

            printf("\nRecord Updated Successfully!\n");
            break;
        }
    }

    if (!found) {
        printf("\nStudent Not Found!\n");
    }
}

void displayStudents() {
    if (count == 0) {
        printf("\nNo Records Found.\n");
        return;
    }

    printf("--- Student Records ---");
    for (int i = 0; i < count; i++) {
        printf("\nID: %d\nName: %s\nMarks: %.2f\nAttendance: %d\n",
               students[i].id,
               students[i].name,
               students[i].marks,
               students[i].attendance);
    }
}

void searchStudent() {
    int choice, id, found = 0;
    char name[50];

    printf("\nSearch By:\n1. ID\n2. Name\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter ID: ");
        scanf("%d", &id);

        for (int i = 0; i < count; i++) {
            if (students[i].id == id) {
                found = 1;
                printf("\nID: %d\nName: %s\nMarks: %.2f\nAttendance: %d\n",
                       students[i].id, students[i].name,
                       students[i].marks, students[i].attendance);
                break;
            }
        }
    } 
    else if (choice == 2) {
        printf("Enter Name: ");
        scanf(" %[^\n]", name);

        for (int i = 0; i < count; i++) {
            if (strcmp(students[i].name, name) == 0) {
                found = 1;
                printf("\nID: %d\nName: %s\nMarks: %.2f\nAttendance: %d\n",
                       students[i].id, students[i].name,
                       students[i].marks, students[i].attendance);
                break;
            }
        }
    }

    if (!found) {
        printf("Student Not Found!");
    }
}
void saveToFile() {
    FILE *fp = fopen("students.txt", "w");

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%.2f,%d\n",
                students[i].id,
                students[i].name,
                students[i].marks,
                students[i].attendance);
    }

    fclose(fp);
    printf("\nRecords Saved Successfully!\n");
}

void loadFromFile() {
    FILE *fp = fopen("students.txt", "r");

    if (!fp) {
        printf("\nNo File Found.\n");
        return;
    }

    count = 0;
    while (fscanf(fp, "%d,%[^,],%f,%d\n",
                  &students[count].id,
                  students[count].name,
                  &students[count].marks,
                  &students[count].attendance) != EOF) {
        count++;
    }

    fclose(fp);
    printf("\nRecords Loaded Successfully!\n");
}

int main() {
    int choice;

    while (1) {
        printf("--- Student Record System ---\n");
        printf("1. Add Student\n");
        printf("2. Update Student\n");
        printf("3. Display Students\n");
        printf("4. Search Student\n");
        printf("5. Save to File\n");
        printf("6. Load from File\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: updateStudent(); break;
            case 3: displayStudents(); break;
            case 4: searchStudent(); break;
            case 5: saveToFile(); break;
            case 6: loadFromFile(); break;
            case 7: return 0;
            default: printf("Invalid Choice!");
        }
    }
}
