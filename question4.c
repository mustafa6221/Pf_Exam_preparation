#include<stdio.h>
struct book{
    int id[50];
    char name [100][100];
    int due[50];
    int return_day[50];
    int late_d[50];
    int late_id[50];
    int fine[50];

};
int main()
{
    struct book b={0};
    int late=0;
    int total=0;
    FILE*fp1,*fp2,*fp3;
    fp1=fopen("book_return.txt", "r");
    fp2=fopen("fine_report.txt","w");
    if(fp1==NULL&&fp2==NULL){
        printf("File is empty");
    }
    int i=0;
    while(fscanf(fp1,"%d %s %d %d",&b.id[i],b.name[i],&b.due[i],&b.return_day[i])==4){
        i++;
    }
    for(int k=0; k<i; k++){
        if(b.return_day[k]>b.due[k]){

            b.late_d[k]=b.return_day[k]-b.due[k];
            b.fine[k]=b.late_d[k]*20;
            late++;
            fprintf(fp2,"%d %s %d %d\n",b.id[k],b.name[k],b.late_d[k],b.fine[k]);
        }
    }
    int highest = b.fine[0];
    int id=b.id[0];
    for(int f=0; f<i;f++){
        total=total+b.fine[f];
        if(b.fine[f]>highest){
            highest = b.fine[f];
            id = b.id[f];
        }

    }
    fclose(fp1);
    fclose(fp2);
    printf("Totla book returned:%d\n",i);
    printf("Late returns :%d\n",late);
    printf("Highest fine :%d\n",highest);
    printf("id:%d\n",id);

    

}