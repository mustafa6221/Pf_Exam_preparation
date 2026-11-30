#include<stdio.h>

struct inventory{
    int id[50];
    int sold_id[50];
    char name[50][50];
    int quantity[50];
    int price[50];
    int sold_quantity[50];
    int new_quantity[50];
};

int main(){

    struct inventory item;

    int revenue = 0;
    int i = 0;
    int j = 0;
    int lowest;

    FILE *fp, *fp1, *fp2;

    fp = fopen("inventory.txt", "r");
    fp1 = fopen("sales.txt", "r");
    fp2 = fopen("updated_inventory.txt", "w");

    if(fp == NULL || fp1 == NULL || fp2 == NULL){
        printf("File opening error.");
        return 1;
    }

    while(fscanf(fp,"%d %49s %d %d",
        &item.id[i], item.name[i],
        &item.quantity[i], &item.price[i]) == 4){
        i++;
    }

    while(fscanf(fp1,"%d %d",
        &item.sold_id[j], &item.sold_quantity[j]) == 2){
        j++;
    }

    for(int f = 0; f < i; f++){
        item.new_quantity[f] = item.quantity[f];
    }

    for(int f = 0; f < i; f++){

        for(int h = 0; h < j; h++){

            if(item.id[f] == item.sold_id[h]){

                if(item.new_quantity[f] >= item.sold_quantity[h]){

                    item.new_quantity[f] = item.new_quantity[f] - item.sold_quantity[h];

                    revenue = revenue + item.price[f] * item.sold_quantity[h];

                }
                else{
                    printf("Insufficient stock for %s\n", item.name[f]);
                }
            }
        }
    }

    for(int f = 0; f < i; f++){

        fprintf(fp2,"%d %s %d %d\n",
            item.id[f], item.name[f],
            item.new_quantity[f], item.price[f]);
    }

    if(i > 0){

        lowest = item.new_quantity[0];

        for(int f = 1; f < i; f++){

            if(item.new_quantity[f] < lowest){
                lowest = item.new_quantity[f];
            }
        }

        printf("\nProducts with lowest stock:\n");

        for(int f = 0; f < i; f++){

            if(item.new_quantity[f] == lowest){
                printf("%s - %d units\n", item.name[f], lowest);
            }
        }
    }

    printf("\nTotal revenue: %d\n", revenue);

    fclose(fp);
    fclose(fp1);
    fclose(fp2);

    return 0;
}