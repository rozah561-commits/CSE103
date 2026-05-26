#include<stdio.h>
#include<string.h>
#include<stdlib.h>

// Define number of employees
#define numEmployees 50
// Structure named "Employee"
struct Employee {
  // Define member variable definitions
  char nameOfEmployee[40];
  int employeeAge;
  float employeeBasicSal;
  float employeeTotalSal;
  float employeeBonus;
};

// function called "emp_bonus()"
void emp_bonus(struct Employee memberObject[]) {
  // Declare variables
  int i;
  float employeeTotalSal;
  // Run a for loop through each employee
  for (i = 0; i < numEmployees; i++) {
    // If emoloyee age is greater than 50
    if (memberObject[i].employeeAge > 50)
      // Add 40 % (0.40) bonus to basic salry
      memberObject[i].employeeBonus = memberObject[i].employeeBasicSal * 0.40;
    else
    // Otherwise, Add 25 % (0.25) bonus to basic salry
      memberObject[i].employeeBonus = memberObject[i].employeeBasicSal * 0.25;
  }
  // Print the name of emolyees entered with their total salaries
  printf("Name of employee is: \t    Total salary of employee is: \n");
  for (i = 0; i < numEmployees; i++) {
    memberObject[i].employeeTotalSal = memberObject[i].employeeBasicSal + memberObject[i].employeeBonus;
    printf("%-30s%8.2f\n", memberObject[i].nameOfEmployee, memberObject[i].employeeTotalSal);
  }
}

// Function called "search_age"
int search_age(char nameOfEmp[]) {
  // Declare variables
  // File pointer variable
  FILE * fptr;
  // variable for name of employee to be searched in the file
  char nameToBeSearched[30];
  // variable for age of employee to be searched in the file
  int searchAge;
  // open file Employee_Data.txt in read mode
  fptr = fopen("Employee_Data.txt", "r");
  // Read file contents and do search
  while (fscanf(fptr, "%s%d", nameToBeSearched, & searchAge) != EOF)
  {
    // If name found in the file
    if (strcmp(nameOfEmp, nameToBeSearched) == 0) {
       // Close the file
      fclose(fptr);
      return searchAge;
    }
  }
  // Close the file
  fclose(fptr);
  return -1;
}

// main function
int main() {
  // Declare variables
  // Structure variable for 50 employees
  struct Employee empLoyed[numEmployees];
  FILE * fptr;
  // Open "Employee_Data.txt" file in write mode
  fptr = fopen("Employee_Data.txt", "w");
  int i;
  char nameToBeSearched[30];
  // Take user input
  for (i = 0; i < numEmployees; i++) {
    printf("Please enter the name, age and basic salary of employee: ");
    scanf("%s%d%f", empLoyed[i].nameOfEmployee, & empLoyed[i].employeeAge, & empLoyed[i].employeeBasicSal);
  }
  // Call the emp_bonus() function
  emp_bonus(empLoyed);
  // If error occurred while opening the file
  if (fptr == NULL)
  {
    // Print an error message
    printf("Can not open file\n");
    exit(1);
  }
  // Write file contents
  for (i = 0; i < numEmployees; i++) {
    fprintf(fptr, "%s %d \n", empLoyed[i].nameOfEmployee, empLoyed[i].employeeAge);
  }
  // Close the file
  fclose(fptr);
  // Take input from user for name and age of employee to be searched
  printf("Please enter the name of employee to search: ");
  scanf("%s", nameToBeSearched);
  // Call "search_age()" function to do search operation in file
  if (search_age(nameToBeSearched) == -1)
    printf("Employee name does not exist in the file");
  else
    printf("Name of employee is: %s and the age of employee is: %d", nameToBeSearched, search_age(nameToBeSearched));
  return 0;
}
