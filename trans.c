#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <time.h>

#define MAX_ACCOUNTS 100
#define ACCOUNTS_FILE "accounts.txt"
#define TRANSACTIONS_FILE "transactions.txt"
#define OVERDRAFT_LIMIT -500.00   // allowed overdraft limit

struct clientData
{
    unsigned int acctNum;
    char lastName[15];
    char firstName[10];
    double balance;
};

// ── Prototypes ──────────────────────────────────────────
int      login();
unsigned int enterChoice();

void displayAll();
void addAccount();
void updateAccount();
void deleteAccount();
void searchAccount();
void sortAccounts();
void summaryReport();

// helpers
int  loadAccounts(struct clientData arr[], int *count);
void saveAccounts(struct clientData arr[], int count);
void logTransaction(unsigned int acctNum, const char *type, double amount, double newBal);
int  accountExists(struct clientData arr[], int count, unsigned int acctNum);
void clearInputBuffer();

// ════════════════════════════════════════════════════════
int main()
{
    unsigned int choice;

    if (!login())
        return 0;

    while ((choice = enterChoice()) != 8)
    {
        switch (choice)
        {
        case 1: displayAll();     break;
        case 2: updateAccount();  break;
        case 3: addAccount();     break;
        case 4: deleteAccount();  break;
        case 5: searchAccount();  break;
        case 6: sortAccounts();   break;
        case 7: summaryReport();  break;
        default: printf("❌ Invalid choice. Try again.\n");
        }
    }

    printf("\nProgram closed. Goodbye!\n");
    return 0;
}

// ════════════════════════════════════════════════════════
// LOGIN
// ════════════════════════════════════════════════════════
int login()
{
    char user[20], pass[20], ch;
    int i = 0;

    printf("╔══════════════════╗\n");
    printf("║   BANK SYSTEM    ║\n");
    printf("╚══════════════════╝\n");
    printf("Username: ");
    scanf("%19s", user);

    printf("Password: ");
    while (1)
    {
        ch = getch();
        if (ch == 13) { pass[i] = '\0'; break; }
        if (ch == 8 && i > 0) { i--; printf("\b \b"); continue; }  // backspace support
        pass[i++] = ch;
        printf("*");
    }
    printf("\n");

    if (strcmp(user, "admin") == 0 && strcmp(pass, "1234") == 0)
    {
        printf("✅ Login successful! Welcome, %s.\n", user);
        return 1;
    }

    printf("❌ Login failed. Invalid credentials.\n");
    return 0;
}

// ════════════════════════════════════════════════════════
// MENU
// ════════════════════════════════════════════════════════
unsigned int enterChoice()
{
    unsigned int choice;

    printf("\n╔══════════════════════════╗\n");
    printf("║         MENU             ║\n");
    printf("╠══════════════════════════╣\n");
    printf("║ 1. Display all accounts  ║\n");
    printf("║ 2. Update balance        ║\n");
    printf("║ 3. Add account           ║\n");
    printf("║ 4. Delete account        ║\n");
    printf("║ 5. Search account        ║\n");
    printf("║ 6. Sort accounts         ║\n");
    printf("║ 7. Summary report        ║\n");
    printf("║ 8. Exit                  ║\n");
    printf("╚══════════════════════════╝\n");
    printf("Choice: ");

    if (scanf("%u", &choice) != 1)
    {
        clearInputBuffer();
        return 0;
    }
    return choice;
}

// ════════════════════════════════════════════════════════
// HELPER: Load all accounts into array
// ════════════════════════════════════════════════════════
int loadAccounts(struct clientData arr[], int *count)
{
    FILE *fp = fopen(ACCOUNTS_FILE, "r");
    *count = 0;

    if (!fp)
    {
        // File doesn't exist yet — that's okay
        return 1;
    }

    while (*count < MAX_ACCOUNTS &&
           fscanf(fp, "%u %14s %9s %lf",
                  &arr[*count].acctNum,
                  arr[*count].lastName,
                  arr[*count].firstName,
                  &arr[*count].balance) == 4)
    {
        (*count)++;
    }

    fclose(fp);
    return 1;
}

// ════════════════════════════════════════════════════════
// HELPER: Save array back to file
// ════════════════════════════════════════════════════════
void saveAccounts(struct clientData arr[], int count)
{
    FILE *fp = fopen(ACCOUNTS_FILE, "w");
    if (!fp) { printf("❌ Error: Cannot write to file.\n"); return; }

    for (int i = 0; i < count; i++)
        fprintf(fp, "%u %s %s %.2f\n",
                arr[i].acctNum, arr[i].lastName,
                arr[i].firstName, arr[i].balance);

    fclose(fp);
}

// ════════════════════════════════════════════════════════
// HELPER: Log transaction with timestamp
// ════════════════════════════════════════════════════════
void logTransaction(unsigned int acctNum, const char *type, double amount, double newBal)
{
    FILE *fp = fopen(TRANSACTIONS_FILE, "a");
    if (!fp) return;

    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    char timeStr[25];
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", tm_info);

    fprintf(fp, "[%s] AcctNum: %u | Type: %-10s | Amount: %+.2f | NewBalance: %.2f\n",
            timeStr, acctNum, type, amount, newBal);

    fclose(fp);
}

// ════════════════════════════════════════════════════════
// HELPER: Check duplicate account number
// ════════════════════════════════════════════════════════
int accountExists(struct clientData arr[], int count, unsigned int acctNum)
{
    for (int i = 0; i < count; i++)
        if (arr[i].acctNum == acctNum) return i;
    return -1;
}

// ════════════════════════════════════════════════════════
// HELPER: Clear input buffer
// ════════════════════════════════════════════════════════
void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// ════════════════════════════════════════════════════════
// 1. DISPLAY ALL
// ════════════════════════════════════════════════════════
void displayAll()
{
    struct clientData arr[MAX_ACCOUNTS];
    int count = 0;
    loadAccounts(arr, &count);

    if (count == 0)
    {
        printf("⚠️  No accounts found.\n");
        return;
    }

    printf("\n%-6s %-15s %-12s %10s\n", "Acct", "LastName", "FirstName", "Balance");
    printf("─────────────────────────────────────────────\n");

    for (int i = 0; i < count; i++)
    {
        printf("%-6u %-15s %-12s %10.2f",
               arr[i].acctNum, arr[i].lastName,
               arr[i].firstName, arr[i].balance);

        if (arr[i].balance < 0)
            printf("  ⚠️ OVERDRAFT");

        printf("\n");
    }

    printf("─────────────────────────────────────────────\n");
    printf("Total accounts: %d\n", count);
}

// ════════════════════════════════════════════════════════
// 2. UPDATE BALANCE
// ════════════════════════════════════════════════════════
void updateAccount()
{
    struct clientData arr[MAX_ACCOUNTS];
    int count = 0;
    loadAccounts(arr, &count);

    unsigned int acc;
    double amt;

    printf("Enter account number: ");
    if (scanf("%u", &acc) != 1) { clearInputBuffer(); printf("❌ Invalid input.\n"); return; }

    int idx = accountExists(arr, count, acc);
    if (idx == -1) { printf("❌ Account not found.\n"); return; }

    printf("Current balance: %.2f\n", arr[idx].balance);
    printf("Enter amount (+ deposit / - withdraw): ");
    if (scanf("%lf", &amt) != 1) { clearInputBuffer(); printf("❌ Invalid amount.\n"); return; }

    double newBal = arr[idx].balance + amt;

    // ── Overdraft warning ──────────────────────────────
    if (newBal < 0)
    {
        if (newBal < OVERDRAFT_LIMIT)
        {
            printf("❌ Transaction rejected! Would exceed overdraft limit (%.2f).\n", OVERDRAFT_LIMIT);
            return;
        }
        printf("⚠️  WARNING: Account will go into overdraft (%.2f). Proceed? (y/n): ", newBal);
        char confirm;
        scanf(" %c", &confirm);
        if (confirm != 'y' && confirm != 'Y')
        {
            printf("Transaction cancelled.\n");
            return;
        }
    }

    arr[idx].balance = newBal;
    saveAccounts(arr, count);

    const char *txType = (amt >= 0) ? "DEPOSIT" : "WITHDRAW";
    logTransaction(acc, txType, amt, newBal);

    printf("✅ Updated. New balance: %.2f\n", newBal);
    if (newBal < 0) printf("⚠️  Account is in overdraft!\n");
}

// ════════════════════════════════════════════════════════
// 3. ADD ACCOUNT
// ════════════════════════════════════════════════════════
void addAccount()
{
    struct clientData arr[MAX_ACCOUNTS];
    int count = 0;
    loadAccounts(arr, &count);

    if (count >= MAX_ACCOUNTS)
    {
        printf("❌ Maximum account limit (%d) reached.\n", MAX_ACCOUNTS);
        return;
    }

    struct clientData c;

    printf("Enter account number: ");
    if (scanf("%u", &c.acctNum) != 1 || c.acctNum == 0)
    {
        clearInputBuffer();
        printf("❌ Invalid account number.\n");
        return;
    }

    // ── Duplicate check ────────────────────────────────
    if (accountExists(arr, count, c.acctNum) != -1)
    {
        printf("❌ Account number %u already exists.\n", c.acctNum);
        return;
    }

    printf("Last name: ");
    if (scanf("%14s", c.lastName) != 1) { clearInputBuffer(); printf("❌ Invalid input.\n"); return; }

    printf("First name: ");
    if (scanf("%9s", c.firstName) != 1) { clearInputBuffer(); printf("❌ Invalid input.\n"); return; }

    printf("Opening balance: ");
    if (scanf("%lf", &c.balance) != 1) { clearInputBuffer(); printf("❌ Invalid balance.\n"); return; }

    if (c.balance < 0)
    {
        printf("⚠️  Warning: Opening with negative balance.\n");
    }

    arr[count++] = c;
    saveAccounts(arr, count);
    logTransaction(c.acctNum, "OPEN", c.balance, c.balance);

    printf("✅ Account %u created successfully.\n", c.acctNum);
}

// ════════════════════════════════════════════════════════
// 4. DELETE ACCOUNT
// ════════════════════════════════════════════════════════
void deleteAccount()
{
    struct clientData arr[MAX_ACCOUNTS];
    int count = 0;
    loadAccounts(arr, &count);

    unsigned int acc;
    printf("Enter account number: ");
    if (scanf("%u", &acc) != 1) { clearInputBuffer(); printf("❌ Invalid input.\n"); return; }

    int idx = accountExists(arr, count, acc);
    if (idx == -1) { printf("❌ Account not found.\n"); return; }

    printf("Delete account %u (%s %s, Balance: %.2f)? (y/n): ",
           arr[idx].acctNum, arr[idx].firstName, arr[idx].lastName, arr[idx].balance);

    char confirm;
    scanf(" %c", &confirm);
    if (confirm != 'y' && confirm != 'Y')
    {
        printf("Deletion cancelled.\n");
        return;
    }

    logTransaction(acc, "CLOSE", 0, arr[idx].balance);

    // Shift array
    for (int i = idx; i < count - 1; i++)
        arr[i] = arr[i + 1];
    count--;

    saveAccounts(arr, count);
    printf("✅ Account %u deleted.\n", acc);
}

// ════════════════════════════════════════════════════════
// 5. SEARCH ACCOUNT
// ════════════════════════════════════════════════════════
void searchAccount()
{
    struct clientData arr[MAX_ACCOUNTS];
    int count = 0;
    loadAccounts(arr, &count);

    unsigned int acc;
    printf("Enter account number: ");
    if (scanf("%u", &acc) != 1) { clearInputBuffer(); printf("❌ Invalid input.\n"); return; }

    int idx = accountExists(arr, count, acc);
    if (idx == -1) { printf("❌ Account not found.\n"); return; }

    printf("\n┌─────────────────────────┐\n");
    printf("│  Account   : %-10u │\n", arr[idx].acctNum);
    printf("│  Name      : %s %s\n",   arr[idx].firstName, arr[idx].lastName);
    printf("│  Balance   : %-10.2f │\n", arr[idx].balance);
    if (arr[idx].balance < 0)
        printf("│  Status    : ⚠️ OVERDRAFT  │\n");
    else
        printf("│  Status    : ✅ Good        │\n");
    printf("└─────────────────────────┘\n");
}

// ════════════════════════════════════════════════════════
// 6. SORT ACCOUNTS
// ════════════════════════════════════════════════════════
void sortAccounts()
{
    struct clientData arr[MAX_ACCOUNTS];
    int count = 0;
    loadAccounts(arr, &count);

    if (count == 0) { printf("⚠️  No accounts to sort.\n"); return; }

    printf("Sort by:\n");
    printf("  1. Account number\n");
    printf("  2. Last name\n");
    printf("  3. Balance (high to low)\n");
    printf("Choice: ");

    int opt;
    if (scanf("%d", &opt) != 1) { clearInputBuffer(); printf("❌ Invalid.\n"); return; }

    // Bubble sort
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            int swap = 0;
            if (opt == 1 && arr[j].acctNum > arr[j+1].acctNum) swap = 1;
            if (opt == 2 && strcmp(arr[j].lastName, arr[j+1].lastName) > 0) swap = 1;
            if (opt == 3 && arr[j].balance < arr[j+1].balance) swap = 1;

            if (swap)
            {
                struct clientData tmp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = tmp;
            }
        }
    }

    saveAccounts(arr, count);
    printf("✅ Accounts sorted.\n");
    displayAll();
}

// ════════════════════════════════════════════════════════
// 7. SUMMARY REPORT
// ════════════════════════════════════════════════════════
void summaryReport()
{
    struct clientData arr[MAX_ACCOUNTS];
    int count = 0;
    loadAccounts(arr, &count);

    if (count == 0) { printf("⚠️  No accounts found.\n"); return; }

    double total = 0, highest = arr[0].balance, lowest = arr[0].balance;
    int overdraftCount = 0;
    int highIdx = 0, lowIdx = 0;

    for (int i = 0; i < count; i++)
    {
        total += arr[i].balance;
        if (arr[i].balance > highest) { highest = arr[i].balance; highIdx = i; }
        if (arr[i].balance < lowest)  { lowest  = arr[i].balance; lowIdx  = i; }
        if (arr[i].balance < 0) overdraftCount++;
    }

    printf("\n╔══════════════════════════════════╗\n");
    printf("║         SUMMARY REPORT           ║\n");
    printf("╠══════════════════════════════════╣\n");
    printf("║ Total accounts   : %-12d  ║\n", count);
    printf("║ Total balance    : %-12.2f  ║\n", total);
    printf("║ Average balance  : %-12.2f  ║\n", total / count);
    printf("║ Highest balance  : %-12.2f  ║\n", highest);
    printf("║   → %s %s (Acct %u)\n",
           arr[highIdx].firstName, arr[highIdx].lastName, arr[highIdx].acctNum);
    printf("║ Lowest balance   : %-12.2f  ║\n", lowest);
    printf("║   → %s %s (Acct %u)\n",
           arr[lowIdx].firstName, arr[lowIdx].lastName, arr[lowIdx].acctNum);
    printf("║ Overdraft accts  : %-12d  ║\n", overdraftCount);
    printf("╚══════════════════════════════════╝\n");
}