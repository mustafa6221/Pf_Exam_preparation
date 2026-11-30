#include<stdio.h>

struct student {
    int id;
    char name[50];
    int priority;
    int time;
};

int main()
{
    struct student s;
    FILE *fp, *fp2;
    int total_p=0;
    int urgent_p=0;
    float avg;
    int total_t=0;

    fp = fopen("patient.txt", "r");

    if(fp == NULL) {
        printf("File is empty\n");
        return 1;
    }

    fp2 = fopen("Urgent.txt", "w");

    if(fp2 == NULL) {
        fclose(fp);
        return 1;
    }

    while(fscanf(fp, "%d %s %d %d", &s.id, s.name, &s.priority, &s.time) == 4) {
        printf("%d %s %d %d\n", s.id, s.name, s.priority, s.time);
        total_p++;
        total_t=total_t+s.time;

        if(s.priority == 1 || s.time > 60) {
            fprintf(fp2, "%d %s %d %d\n", s.id, s.name, s.priority, s.time);
            urgent_p++;
        }
    }
    
    fclose(fp);
    fclose(fp2);
    printf("============================URGENT PATIENTS============================\n");
    fp2 = fopen("Urgent.txt", "r");
    while(fscanf(fp2, "%d %s %d %d", &s.id, s.name, &s.priority, &s.time) == 4) {
        printf("%d %s %d %d\n", s.id, s.name, s.priority, s.time);

    }
    fclose(fp2);
    avg=(float)total_t/total_p;
    printf("TOTAL PATIENTS:%d\n",total_p);
    printf("URGENT PATIENTS:%d\n",urgent_p);
    printf("Average Time: %.2f",avg);

}