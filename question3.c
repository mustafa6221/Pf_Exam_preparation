#include<stdio.h>
#include<string.h>
struct student{
    int t_id[50];
    int l_id[50];
    int marks[50];
    int lab_marks[50];
    int combine[50];
    char result[50][50];
};
int main()
{
    struct student s;
    FILE *fp1,*fp2;
    FILE *fp3;
    int i=0;
    int j=0;
    int t_pass=0,t_fail=0;

    fp1=fopen("theory.txt","r");
    fp2=fopen("lab.txt","r");
    fp3=fopen("final_result.txt","w");
    if(fp1==NULL||fp2==NULL||fp3==NULL){
        printf("File is empty");
        return 1;
    }
    while(fscanf(fp1,"%d %d",&s.t_id[i],&s.marks[i])==2){
        i++;
    }
    while(fscanf(fp2,"%d %d",&s.l_id[j],&s.lab_marks[j])==2){
        j++;
    }
    for(int k=0; k<i; k++){
        for (int l = 0; l < j; l++)
        {
            if(s.t_id[k]==s.l_id[l]){

                s.combine[k]=s.lab_marks[l]+s.marks[k];
            
            
            if(s.marks[k]>=20&&s.lab_marks[l]>=10&&s.combine[k]>=40){
               strcpy(s.result[k],"PASS");
               t_pass++;
            }else{
                strcpy(s.result[k],"FAIL");
                t_fail++;
            }
            
            fprintf(fp3,"%d %d %d %d %s\n",s.t_id[k],s.marks[k],s.lab_marks[l],s.combine[k],s.result[k]);
        }
    }
    }
    int highest = s.combine[0];
     int id=s.t_id[0];
    for(int f=0; f<i; f++){
        if(highest<s.combine[f]){
            highest = s.combine[f];
            id=s.t_id[f];
        }
    }
    printf("roll number:%d\n",id);
    printf("Highest :%d\n",highest);
    printf("Total pass:%d\n",t_pass);
    printf("Total fail:%d\n",t_fail);
    fclose(fp1);
    fclose(fp2);
    fclose(fp3);
}
