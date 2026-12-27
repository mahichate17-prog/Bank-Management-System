
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>
#include <cstdio>
using namespace std;

class Bank
{
public:
    int accno;
    string name;
    double balance;

    void createAccount();
    void deposit();
    void withdraw();
    void checkBalance();
    void displayAll();
};

// READ ACCOUNT RECORD
bool readRecord(ifstream &fin, Bank &b)
{
    string line, acc, bal;

    if (!getline(fin, line))
        return false;

    stringstream ss(line);

    getline(ss, acc, '|');
    getline(ss, b.name, '|');
    getline(ss, bal);

    b.accno = stoi(acc);
    b.balance = stod(bal);

    return true;
}

// WRITE ACCOUNT RECORD
void writeRecord(ofstream &fout, Bank &b)
{
    fout << b.accno << "|"
         << b.name << "|"
         << b.balance << endl;
}

// CHECK IF ACCOUNT EXISTS
bool accountExists(int number)
{
    ifstream fin("bank_records.txt");
    Bank b;

    while (readRecord(fin, b))
    {
        if (b.accno == number)
        {
            fin.close();
            return true;
        }
    }

    fin.close();
    return false;
}

// CREATE NEW ACCOUNT
void Bank::createAccount()
{
    cout << "\nEnter Account Number: ";
    cin >> accno;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (accountExists(accno))
    {
        cout << "\nAccount already exists!";
        return;
    }

    cout << "Enter Customer Name: ";
    getline(cin, name);

    cout << "Enter Initial Deposit: ";
    cin >> balance;

    if (balance < 0)
    {
        cout << "\nInvalid amount!";
        return;
    }

    ofstream fout("bank_records.txt", ios::app);

    if (!fout)
    {
        cout << "\nFile opening error!";
        return;
    }

    writeRecord(fout, *this);
    fout.close();

    cout << "\nAccount Created Successfully!";
}

// DEPOSIT MONEY
void Bank::deposit()
{
    int number;
    double amount;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> number;

    cout << "Enter Deposit Amount: ";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "\nInvalid deposit amount!";
        return;
    }

    ifstream fin("bank_records.txt");
    ofstream fout("temp.txt");

    if (!fin || !fout)
    {
        cout << "\nFile opening error!";
        return;
    }

    Bank b;

    while (readRecord(fin, b))
    {
        if (b.accno == number)
        {
            b.balance += amount;
            found = true;
        }

        writeRecord(fout, b);
    }

    fin.close();
    fout.close();

    if (found)
    {
        remove("bank_records.txt");
        rename("temp.txt", "bank_records.txt");

        cout << "\nDeposit Successful!";
    }
    else
    {
        remove("temp.txt");
        cout << "\nAccount Not Found!";
    }
}

// WITHDRAW MONEY
void Bank::withdraw()
{
    int number;
    double amount;
    bool found = false;
    bool insufficient = false;

    cout << "\nEnter Account Number: ";
    cin >> number;

    cout << "Enter Withdrawal Amount: ";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "\nInvalid withdrawal amount!";
        return;
    }

    ifstream fin("bank_records.txt");
    ofstream fout("temp.txt");

    if (!fin || !fout)
    {
        cout << "\nFile opening error!";
        return;
    }

    Bank b;

    while (readRecord(fin, b))
    {
        if (b.accno == number)
        {
            found = true;

            if (b.balance >= amount)
                b.balance -= amount;
            else
                insufficient = true;
        }

        writeRecord(fout, b);
    }

    fin.close();
    fout.close();

    if (found && !insufficient)
    {
        remove("bank_records.txt");
        rename("temp.txt", "bank_records.txt");

        cout << "\nWithdrawal Successful!";
    }
    else
    {
        remove("temp.txt");

        if (!found)
            cout << "\nAccount Not Found!";
        else
            cout << "\nInsufficient Balance!";
    }
}

// CHECK ACCOUNT BALANCE
void Bank::checkBalance()
{
    int number;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> number;

    ifstream fin("bank_records.txt");

    if (!fin)
    {
        cout << "\nNo accounts found!";
        return;
    }

    Bank b;

    while (readRecord(fin, b))
    {
        if (b.accno == number)
        {
            cout << "\nAccount Number: " << b.accno;
            cout << "\nCustomer Name: " << b.name;
            cout << "\nAvailable Balance: " << b.balance;

            found = true;
            break;
        }
    }

    fin.close();

    if (!found)
        cout << "\nAccount Not Found!";
}

// DISPLAY ALL ACCOUNTS
void Bank::displayAll()
{
    ifstream fin("bank_records.txt");

    if (!fin)
    {
        cout << "\nNo account records found!";
        return;
    }

    Bank b;
    bool found = false;

    cout << "\n===== ALL BANK ACCOUNTS =====\n";

    while (readRecord(fin, b))
    {
        cout << "\nAccount Number: " << b.accno;
        cout << "\nCustomer Name: " << b.name;
        cout << "\nBalance: " << b.balance;
        cout << "\n-------------------------\n";

        found = true;
    }

    if (!found)
        cout << "\nNo records available.";

    fin.close();
}

// MAIN FUNCTION
int main()
{
    Bank b;
    int choice;

    do
    {
        cout << "\n\n===== BANK MANAGEMENT SYSTEM =====";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. Display All Accounts";
        cout << "\n6. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                b.createAccount();
                break;

            case 2:
                b.deposit();
                break;

            case 3:
                b.withdraw();
                break;

            case 4:
                b.checkBalance();
                break;

            case 5:
                b.displayAll();
                break;

            case 6:
                cout << "\nThank you for using our bank!";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while (choice != 6);

    return 0;
}
s