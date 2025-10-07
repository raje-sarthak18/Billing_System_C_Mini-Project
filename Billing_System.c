#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITEMS 100

struct Item
{
    char name[50];
    int rate;
    int discount;
};

void addItem()
{
    char username[20], password[20];

    printf("\nEnter Username: ");
    scanf("%s", username);
    printf("Enter Password: ");
    scanf("%s", password);

    if (strcmp(username, "Admin") != 0 || strcmp(password, "Admin@123") != 0)
    {
        printf("Invalid credentials! Access Denied.\n");
        return;
    }

    FILE *fp = fopen("items.txt", "a");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    struct Item newItem;
    int n;
    printf("How many items do you want to add? ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        printf("\nEnter Item Name: ");
        scanf("%s", newItem.name);
        printf("Enter Rate: ");
        scanf("%d", &newItem.rate);
        printf("Enter Discount (in %%): ");
        scanf("%d", &newItem.discount);

        fprintf(fp, "%s %d %d\n", newItem.name, newItem.rate, newItem.discount);
    }

    fclose(fp);
    printf("\n Items added successfully and saved to file!\n");
}

int loadItems(struct Item items[])
{

    char *defaultNames[] = {"Oil", "Sweets", "Soaps", "Dal", "DryFruits", "Honey"};
    int defaultRates[] = {1600, 600, 60, 300, 900, 450};
    int defaultDiscounts[] = {10, 5, 2, 5, 10, 15};

    int count = 0;
    for (int i = 0; i < 6; i++)
    {
        strcpy(items[count].name, defaultNames[i]);
        items[count].rate = defaultRates[i];
        items[count].discount = defaultDiscounts[i];
        count++;
    }

    FILE *fp = fopen("items.txt", "r");
    if (fp != NULL)
    {
        int loaded = 0;
        while (fscanf(fp, "%s %d %d", items[count].name, &items[count].rate, &items[count].discount) == 3)
        {
            count++;
            loaded++;
        }
        fclose(fp);
        if (loaded > 0)
            printf("\n %d custom item(s) loaded successfully from file!\n", loaded);
        else
            printf("\n No custom items found in file.\n");
    }
    else
    {
        printf("\n No saved item file found (items.txt).\n");
    }

    return count;
}

void startBilling(struct Item items[], int itemCount)
{
    int item_list[100], qty_list[100];
    int count = 0, s = 1;
    float total = 0;
    char ch;

    while (1)
    {
        printf("\n         Product List\n");
        for (int i = 0; i < itemCount; i++)
        {
            printf("    %d. %-12s  Rs.%d  (Discount: %d%%)\n", i + 1, items[i].name, items[i].rate, items[i].discount);
        }

        int item_num, qty;
        printf("Enter item number :- ");
        scanf("%d", &item_num);

        if (item_num < 1 || item_num > itemCount)
        {
            printf("Invalid item number! Please choose between 1 and %d.\n", itemCount);
            continue;
        }

        printf("Enter Quantity :- ");
        scanf("%d", &qty);

        if (qty <= 0)
        {
            printf("Quantity must be greater than 0.\n");
            continue;
        }

        item_list[count] = item_num - 1;
        qty_list[count] = qty;
        count++;

        printf("Do you want to continue (y/n) :- ");
        scanf(" %c", &ch);
        if (ch == 'n' || ch == 'N')
            break;
    }

    printf("---------------------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("|%-20s|%-20s|%-20s|%-20s|%-20s|%-20s|%-20s|\n",
           "Sr.no", "Item", "Quantity", "Rate", "Before_Discount", "Discount", "Amount");

    for (int i = 0; i < count; i++)
    {
        int code = item_list[i];
        int qty = qty_list[i];
        float before_discount = qty * items[code].rate;
        float discount_amount = (items[code].discount / 100.0) * before_discount;
        float final_amount = before_discount - discount_amount;

        printf("---------------------------------------------------------------------------------------------------------------------------------------------------\n");
        printf("|%-20d|%-20s|%-20d|%-20d|%-20.2f|%-20d|%-20.2f|\n",
               s, items[code].name, qty, items[code].rate, before_discount, items[code].discount, final_amount);

        total += final_amount;
        s++;
    }

    printf("---------------------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("|    Total Amount %121.2f        |\n", total);
    printf("---------------------------------------------------------------------------------------------------------------------------------------------------\n");

    printf("\nThank You !!!\nvisit again ...\n");
}

int main()
{
    struct Item items[MAX_ITEMS];
    int choice, itemCount;

    while (1)
    {
        printf("\n================ BILLING SYSTEM ================\n");
        printf("1. Add Item (Admin only)\n");
        printf("2. Start Billing\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            addItem();
        }
        else if (choice == 2)
        {
            itemCount = loadItems(items);
            startBilling(items, itemCount);
        }
        else if (choice == 3)
        {
            printf("\nExiting... Goodbye!\n");
            break;
        }
        else
        {
            printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
