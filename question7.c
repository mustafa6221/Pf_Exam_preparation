#include<stdio.h>
#include<string.h>

struct login{
    char name[50][50];
    int failed[50];
};

int main()
{
    struct login l={0};
    FILE *fp1,*fp2;

    char username[50];
    char status[50];

    int i=0;
    int success=0,fail=0;
    int found;

    fp1=fopen("login_logs.txt","r");
    fp2=fopen("suspicious_users.txt","w");

    if(fp1==NULL || fp2==NULL){
        printf("File opening error");
        return 1;
    }

    while(fscanf(fp1,"%49s %49s",username,status)==2){

        found=0;

        for(int k=0;k<i;k++){
            if(strcmp(l.name[k],username)==0){
                found=1;
                break;
            }
        }

        if(found==0){
            strcpy(l.name[i],username);
            l.failed[i]=0;
            i++;
        }

        if(strcmp(status,"SUCCESS")==0){
            success++;
        }
        else if(strcmp(status,"FAIL")==0){
            fail++;

            for(int k=0;k<i;k++){
                if(strcmp(l.name[k],username)==0){
                    l.failed[k]++;
                    break;
                }
            }
        }
    }

    int highest=l.failed[0];
    int id=0;

    for(int k=0;k<i;k++){

        if(l.failed[k]>=3){
            fprintf(fp2,"%s %d\n",l.name[k],l.failed[k]);
        }

        if(l.failed[k]>highest){
            highest=l.failed[k];
            id=k;
        }
    }

    printf("Total successful attempts: %d\n",success);
    printf("Total failed attempts: %d\n",fail);
    printf("Total unique users: %d\n",i);
    printf("Highest failed attempts: %s (%d)\n",
        l.name[id],highest);

    fclose(fp1);
    fclose(fp2);

    return 0;
}