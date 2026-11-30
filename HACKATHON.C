#include <stdio.h>
#include <string.h>
#define MAX 100
struct Expense
{
    char description[50];
    float amount;
    int category;
    int day, month, year;
};
char categoryNames[4][20] = {"Food", "Travel", "Books", "Entertainment"};
void addExpense(struct Expense expenses[], int *count)
{
    int categoryChoice;
    if (*count == MAX)
    {
        printf("Expense list is full.\n");
        return;
    }
    printf("\nEnter description: ");
    scanf(" %49[^\n]", expenses[*count].description);
    printf("Enter amount: ");
    scanf("%f", &expenses[*count].amount);
    printf("Enter date (DD MM YYYY): ");
    scanf("%d %d %d", &expenses[*count].day,
          &expenses[*count].month, &expenses[*count].year);
    printf("1. Food\n2. Travel\n3. Books\n4. Entertainment\n");
    printf("Choose category: ");
    scanf("%d", &categoryChoice);
    if (categoryChoice < 1 || categoryChoice > 4)
    {
        printf("Invalid category.\n");
        return;
    }
    expenses[*count].category = categoryChoice - 1;
    *count = *count + 1;
    printf("Expense added successfully.\n");
}
void viewExpenses(struct Expense expenses[], int count)
{
    struct Expense temp;
    struct Expense sorted[MAX];
    if (count == 0)
    {
        printf("No expenses recorded.\n");
        return;
    }
    for (int i = 0; i < count; i++)
        sorted[i] = expenses[i];
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (sorted[j].amount < sorted[j + 1].amount)
            {
                temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }
    printf("\nDate        Description          Category       Amount\n");
    for (int i = 0; i < count; i++)
    {
        printf("%02d/%02d/%04d  %-20s %-14s %.2f\n",
               sorted[i].day, sorted[i].month, sorted[i].year,
               sorted[i].description,
               categoryNames[sorted[i].category],
               sorted[i].amount);
    }
}
void searchExpenses(struct Expense expenses[], int count, int monthOnly)
{
    int day = 0, month, year;
    int found = 0;
    float total = 0;
    if (monthOnly == 1)
    {
        printf("Enter month and year: ");
        scanf("%d %d", &month, &year);
    }
    else
    {
        printf("Enter day, month and year: ");
        scanf("%d %d %d", &day, &month, &year);
    }
    for (int i = 0; i < count; i++)
    {
        if (expenses[i].month == month && expenses[i].year == year)
        {
            if (monthOnly == 1 || expenses[i].day == day)
            {
                printf("%s - %s - %.2f\n",
                       expenses[i].description,
                       categoryNames[expenses[i].category],
                       expenses[i].amount);
                total = total + expenses[i].amount;
                found = 1;
            }
        }
    }
    if (found == 1)
        printf("Total: %.2f\n", total);
    else
        printf("No matching expenses found.\n");
}
void showSummary(struct Expense expenses[], int count, float budget)
{
    float total = 0;
    float categoryTotal[4] = {0, 0, 0, 0};
    int highest = 0;
    for (int i = 0; i < count; i++)
    {
        total = total + expenses[i].amount;
        categoryTotal[expenses[i].category] =
            categoryTotal[expenses[i].category] + expenses[i].amount;
    }
    for (int i = 1; i < 4; i++)
    {
        if (categoryTotal[i] > categoryTotal[highest])
            highest = i;
    }
    printf("\nMonthly Budget: %.2f\n", budget);
    printf("Total Spent: %.2f\n", total);
    printf("Remaining: %.2f\n", budget - total);
    for (int i = 0; i < 4; i++)
        printf("%s: %.2f\n", categoryNames[i], categoryTotal[i]);
    if (count > 0)
        printf("Highest Spending: %s\n", categoryNames[highest]);
    if (total > budget)
        printf("Warning: Budget exceeded!\n");
    else if (total >= budget * 0.9)
        printf("Caution: Almost 90 percent of budget used.\n");
    else
        printf("You are within budget.\n");
}
void saveData(struct Expense expenses[], int count, float budget)
{
    FILE *file = fopen("expenses.txt", "w");
    if (file == NULL)
    {
        printf("File could not be opened.\n");
        return;
    }
    fprintf(file, "%.2f\n", budget);
    for (int i = 0; i < count; i++)
    {
        fprintf(file, "%d %.2f %d %d %d %s\n",
                expenses[i].category, expenses[i].amount,
                expenses[i].day, expenses[i].month, expenses[i].year,
                expenses[i].description);
    }
    fclose(file);
    printf("Data saved.\n");
}
int main()
{
    struct Expense expenses[MAX];
    int count = 0;
    int choice;
    float budget;
    printf("===== PERSONAL EXPENSE TRACKER =====\n");
    printf("Enter monthly budget: ");
    scanf("%f", &budget);
    do
    {
        printf("\n1. Add Expense\n");
        printf("2. View All Expenses\n");
        printf("3. Search By Date\n");
        printf("4. Search By Month\n");
        printf("5. Show Summary\n");
        printf("6. Change Budget\n");
                printf("7. Save Data\n");
        printf("8. Clear Data\n");
        printf("9. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
            case 1:
                addExpense(expenses, &count);
                break;
            case 2:
                viewExpenses(expenses, count);
                break;
            case 3:
                searchExpenses(expenses, count, 0);
                break;
            case 4:
                searchExpenses(expenses, count, 1);
                break;
            case 5:
                showSummary(expenses, count, budget);
                break;
            case 6:
                printf("Enter new budget: ");
                scanf("%f", &budget);
                break;
            case 7:
                saveData(expenses, count, budget);
                break;
            case 8:
                count = 0;
                remove("expenses.txt");
                printf("All data cleared.\n");
                break;
            case 9:
                saveData(expenses, count, budget);
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 9);
    return 0;
}
