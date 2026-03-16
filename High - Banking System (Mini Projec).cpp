#include <stdio.h>
#include <stdlib.h>

struct Bank {
    float balance;
};

void deposit();
void withdraw();
void balance();

int main() {
    int choice;

    while(1) {
        printf("\n--- Bank Account Management System ---\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Balance Enquiry\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                deposit();
                break;

            case 2:
                withdraw();
                break;

            case 3:
                balance();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}

void deposit() {
    struct Bank b;
    FILE *fp;

    fp = fopen("bank.txt", "rb+");

    if(fp == NULL) {
        fp = fopen("bank.txt", "wb+");
        b.balance = 0;
        fwrite(&b, sizeof(b), 1, fp);
    }

    fread(&b, sizeof(b), 1, fp);

    float amount;
    printf("Enter amount to deposit: ");
    scanf("%f", &amount);

    b.balance += amount;

    rewind(fp);
    fwrite(&b, sizeof(b), 1, fp);

    printf("Deposit successful!\n");

    fclose(fp);
}

void withdraw() {
    struct Bank b;
    FILE *fp;

    fp = fopen("bank.txt", "rb+");

    if(fp == NULL) {
        printf("No account found!\n");
        return;
    }

    fread(&b, sizeof(b), 1, fp);

    float amount;
    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);

    if(amount > b.balance) {
        printf("Insufficient balance!\n");
    } else {
        b.balance -= amount;
        rewind(fp);
        fwrite(&b, sizeof(b), 1, fp);
        printf("Withdrawal successful!\n");
    }

    fclose(fp);
}

void balance() {
    struct Bank b;
    FILE *fp;

    fp = fopen("bank.txt", "rb");

    if(fp == NULL) {
        printf("No account found!\n");
        return;
    }

    fread(&b, sizeof(b), 1, fp);

    printf("Your current balance: %.2f\n", b.balance);

    fclose(fp);
}
