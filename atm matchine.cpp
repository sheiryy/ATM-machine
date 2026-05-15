#include <iostream>
#include <fstream> 
using namespace std;

class ATM {
public:
    int id;
    string AccountName, PinNo;
    double Balance;

    void displayAccount() {
        cout << "Account Name : " << AccountName << endl;
        cout << "Balance      : " << Balance << endl;
    }
    void CheckBalance(ATM arr[], int size, string name) {
        for (int i = 0; i < size; i++) {
            if (arr[i].AccountName == name) {
                cout << "\n--- Balance Inquiry ---" << endl;
                arr[i].displayAccount();
                return;
            }
        }
    }
    void Deposit(ATM arr[], int size, string name) {
        for (int i = 0; i < size; i++) {
            if (arr[i].AccountName == name) {
                double amount;
                cout << "Enter Deposit Amount: ";
                cin >> amount;

                arr[i].Balance += amount;

                cout << "Updated Balance: " << arr[i].Balance << endl;
                return;
            }
        }
    }
    void Withdraw(ATM arr[], int size, string name) {
        for (int i = 0; i < size; i++) {
            if (arr[i].AccountName == name) {
                double amount;

                cout << "Enter the Withdrawal Amount: ";
                cin >> amount;

                if (amount <= arr[i].Balance) {
                    arr[i].Balance -= amount;
                    cout << "Withdrawal Successful!" << endl;
                    cout << "Remaining Balance: " << arr[i].Balance << endl;
                } else {
                    cout << "Insufficient Balance!" << endl;
                }

                return;
            }
        }
    }
    void ChangePin(ATM arr[], int size, string& name) {
        for (int i = 0; i < size; i++) {
            if (arr[i].AccountName == name) {
                string newPin;

                cout << "Enter New Pin Number: ";
                cin >> newPin;

                arr[i].PinNo = newPin;

                cout << "PIN Changed Successfully!" << endl;
                return;
            }
        }
    }
    bool Login(ATM arr[], int size, string name, string inputPin) {
        for (int i = 0; i < size; i++) {
            if (arr[i].AccountName == name && arr[i].PinNo == inputPin) {
                cout << "\nLogin Successfully!" << endl;
                return true;
            }
        }

        cout << "Login Failed!" << endl;
        return false;
    }
};
int main() {
    ATM atmacc[10];
    ATM helper;

    ifstream inFile("Accounts.txt"); 
    
    if (!inFile) {
        cout << "Error: Could not open Accounts.txt!" << endl;
        return 1;
    }

    int count = 0;
    
    while (count < 10 && inFile >> atmacc[count].id >> atmacc[count].AccountName >> atmacc[count].PinNo >> atmacc[count].Balance) {
        count++;
    }
    inFile.close();

   if (count == 0) {
    cout << "No records were loaded from the file." << endl;
    return 1;
}
    string name, pin;

    cout << "Enter Account Name: ";
    cin >> name;

    cout << "Enter PIN: ";
    cin >> pin;

    bool success = helper.Login(atmacc, count, name, pin);

    if (!success) {
        return 0;
    }

    int choice;

    do {
        cout << "\n--- ATM MENU ---";
        cout << "\n1. Check Balance";
        cout << "\n2. Deposit";
        cout << "\n3. Withdraw";
        cout << "\n4. Change PIN";
        cout << "\n5. Exit"; 

        cout << "\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            helper.CheckBalance(atmacc, count, name);
        }
        else if (choice == 2) {
            helper.Deposit(atmacc, count, name);
        }
        else if (choice == 3) {
            helper.Withdraw(atmacc, count, name);
        }
        else if (choice == 4) {
            helper.ChangePin(atmacc, count, name);
        }
        else if (choice == 5) {
            cout << "Exiting program" << endl;
        }
        else {
            cout << "Invalid Choice!" << endl;
        }
    } while (choice != 5); 

    return 0;
}