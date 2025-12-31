#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char name[50];
    int age;
    double value;
} Person;

int main(void)
{
    int n;
    printf("Number of people: ");
    scanf("%d", &n);
    getchar(); // loại bỏ newline

    Person people[n];

    for (int i = 0; i < n; i++)
    {
        printf("Name: ");
        fgets(people[i].name, 50, stdin);
        people[i].name[strcspn(people[i].name, "\n")] = 0; // remove newline

        printf("Age: ");
        scanf("%d", &people[i].age);

        printf("Value: ");
        scanf("%lf", &people[i].value);
        getchar(); // loại bỏ newline
    }

    printf("\nInheritance distribution:\n");
    for (int i = 0; i < n; i++)
    {
        printf("%s, age %d, gets $%.2f\n", people[i].name, people[i].age, people[i].value);
    }

    return 0;
}
