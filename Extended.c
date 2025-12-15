#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

#define MAX_ACCOUNTS 200
#define MAX_NAME_LEN 100
#define MAX_TX 200
#define DATA_FILE "bank_data.txt"

// COLORS
#define RESET "\033[0m"
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[1;33m"
#define CYAN "\033[0;36m"

// Structures
typedef struct
{
    char type[20];
    double amount;
    time_t timestamp;
    double balance_after;
}Transaction;

typedef struct
{
    int account_no;
    char name[MAX_NAME_LEN];
    char password[50];
    double balance;
    Transaction txs[MAX_TX];
    int txCount;
} Account;

Account accounts[MAX_ACCOUNTS];
int accountCount=0;
int nextAccountNo=10001; //Always Starting


// Function Prototypes
void clearScreen();
int findByNo(int accNo);
void adminVerify();
void adminMenu();
void userverify();
void userMenu(int idx);
void createAccount();
void showAll();
void saveFile();
void loadFile();
void depositeMoney(int idx);
void withdrawMoney(int idx);
void checkBalance(int idx);
void transferMoney(int idx);
void deleteAccount();


//To Clear the Terminal
void clearScreen()
{
    printf("Press Enter to continue...");
    getchar();
    system("cls");
}



// LOGIN
void login()
{
    clearScreen();
    printf(YELLOW "\n===== Welcome to Bank System =====\n" RESET);
    printf("Are you an Admin or User?\n");
    printf("1. Admin\n2. User\n0. Exit\nChoose: ");

    int logop1; //login Option 1
    scanf("%d",&logop1);
    getchar();

    if(logop1==1)
    {
        adminVerify();
    }
    else if(logop1==2)
    {
        userverify();
    }
    else
    {
        exit(0);
    }
}



// ADMIN LOGIN
void adminVerify()
{
    clearScreen();
    char adname[50],adpass[50]; //Admin Name & Admin Password
    printf(CYAN "\n--- Admin Login ---\n" RESET);
    printf("Username: ");
    fgets(adname,50,stdin);
    printf("Password: ");
    fgets(adpass,50,stdin);
    if(strcmp(adname,"syntaxsavvy\n")==0&&strcmp(adpass,"1234\n")==0)
    {
        printf(GREEN "Admin Login Successful!\n" RESET);
        adminMenu();
    }
    else
    {
        printf(RED "Invalid Admin Credentials!\n" RESET);
    }
}

// ADMIN MENU
void adminMenu()
{
    clearScreen();
    while(1)
    {
        printf(CYAN "\n======= Admin Menu =======\n" RESET);
        printf("1. Create Account\n");
        printf("2. Show All Accounts\n");
        printf("3. Delete Account\n");
        printf("4. Save Data\n");
        printf("5. Load Data\n");
        printf("0. Logout\nChoose: ");

        int op;
        scanf("%d",&op);
        switch(op)
        {
            case 1: createAccount(); break;
            case 2: showAll(); break;
            case 3: deleteAccount(); break;   // NEW
            case 4: saveFile(); break;
            case 5: loadFile(); break;
            case 0: return;
            default: printf(RED "Invalid Option!\n" RESET);
        }
    }
}



// USER LOGIN
void userverify()
{
    clearScreen();
    char usacc[50],uspass[50]; //User Account & User Password
    printf(CYAN "\n--- User Login ---\n" RESET);
    printf("Enter Your Account Number: ");
    fgets(usacc, 50, stdin);
    printf("Password: ");
    fgets(uspass, 50, stdin);
    uspass[strcspn(uspass,"\n")]='\0'; //Newline Bug Fixed
    int accNo=atoi(usacc);
    int idx=findByNo(accNo); //index
    if(idx==-1)
    {
        printf(RED "Account not found!\n" RESET);
        return;
    }
    if(strcmp(uspass,accounts[idx].password)!=0)
    {
        printf(RED "Incorrect Password!\n" RESET);
        return;
    }
    printf(GREEN "Login Successful!\n" RESET);
    userMenu(idx);
}



// USER MENU
void userMenu(int idx)
{
    clearScreen();
    while(1)
    {
        printf(CYAN "\n======= User Menu =======\n" RESET);
        printf("1. Deposit Money\n");
        printf("2. Withdraw Money\n");
        printf("3. Check Balance\n");
        printf("4. Transaction History\n");
        printf("5. Transfer Money\n");
        printf("0. Logout\nChoose: ");

        int op;
        scanf("%d",&op);
        switch(op)
        {
            case 1: depositeMoney(idx); break;
            case 2: withdrawMoney(idx); break;
            case 3: checkBalance(idx); break;
            case 4:
                printf(YELLOW "\n--- Transaction History ---\n" RESET);
                for(int i=0;i<accounts[idx].txCount;i++)
                {
                    printf("%s | %.2f | Balance After: %.2f | Time: %s",accounts[idx].txs[i].type,accounts[idx].txs[i].amount,accounts[idx].txs[i].balance_after,ctime(&accounts[idx].txs[i].timestamp));
                }
                break;
            case 5: transferMoney(idx); break;
            case 0:
                printf(GREEN "Logged Out!\n" RESET);
                return;
            default:
                printf(RED "Invalid Choice!\n" RESET);
        }
    }
}



// FIND ACCOUNT
int findByNo(int accNo)
{
    for(int i=0;i<accountCount;i++)
    {
        if(accounts[i].account_no==accNo)
        {
            return i;
        }
    } 
    return -1;
}



// CREATE ACCOUNT
void createAccount()
{
    clearScreen();
    Account acc;
    acc.account_no=nextAccountNo++;//fixed multiple account same no bug
    printf(GREEN "\nCreating New Account...\n" RESET);
    printf("Enter Name: ");
    fgets(acc.name,MAX_NAME_LEN,stdin);
    acc.name[strcspn(acc.name,"\n")]='\0'; //Newline Bug Fixed
    printf("Set Password: ");
    fgets(acc.password,50,stdin);
    acc.password[strcspn(acc.password,"\n")]='\0'; //Newline Bug Fixed
    acc.balance=0;
    acc.txCount=0;
    accounts[accountCount]=acc;
    accountCount++;
    printf(GREEN "\nAccount Created Successfully!\n" RESET);
    printf("Your Account Number: %d\n",acc.account_no);
    printf("Don't Forget to save or remember your Account Number");
    //Added Save File to autosave after creating account 
    saveFile();
}



// SHOW ALL ACCOUNTS (ADMIN)
void showAll()
{
    clearScreen();
    if(accountCount==0)
    {
        printf(RED "\n=== No Account has been Registered Yet ===\n" RESET);
        return;
    }
    printf(YELLOW "\n=== All Accounts ===\n" RESET);

    for(int i=0;i<accountCount;i++)
    {
        printf("Acc No: %d | Name: %s | Balance: %.2f\n",accounts[i].account_no,accounts[i].name,accounts[i].balance);
    }
}


// SAVE TO FILE
void saveFile()
{
    FILE *fp=fopen(DATA_FILE,"wb");
    if(!fp)
    {
        printf(RED "File Save Error!\n" RESET);
        return;
    }
    fwrite(&accountCount,sizeof(int),1,fp);
    fwrite(&nextAccountNo,sizeof(int),1,fp);//fixed multiple account same no bug
    fwrite(accounts,sizeof(Account),accountCount,fp);
    fclose(fp);
    printf(GREEN "\nData Saved Successfully!\n" RESET);
}


// LOAD FROM FILE
void loadFile()
{
    FILE *fp=fopen(DATA_FILE,"rb");
    if(!fp)
    {
        printf(RED "No Save File Found!\n" RESET); return;
    }
    fread(&accountCount,sizeof(int),1,fp);
    fread(&nextAccountNo,sizeof(int),1,fp);//fixed multiple account same no bug
    fread(accounts,sizeof(Account),accountCount,fp);
    fclose(fp);
    printf(GREEN "\nData Loaded Successfully!\n" RESET);
}



// DEPOSIT MONEY
void depositeMoney(int idx)
{
    clearScreen();
    double amnt;
    printf("Enter Deposit Amount: ");
    scanf("%lf",&amnt);
    accounts[idx].balance+=amnt;
    Transaction t={"Deposit",amnt,time(NULL),accounts[idx].balance};
    accounts[idx].txs[accounts[idx].txCount++]=t;
    printf(GREEN "Deposit Successful!\n" RESET);
}



// WITHDRAW MONEY
void withdrawMoney(int idx)
{
    clearScreen();
    double amnt;
    printf("Enter Withdraw Amount: ");
    scanf("%lf",&amnt);
    if(amnt>accounts[idx].balance)
    {
        printf(RED "Insufficient Balance!\n" RESET);
        return;
    }
    accounts[idx].balance-=amnt;
    Transaction t={"Withdraw",amnt,time(NULL),accounts[idx].balance};
    accounts[idx].txs[accounts[idx].txCount++]=t;
    printf(GREEN "Withdraw Successful!\n" RESET);
}



// CHECK BALANCE
void checkBalance(int idx)
{
    clearScreen();
    printf(YELLOW "\nCurrent Balance: %.2f\n" RESET,accounts[idx].balance);
}



//Transfer Money
void transferMoney(int idx)
{
    clearScreen();
    int receiverAcc;
    double amount;
    printf(CYAN "\n--- Transfer Money ---\n" RESET);
    printf("Enter Receiver Account Number: ");
    scanf("%d",&receiverAcc);
    int rIdx=findByNo(receiverAcc);
    if(rIdx==-1)
    {
        printf(RED "Receiver Account Not Found!\n" RESET);
        return;
    }
    if(rIdx==idx)
    {
        printf(RED "You cannot transfer to your own account!\n" RESET);
        return;
    }
    printf("Enter Amount to Transfer: ");
    scanf("%lf", &amount);
    if(amount<=0)
    {
        printf(RED "Invalid Amount!\n" RESET);
        return;
    }
    if(amount>accounts[idx].balance)
    {
        printf(RED "Insufficient Balance!\n" RESET);
        return;
    }
    // Cut Money from sender
    accounts[idx].balance-=amount;
    Transaction sendTx={"Sended",amount,time(NULL),accounts[idx].balance};
    accounts[idx].txs[accounts[idx].txCount++]=sendTx;
    // Add Money to receiver
    accounts[rIdx].balance+=amount;
    Transaction recvTx={"Recieved",amount,time(NULL),accounts[rIdx].balance};
    accounts[rIdx].txs[accounts[rIdx].txCount++]=recvTx;
    printf(GREEN "\nTransfer Successful!\n" RESET);
    printf(YELLOW "You Sent %.2f BDT to Account %d\n" RESET,amount,receiverAcc);
}

void deleteAccount()
{
    clearScreen();
    int accNo;
    printf(RED "\n--- Delete Account ---\n" RESET);
    printf("Enter Account Number to Delete: ");
    scanf("%d",&accNo);
    int idx=findByNo(accNo);
    if(idx==-1)
    {
        printf(RED "Account Not Found!\n" RESET);
        return;
    }

    // Show account details before delete & Conformation
    printf(YELLOW "\nAccount Found:\n" RESET);
    printf("Account No : %d\n",accounts[idx].account_no);
    printf("Name       : %s\n",accounts[idx].name);
    printf("Balance    : %.2f\n",accounts[idx].balance);
    printf(RED "\nAre you sure you want to delete this account? (y/n): " RESET);
    char cs;
    scanf(" %c", &cs);
    if(cs!='y'&&cs!='Y')
    {
        printf(YELLOW "\nAccount Deletion Cancelled.\n" RESET);
        getchar();
        clearScreen();
        return;
    }
    for(int i=idx;i<accountCount-1;i++)
    {
        accounts[i]=accounts[i+1];
    }
    accountCount--;
    printf(GREEN "Account Deleted Successfully!\n" RESET);
    saveFile(); //AutoSave
    getchar();
    clearScreen();
}


// MAIN FUNCTION
int main()
{
    loadFile(); // auto load when program starts

    while(1)
    {
        login();
    }
    return 0;
}
