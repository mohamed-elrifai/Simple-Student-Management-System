# include <stdio.h>
#include <string.h>
// Handle number of subjects as a constant

struct Student{
    int student_id;
    char full_name[50];
    int age;
    float total_mark;
    float average;
    char grade;
};

float input_validation(float var, int lower_boundry, int upper_boundry,
                         const char * what_to_enter, const char * boundry_message);
void enter_student_data(struct Student arr[], int size);

void display_all_students(const struct Student arr[], int size);

void calculate_average(struct Student arr[], int size, int number_of_subjects);

float calculate_class_average(const struct Student arr[], int size);

void assign_grade(struct Student arr[], int size);

int search_student(struct Student arr[], int size, int id_search);

void sort_students(struct Student students[], int size);

void class_statistics(const struct Student arr[], int size);


int main() {
    const int NUM_OF_STUDENTS = 5;
    struct Student arr_student[NUM_OF_STUDENTS];

    /* Initialize array with sample data 
    struct Student arr_student[5] = {
    {5, "Mo Salah"      , 17,  35.0f, 0.0f, '\0'},  // Lowest total_mark
    {4, "Omar Shehab"   , 25, 155.0f, 0.0f, '\0'},
    {3, "Ahmed Adel"    , 23, 399.0f, 0.0f, '\0'},
    {1, "Mohamed Shaker", 25, 350.0f, 0.0f, '\0'},
    {2, "Gasser AlMassah", 22, 400.0f, 0.0f, '\0'}  // Highest total_mark
    };

    calculate_average(arr_student, NUM_OF_STUDENTS, 4); // Calculate averages based on initial data
    assign_grade(arr_student, NUM_OF_STUDENTS); // Assign grades based on initial data
    
    */

    int exit_program = 0;   // boolean flag (0 = keep running, 1 = exit)

    do {
        // DISPLAY MENU SYSTEM
        printf(
            "==========================================\n"
            "STUDENT MANAGEMENT SYSTEM\n"
            "==========================================\n"
            "1. ENTER STUDENT DATA\n"
            "2. DISPLAY ALL STUDENTS\n"
            "3. SEARCH FOR STUDENT\n"
            "4. SORT STUDENTS BY MARKS\n"
            "5. CALCULATE CLASS STATISTICS\n"
            "6. SAVE DATA TO FILE\n"
            "7. LOAD DATA FROM FILE\n"
            "8. UPDATE STUDENT RECORD\n"
            "9. EXIT\n"
            "==========================================\n"
            "Enter your choice (1-9): "
        );

        int user_choice;
        scanf("%d", &user_choice);

        switch (user_choice) {
            case 1:
                printf("ENTER STUDENT DATA: \n");
                printf("====================\n");
                enter_student_data(arr_student, NUM_OF_STUDENTS);
                break;

            case 2:
                printf("DISPLAY ALL STUDENTS: \n");
                display_all_students(arr_student, NUM_OF_STUDENTS);
                break;
            
            case 3:
                int studentID_search;
                printf("Enter Student ID to search :");
                scanf("%d", &studentID_search);
                search_student(arr_student, NUM_OF_STUDENTS, studentID_search);
                break;

            case 4:
                printf("SORT STUDENTS BY MARKS: \n");
                sort_students(arr_student, NUM_OF_STUDENTS);
                break;
            
            case 5:
                printf("CALCULATE CLASS STATISTICS: \n");
                class_statistics(arr_student, NUM_OF_STUDENTS);
                break;


            case 9:
                exit_program = 1;   // exit condition
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
                
        }

    } while (!exit_program);

    
    return 0;
}


void enter_student_data(struct Student arr[], int size){
    for(int i = 0; i < size; i++){
        printf("PLEASE ENTER DATA FOR STUDENT (%d) : \n", i+1);
        printf("----------------------------\n");
        printf("Enter Student ID: ");
        scanf("%d", &arr[i].student_id);
        // Take Full Name from user (scanf doesn't work here)
        printf("Enter Student Full Name: ");
        scanf(" %49[^\n]", arr[i].full_name);

        // Input Validation for Age and Total Mark
        arr[i].age = input_validation(arr[i].age, 17, 25,
                            "Age", "Age must be between 17 and 25");
        arr[i].total_mark = input_validation(arr[i].total_mark, 0, 400,
                            "Total Mark", "Total Mark must be between 0 and 400");

        /* AVG and Grade will be calculated later */
        arr[i].average = 0.0;
        arr[i].grade = 'F';
    }

    // Calculate average marks for each student
    calculate_average(arr, size, 4);    // Assuming 4 subjects
    // Assign grades based on total marks
    assign_grade(arr, size);
    //Display all entered data for verification
    display_all_students(arr, size);
}

float input_validation(float var, int lower_boundry, int upper_boundry,
                        const char * what_to_enter, const char * boundry_message)
                        {               
    do{
        printf("Enter Student %s (%s): ", what_to_enter, boundry_message);
        scanf("%f", &var);
        if(var < lower_boundry || var > upper_boundry)
            printf("Error: %s \n", boundry_message);
    }while(var < lower_boundry || var > upper_boundry);
    
    return var;
}

void display_all_students(const struct Student arr[], int size)
{
    printf("+----+----------------------+-----+------------+----------+-------+\n");
    printf("| ID | Full Name            | Age | Total Mark | Average  | Grade |\n");
    printf("+----+----------------------+-----+------------+----------+-------+\n");

    for (int i = 0; i < size; i++) {
        printf("| %-2d | %-20s | %-3d | %10.2f | %8.2f |   %c   |\n",
               arr[i].student_id,
               arr[i].full_name,
               arr[i].age,
               arr[i].total_mark,
               arr[i].average,
               (arr[i].grade == '\0') ? '-' : arr[i].grade);
    }

    printf("+----+----------------------+-----+------------+----------+-------+\n");
}

void calculate_average(struct Student arr[], int size, int number_of_subjects){
    // This function calculates the average marks of each student
    for(int i = 0; i < size; i++)
        arr[i].average = (float)arr[i].total_mark / number_of_subjects;
}

float calculate_class_average(const struct Student arr[], int size){
    // This function calculates the class average
    float total = 0.0;
    for(int i = 0; i < size; i++)
        total += arr[i].total_mark;
    
    float class_average = total / size;
    // printf("Class Average: %.2f\n", class_average);
    return class_average;
}

void assign_grade(struct Student arr[], int size){
    // This function assigns grades based on average marks
    for(int i = 0; i < size; i++){
        // Debug: Print the average for each student before assigning grades
        //printf("Student: %s, Average: %.2f\n", arr[i].full_name, arr[i].average);

        if(arr[i].average >= 90)
            arr[i].grade = 'A';
        else if(arr[i].average >= 80)
            arr[i].grade = 'B';
        else if(arr[i].average >= 70)
            arr[i].grade = 'C';
        else if(arr[i].average >= 60)
            arr[i].grade = 'D';
        else
            arr[i].grade = 'F';
    }
}

int search_student(struct Student arr[], int size, int id_search){
    int index = -1;
    bool found = false;
    for(int i = 0 ; i < size ; i++){
        if(arr[i].student_id == id_search){
            found = true;
            index = i;
            break;
        }
    }

    if(found)
        printf("Student Found \n");
    else
        printf("Student Not Found \n");

    return index;
}

void sort_students(struct Student students[], int size){
    // loop to access each student
    for (int step = 0; step < size - 1; step++) {
        // loop to compare students' total_marks
        for (int i = 0; i < size - step - 1; ++i) {
            // compare two adjacent students based on total_mark
            // sort in descending order based on total_mark
            if (students[i].total_mark < students[i + 1].total_mark) {
                // swapping the students' information if the order is wrong
                struct Student temp = students[i];
                students[i] = students[i + 1];
                students[i + 1] = temp;
            }
        }
        // Print sorted students marks (use for loop to display all students not display function) (use ordered 1. , 2. , 3. student name and total mark only) (mention each sorted student by ("sorted student"))
        printf("After step %d:\n", step + 1);
        for (int j = 0; j < size; j++) {
            if (j >= size - step - 1) {
                printf("(Sorted) Student %d: %s - Total Mark: %.2f\n", j + 1, students[j].full_name, students[j].total_mark);
            } else {
                printf("(Unsorted) Student %d: %s - Total Mark: %.2f\n", j + 1, students[j].full_name, students[j].total_mark);
            }
        }
    }
}

void class_statistics(const struct Student arr[], int size){
    /* - Average Total Mark 
       - Highest Total Mark
       - Lowest Total Mark
       - Number of Students Passed (grade D and above)
       - Number of Students Failed (grade F)
       - Number of Students in each Grade Category (A, B, C, D, F)
       - Percentage of Students Passed 
       - Percentage of Students Failed
       - Average Age of Students
       - Print all statistics in a formatted manner
    */
    
    // Average Total Mark
    float class_average = calculate_class_average(arr, size);

    // Highest and Lowest Total Mark (Assuming arr is sorted by total_mark)
    float highest_mark = arr[0].total_mark;     // NOT THE BEST WAY (DEPENDENCY)
    float lowest_mark = arr[size-1].total_mark; // NOT THE BEST WAY (DEPENDENCY)

    // Number of Students Passed and Failed
    // Percentage of Students Passed and Failed
    int passed_count = 0;
    int failed_count = 0;
    for(int i = 0; i < size; i++){
        if(arr[i].grade != 'F')
            passed_count++;
        else
            failed_count++;
    }
    float passed_percentage = ((float)passed_count / size) * 100;
    float failed_percentage = ((float)failed_count / size) * 100;

    // Number of Students in each Grade Category (A, B, C, D, F)
    int grade_A = 0;
    int grade_B = 0;
    int grade_C = 0;
    int grade_D = 0;
    int grade_F = 0;
    for(int i = 0; i < size; i++){
        if(arr[i].grade == 'A')
            grade_A++;
        else if(arr[i].grade == 'B')
            grade_B++;
        else if(arr[i].grade == 'C')
            grade_C++;
        else if(arr[i].grade == 'D')
            grade_D++;
        else
            grade_F++;
    }

    // Average Age of Students
    float total_age = 0.0;
    for(int i = 0; i < size; i++)
        total_age += arr[i].age;    
    float average_age = total_age / size;

    // Print all statistics in a formatted manner
    printf("\nClass Statistics:\n");
    printf("Average Total Mark: %.2f\n", class_average);
    printf("Highest Total Mark: %.2f\n", highest_mark);
    printf("Lowest Total Mark: %.2f\n", lowest_mark);
    printf("Number of Students Passed: %d\n", passed_count);
    printf("Number of Students Failed: %d\n", failed_count);
    printf("Number of Students in each Grade Category :\n");
    printf("\tNumber of Students with Grade (A): %d\n", grade_A);
    printf("\tNumber of Students with Grade (B): %d\n", grade_B);
    printf("\tNumber of Students with Grade (C): %d\n", grade_C);
    printf("\tNumber of Students with Grade (D): %d\n", grade_D);
    printf("\tNumber of Students with Grade (F): %d\n", grade_F);
    printf("Percentage of Students Passed: %.2f%%\n", passed_percentage);
    printf("Percentage of Students Failed: %.2f%%\n", failed_percentage);
    printf("Average Age of Students: %.2f\n", average_age);
}

