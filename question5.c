#include<stdio.h>

int main()
{
    FILE *fp1, *fp2;
    char vote;
    int count_A=0, count_B=0, count_C=0;
    int invalid=0, total_valid=0;
    int highest;

    fp1=fopen("votes.txt","r");
    fp2=fopen("election_results.txt","w");

    if(fp1==NULL || fp2==NULL){
        printf("File opening error");
        return 1;
    }

    while(fscanf(fp1," %c",&vote)==1){

        if(vote=='A'){
            count_A++;
        }
        else if(vote=='B'){
            count_B++;
        }
        else if(vote=='C'){
            count_C++;
        }
        else{
            invalid++;
        }
    }

    total_valid=count_A+count_B+count_C;

    fprintf(fp2,"Candidate A: %d\n",count_A);
    fprintf(fp2,"Candidate B: %d\n",count_B);
    fprintf(fp2,"Candidate C: %d\n",count_C);
    fprintf(fp2,"Total valid votes: %d\n",total_valid);
    fprintf(fp2,"Total invalid votes: %d\n",invalid);

    highest=count_A;

    if(count_B>highest){
        highest=count_B;
    }

    if(count_C>highest){
        highest=count_C;
    }

    if((count_A==highest && count_B==highest) ||
       (count_A==highest && count_C==highest) ||
       (count_B==highest && count_C==highest)){

        fprintf(fp2,"Winner: ELECTION TIED\n");
    }
    else if(count_A==highest){
        fprintf(fp2,"Winner: Candidate A\n");
    }
    else if(count_B==highest){
        fprintf(fp2,"Winner: Candidate B\n");
    }
    else{
        fprintf(fp2,"Winner: Candidate C\n");
    }

    fclose(fp1);
    fclose(fp2);

    return 0;
}