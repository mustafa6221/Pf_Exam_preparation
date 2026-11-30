
#include <stdio.h>

struct order {
    int id;
    char name[50];
    int quantity;
    int price;
    int total;
};

int main() {
    struct order o;
    FILE *fp1, *fp2;

    int n;
    int count = 0;
    int revenue = 0;
    int highest = 0;
    int highest_id = 0;
    float average;

    fp1 = fopen("orders.txt", "a");

    if (fp1 == NULL) {
        printf("File opening error");
        return 1;
    }

    printf("Enter number of new orders: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter Order ID, Item Name, Quantity and Unit Price: ");
        scanf("%d %49s %d %d",
              &o.id, o.name, &o.quantity, &o.price);

        fprintf(fp1, "%d %s %d %d\n",
                o.id, o.name, o.quantity, o.price);
    }

    fclose(fp1);

    fp1 = fopen("orders.txt", "r");
    fp2 = fopen("daily_sales.txt", "w");

    if (fp1 == NULL || fp2 == NULL) {
        printf("File opening error");
        return 1;
    }

    while (fscanf(fp1, "%d %49s %d %d",
                  &o.id, o.name, &o.quantity, &o.price) == 4) {

        o.total = o.quantity * o.price;

        fprintf(fp2, "%d %s %d\n",
                o.id, o.name, o.total);

        revenue = revenue + o.total;
        count++;

        if (o.total > highest) {
            highest = o.total;
            highest_id = o.id;
        }
    }

    fclose(fp1);
    fclose(fp2);

    if (count > 0) {
        average = (float)revenue / count;

        printf("Total orders: %d\n", count);
        printf("Total daily revenue: %d\n", revenue);
        printf("Average order value: %.2f\n", average);
        printf("Highest bill Order ID: %d\n", highest_id);
    }

    return 0;
}
