#include <stdio.h>
 
int main() {
 
    int number, hours;
    float salary_hour, total_salary;
    
    scanf("%d", &number);
    scanf("%d", &hours);
    scanf("%f", &salary_hour);
    
    total_salary = salary_hour*hours;
    
    printf("NUMBER = %d", number);
    printf("\nSALARY = U$ %.2f", total_salary);
 
    return 0;
}