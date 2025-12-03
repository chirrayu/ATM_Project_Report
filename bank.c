#include <stdio.h>

struct Account {
    char name[30];
    long long account_no;
    int balance;
};

struct Account user = {"Chirrayu Sharma", 590026085, 100000};

//all the functions which are used in the code
int login();
int mainmenu();
int Check_balance();
int Deposit();
int Withdraw();
int Show_details();
int exit_screen();

int main()
{
    login();
    return 0;
}

int login()
{
    int cpin = 1230, pin, attempt = 3;

    while (attempt > 0)
    {
        printf("\nPlease enter your PIN: ");
        scanf("%d", &pin);

        if (pin == cpin)
        {
            printf("\nLogin successful! Welcome, user.\n");
            mainmenu();
            return 0;
        }
        else
        {
            attempt--;
            if (attempt > 0)
                printf("\nIncorrect PIN. Attempts left: %d\n", attempt);
            else
            {
                printf("\nToo many incorrect attempts. Exiting...\n");
                exit_screen();
                return 0;
            }
        }
    }
    return 0;
}

//refer to flowchat for working
int mainmenu()
{
    int option, attempt = 3;
    char *option_name[5] = {"Check Balance", "Deposit", "Withdraw", "Account Details", "Exit"};

retry:
    printf("\n==== MAIN MENU ====\n");
    for (int i = 0; i < 5; i++)
        printf("%d. %s\n", i + 1, option_name[i]);

    printf("Enter your choice (1-5): ");
    scanf("%d", &option);

    if (option < 1 || option > 5)
    {
        attempt--;
        if (attempt > 0)
        {
            printf("\nInvalid choice! Attempts left: %d\n", attempt);
            goto retry;
        }
        else
        {
            printf("\nFailed to select correct option.\n");
            exit_screen();
            return 0;
        }
    }

    switch (option)
    {
    case 1:
        Check_balance();
        break;
    case 2:
        Deposit();
        break;
    case 3:
        Withdraw();
        break;
    case 4:
        Show_details();
        break;
    case 5:
        exit_screen();
        break;
    }

    return 0;
}

int Check_balance()
{
    int attempt = 3;
    printf("Your account balance is: $%d\n", user.balance);

retry:
    printf("Would you like to return to main menu? (y/n): ");
    char option;
    scanf(" %c", &option);

    if (attempt >= 0)
    {
        if (option == 'y' || option == 'Y')
            mainmenu();
        else if (option == 'n' || option == 'N')
            exit_screen();
        else
        {
            printf("Please enter y or n: ");
            attempt--;
            goto retry;
        }
    }
    else
    {
        printf("Too many failed attempts. Exiting...\n");
        exit_screen();
    }
    return 0;
}

int Deposit()
{
    int amount;
    char again;

    printf("\nEnter amount to deposit: ");
    scanf("%d", &amount);

    if (amount > 0)
    {
        user.balance += amount;
        printf("\nDeposit successful. New balance: $%d\n", user.balance);
    }
    else
        printf("\nInvalid amount.\n");

ask_menu:
    printf("\nReturn to main menu? (y/n): ");
    scanf(" %c", &again);

    if (again == 'y' || again == 'Y')
    {
        mainmenu();
    }
    else if (again == 'n' || again == 'N')
    {
        exit_screen();
    }
    else
    {
        printf("Invalid choice!\n");
        goto ask_menu;
    }

    return 0;
}

int Withdraw()
{
    int amount;
    char check, again;

    printf("\nEnter amount to withdraw: ");
    scanf("%d", &amount);

    if (amount <= 0)
    {
        printf("\nInvalid amount.\n");
    }
    else if (amount > user.balance)
    {
        printf("\nInsufficient balance!\n");
    }
    else
    {
        user.balance -= amount;
        printf("\nWithdrawal successful. New balance updated.\n");
    }

ask_check:
    printf("\nWould you like to check your balance? (y/n): ");
    scanf(" %c", &check);

    if (check == 'y' || check == 'Y')
    {
        printf("\nCurrent Balance: $%d\n", user.balance);
    }
    else if (check == 'n' || check == 'N')
    {
        goto ask_menu;
    }
    else
    {
        printf("Invalid choice!\n");
        goto ask_check;
    }

ask_menu:
    printf("\nReturn to main menu? (y/n): ");
    scanf(" %c", &again);

    if (again == 'y' || again == 'Y')
    {
        mainmenu();
    }
    else if (again == 'n' || again == 'N')
    {
        exit_screen();
    }
    else
    {
        printf("Invalid choice!\n");
        goto ask_menu;
    }

    return 0;
}

int Show_details()
{
    char again;

    printf("\n===== ACCOUNT DETAILS =====\n");
    printf("Name: %s\n", user.name);
    printf("Account Number: %lld\n", user.account_no);
    printf("Current Balance: $%d\n", user.balance);
    printf("===========================\n");

ask_menu:
    printf("\nReturn to main menu? (y/n): ");
    scanf(" %c", &again);

    if (again == 'y' || again == 'Y')
    {
        mainmenu();
    }
    else if (again == 'n' || again == 'N')
    {
        exit_screen();
    }
    else
    {
        printf("Invalid choice!\n");
        goto ask_menu;
    }

    return 0;
}

int exit_screen()
{
    printf("\nThank you for banking with us!\n");
    return 0;
}