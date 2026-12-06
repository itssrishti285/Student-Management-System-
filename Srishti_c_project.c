#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NUM_SUBJECTS 5

// Structure to hold student information
struct Student {
    int rollNo;
    char name[50];
    float marks[NUM_SUBJECTS];
    float total;
    float percentage;
    char grade;
};

// Function prototypes
void addStudent(struct Student s[], int *count);
void displayAll(struct Student s[], int count);
void searchStudent(struct Student s[], int count);
void displayTopper(struct Student s[], int count);
char calculateGrade(float percentage);

int main() {
    struct Student students[MAX_STUDENTS];
    int count = 0;
    int choice;

    while (1) {
        printf("\n============================================\n");
        printf("   STUDENT PERCENTAGE MANAGEMENT SYSTEM\n");
        printf("============================================\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Student Records\n");
        printf("3. Search Student by Roll Number\n");
        printf("4. Display Topper (Highest Percentage)\n");
        printf("5. Exit\n");
        printf("--------------------------------------------\n");
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent(students, &count);
                break;
            case 2:
                displayAll(students, count);
                break;
            case 3:
                searchStudent(students, count);
                break;
            case 4:
                displayTopper(students, count);
                break;
            case 5:
                printf("\nExiting program. Goodbye!\n");
                return 0;
            default:
                printf("\nInvalid choice! Please select a number between 1 and 5.\n");
        }
    }

    return 0;
}

// Function to determine grade based on percentage
char calculateGrade(float percentage) {
    if (percentage >= 90) return 'A';
    else if (percentage >= 75) return 'B';
    else if (percentage >= 60) return 'C';
    else if (percentage >= 40) return 'D';
    else return 'F';
}

// Function to add a new student record
void addStudent(struct Student s[], int *count) {
    if (*count >= MAX_STUDENTS) {
        printf("\nDatabase full! Cannot add more students.\n");
        return;
    }

    int idx = *count;
    s[idx].total = 0;

    printf("\n--- Enter Details for Student %d ---\n", idx + 1);
    printf("Enter Roll Number: ");
    scanf("%d", &s[idx].rollNo);

    // Clear input buffer before reading string
    getchar(); 
    printf("Enter Full Name: ");
    fgets(s[idx].name, sizeof(s[idx].name), stdin);
    s[idx].name[strcspn(s[idx].name, "\n")] = '\0'; // Remove trailing newline

    printf("Enter marks for %d subjects (out of 100):\n", NUM_SUBJECTS);
    for (int i = 0; i < NUM_SUBJECTS; i++) {
        printf("  Subject %d: ", i + 1);
        scanf("%f", &s[idx].marks[i]);
        
        // Basic validation
        if (s[idx].marks[i] < 0 || s[idx].marks[i] > 100) {
            printf("  Invalid marks! Enter a value between 0 and 100.\n");
            i--; // Repeat current iteration
            continue;
        }
        s[idx].total += s[idx].marks[i];
    }

    s[idx].percentage = (s[idx].total / (NUM_SUBJECTS * 100.0)) * 100.0;
    s[idx].grade = calculateGrade(s[idx].percentage);

    (*count)++;
    printf("\nRecord added successfully! Percentage: %.2f%% | Grade: %c\n", 
           s[idx].percentage, s[idx].grade);
}

// Function to display all student records in a tabular format
void displayAll(struct Student s[], int count) {
    if (count == 0) {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n-------------------------------------------------------------------\n");
    printf("%-10s %-22s %-12s %-12s %-6s\n", "Roll No", "Name", "Total", "Percentage", "Grade");
    printf("-------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-10d %-22s %-12.2f %-11.2f%% %-6c\n",
               s[i].rollNo, s[i].name, s[i].total, s[i].percentage, s[i].grade);
    }
    printf("-------------------------------------------------------------------\n");
}

// Function to search for a student by roll number
void searchStudent(struct Student s[], int count) {
    if (count == 0) {
        printf("\nNo student records available to search.\n");
        return;
    }

    int targetRoll, found = 0;
    printf("\nEnter Roll Number to search: ");
    scanf("%d", &targetRoll);

    for (int i = 0; i < count; i++) {
        if (s[i].rollNo == targetRoll) {
            printf("\n--- Student Found ---\n");
            printf("Roll Number : %d\n", s[i].rollNo);
            printf("Name        : %s\n", s[i].name);
            printf("Total Marks : %.2f / %d\n", s[i].total, NUM_SUBJECTS * 100);
            printf("Percentage  : %.2f%%\n", s[i].percentage);
            printf("Grade       : %c\n", s[i].grade);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nStudent with Roll Number %d not found.\n", targetRoll);
    }
}

// Function to find and display the student with the highest percentage
void displayTopper(struct Student s[], int count) {
    if (count == 0) {
        printf("\nNo student records available.\n");
        return;
    }

    int topperIdx = 0;
    for (int i = 1; i < count; i++) {
        if (s[i].percentage > s[topperIdx].percentage) {
            topperIdx = i;
        }
    }

    printf("\n========================================\n");
    printf("              CLASS TOPPER              \n");
    printf("========================================\n");
    printf("Name        : %s\n", s[topperIdx].name);
    printf("Roll Number : %d\n", s[topperIdx].rollNo);
    printf("Total Marks : %.2f / %d\n", s[topperIdx].total, NUM_SUBJECTS * 100);
    printf("Percentage  : %.2f%%\n", s[topperIdx].percentage);
    printf("Grade       : %c\n", s[topperIdx].grade);
    printf("========================================\n");
}
