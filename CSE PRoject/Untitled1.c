#include <stdio.h>
struct student
{
   char name[50];
   int roll;
};
int main(){
    struct student stud1[5], stud2[5];
    FILE *fptr;
    int i;

    fptr = fopen("file.txt","w");
    for(i = 0; i < 2; ++i)
    {
        fflush(stdin);
        printf("Enter Name: ");
        gets(stud1[i].name);

        printf("Enter Roll: ");
        scanf("%d", &stud1[i].roll);
    }

    fwrite(stud1, sizeof(stud1), 1, fptr);
    fclose(fptr);

    fptr = fopen("file.txt", "r");
    fread(stud2, sizeof(stud2), 1, fptr);
    for(i = 0; i < 2; ++i)
    {
        printf("\nRoll_no: %d    Name: %s\n", stud2[i].roll,stud2[i].name);
    }
    fclose(fptr);
}




