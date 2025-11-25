#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "accounts.dat"

typedef struct {
    char acc_no[20];
    char name[50];
    float balance;
} Account;

/* function prototypes */
void createAccount();
void deposit();
void withdraw();
void checkBalance();
void menu();
int accountExists(char acc_no[]);
Account getAccount(char acc_no[]);
void updateAccount(Account updatedAccount);

int main() {
    int choice;

    do {
        menu();
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: checkBalance(); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }

    } while(choice != 0);

    return 0;
}

/* Menu */
void menu() {
    printf("\n===== MINI BANK SYSTEM =====\n");
    printf("1. Create Account\n");
    printf("2. Deposit\n");
    printf("3. Withdraw\n");
    printf("4. Check Balance\n");
    printf("0. Exit\n");
}

/* Create Account */
void createAccount() {
    Account acc;
    FILE *file = fopen(FILE_NAME, "ab+");

    if(file == NULL){
        printf("Error opening file.\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%s", acc.acc_no);

    if (accountExists(acc.acc_no)) {
        printf("Account already exists!\n");
        fclose(file);
        return;
    }

    printf("Enter Name: ");
    getchar();
    fgets(acc.name, 50, stdin);
    acc.name[strcspn(acc.name, "\n")] = 0;

    acc.balance = 0;

    fwrite(&acc, sizeof(Account), 1, file);
    fclose(file);

    printf("✅ Account created successfully!\n");
}

/* Deposit money */
void deposit() {
    char acc_no[20];
    float amount;

    printf("Enter Account Number: ");
    scanf("%s", acc_no);

    if (!accountExists(acc_no)) {
        printf("❌ Account not found!\n");
        return;
    }

    Account acc = getAccount(acc_no);

    printf("Enter amount to deposit: ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("❌ Invalid amount.\n");
        return;
    }

    acc.balance += amount;
    updateAccount(acc);

    printf("✅ Deposit successful. New balance: %.2f\n", acc.balance);
}

/* Withdraw money */
void withdraw() {
    char acc_no[20];
    float amount;

    printf("Enter Account Number: ");
    scanf("%s", acc_no);

    if (!accountExists(acc_no)) {
        printf("❌ Account not found!\n");
        return;
    }

    Account acc = getAccount(acc_no);

    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);

    if (amount <= 0 || amount > acc.balance) {
        printf("❌ Insufficient funds or invalid amount.\n");
        return;
    }

    acc.balance -= amount;
    updateAccount(acc);

    printf("✅ Withdrawal successful. New balance: %.2f\n", acc.balance);
}

/* Check balance */
void checkBalance() {
    char acc_no[20];

    printf("Enter Account Number: ");
    scanf("%s", acc_no);

    if (!accountExists(acc_no)) {
        printf("❌ Account not found!\n");
        return;
    }

    Account acc = getAccount(acc_no);

    printf("\n--- ACCOUNT DETAILS ---\n");
    printf("Account Number: %s\n", acc.acc_no);
    printf("Name: %s\n", acc.name);
    printf("Balance: %.2f\n", acc.balance);
}

/* Check if account exists */
int accountExists(char acc_no[]) {
    FILE *file = fopen(FILE_NAME, "rb");
    Account acc;

    if (file == NULL)
        return 0;

    while (fread(&acc, sizeof(Account), 1, file)) {
        if (strcmp(acc.acc_no, acc_no) == 0) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

/* Get account from file */
Account getAccount(char acc_no[]) {
    FILE *file = fopen(FILE_NAME, "rb");
    Account acc;

    while (fread(&acc, sizeof(Account), 1, file)) {
        if (strcmp(acc.acc_no, acc_no) == 0) {
            fclose(file);
            return acc;
        }
    }

    fclose(file);
    Account empty = {"", "", 0};
    return empty;
}

/* Update account in file */
void updateAccount(Account updatedAccount) {
    FILE *file = fopen(FILE_NAME, "rb+");
    Account acc;

    while (fread(&acc, sizeof(Account), 1, file)) {
        if (strcmp(acc.acc_no, updatedAccount.acc_no) == 0) {
            fseek(file, -sizeof(Account), SEEK_CUR);
            fwrite(&updatedAccount, sizeof(Account), 1, file);
            break;
        }
    }

    fclose(file);
}
