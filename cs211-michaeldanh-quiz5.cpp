#include <iomanip>
#include <iostream>
#include <set>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

struct Product {
    string name;
    float price;
    int quantity;
};

// TODO: Declare all function prototypes
void displayMenu();
void viewInventory(const vector<Product>& storeItem);
void addProduct(vector<Product>& storeItem);
void removeProduct(vector<Product>& storeItem);
void restockProduct(vector<Product>& storeItem);
void handlePurchase(vector<Product>& storeItem, float* storeBalance);
void endOfDayReport(const vector<Product>& storeItem, float storeBalance);
void clearScreen();

int main() {
    // TODO: Declare variables for manager name, store name, and store balance
    string managerName, storeName;
    float storeBalance;
    // TODO: Get input and print welcome message
    cout << "Welcome to Market Manager Pro!\n";
    cout << "Please enter your name and your store's name:\nName: ";
    getline(cin, managerName);
    cout << "\nStore Name: ";
    getline(cin, storeName);
    cout << "Enter initial store balance: $";
    cin >> storeBalance;
    cout << "\nWelcome, " << managerName << " to " << storeName << "!\n" << fixed << setprecision(2) << "Opening Balance: $" << storeBalance << endl;



    // TODO: Initialize vector<Product> with some starting items
    vector<Product> storeItem(5);
    storeItem[0].name = "Bean Sprouts";
    storeItem[0].price = 5.00;
    storeItem[0].quantity = 4;
    storeItem[1].name = "Chips";
    storeItem[1].price = 3.00;
    storeItem[1].quantity = 50;
    storeItem[2].name = "White Bread";
    storeItem[2].price = 7.50;
    storeItem[2].quantity = 20;
    storeItem[3].name = "Salami";
    storeItem[3].price = 25.00;
    storeItem[3].quantity = 45;
    storeItem[4].name = "Chicken Thighs";
    storeItem[4].price = 15.00;
    storeItem[4].quantity = 25;

    srand(time(0));
    int choice;

    do {
        // TODO: Display menu
        displayMenu();
        cout << "\nEnter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            // TODO: Implement menu logic calling functions
            case 1:
                viewInventory(storeItem);
                break;
            case 2:
                addProduct(storeItem);
                break;
            case 3:
                removeProduct(storeItem);
                break;
            case 4:
                restockProduct(storeItem);
                break;
            case 5:
                handlePurchase(storeItem, &storeBalance);
                break;
            case 6:
                endOfDayReport(storeItem, storeBalance);
                cout << "\n\nGreat job, " << managerName << "! Performance looks good!\n";
                break;
            case 7:
                cout << "\nExiting the program...\nHave a nice day " << managerName << "!\n";
                break;
            default:
                clearScreen();
                cout << "Invalid choice, try again.\n";
        }

    } while (choice != 7);

    return 0;
}

// TODO: Implement all the following functions step by step:
// 1. displayMenu()
void displayMenu() {
    cout << "~~~~~~~~~~ MARKET MANAGER MENU ~~~~~~~~~~~\n";
    cout << "1. View Inventory\n";
    cout << "2. Add Product\n";
    cout << "3. Remove Product\n";
    cout << "4. Restock Product\n";
    cout << "5. Handle Customer Purchase\n";
    cout << "6. End Day Report\n";
    cout << "7. Exit\n\n";
}
// 2. viewInventory()
void viewInventory(const vector<Product>& storeItem) {
    for (int i = 0; i < storeItem.size(); ++i) {
        cout << storeItem[i].name << fixed << setprecision(2) << " - $" << storeItem[i].price << " - " << "Qty: " << storeItem[i].quantity << endl << endl;
        if (storeItem[i].quantity < 5) {
            cout << "  -Low stock alert!\n\n";
        }
    }
}
// 3. addProduct()
void addProduct(vector<Product>& storeItems) {
    string itemName;
    int itemQuantity;
    float itemPrice;
    cout << "Enter new item name: ";
    getline(cin, itemName);
    cout << "\nEnter item quantity: ";
    cin >> itemQuantity;
    cin.ignore();
    cout << "\nEnter item price: $";
    cin >> itemPrice;
    storeItems.push_back({itemName, itemPrice, itemQuantity});
    cout << "Adding new item to inventory...\n\n";

}
// 4. removeProduct()
void removeProduct(vector<Product>& storeItem) {
    string itemName, tempName;
    cout << "\nEnter the product you need to remove: ";
    getline(cin, itemName);
    storeItem.erase(
        remove_if(storeItem.begin(), storeItem.end(),
            [&](const Product& p) { return p.name == itemName; }),
        storeItem.end()
    );
    cout << "\nRemoving item...\n\n";
}
// 5. restockProduct()
void restockProduct(vector<Product>& storeItem) {
    string itemName, tempName;
    //bool failCheck = true;
    viewInventory(storeItem);
    cout << "\nEnter the product you need to restock: ";
    getline(cin, itemName);
    transform(itemName.begin(), itemName.end(), itemName.begin(), ::tolower);
    for (int i = 0; i < storeItem.size(); ++i) {
        tempName = storeItem[i].name;
        transform(tempName.begin(), tempName.end(), tempName.begin(), ::tolower);
        if (itemName == tempName) {
            storeItem[i].quantity += 5;
            cout << "\nAdded 5 more to " << storeItem[i].name << "!\n";
        }
        // else {
        //     failCheck = false;
        // }
    }
    // cout << (failCheck ? "Returning to menu...\n" : "Nothing came up for that name, returning to menu...\n");

}
// 6. handlePurchase()
void handlePurchase(vector<Product>& storeItem, float* storeBalance) {
    string itemName, tempName;
    int itemQuanity;
    cout << "What is the item? ";
    getline (cin, itemName);
    transform(itemName.begin(), itemName.end(), itemName.begin(), ::tolower);
    cout << "What is the quantity? ";
    cin >> itemQuanity;
    for (int i = 0; i < storeItem.size(); ++i) {
        tempName = storeItem[i].name;
        transform(tempName.begin(), tempName.end(), tempName.begin(), ::tolower);
        if (itemName == tempName) {
            storeItem[i].quantity -= itemQuanity;
            *storeBalance += (storeItem[i].price * itemQuanity);
        }
    }
    cout << "\nThank you for the sale!\n\n";
    cout << "Store Balance: $" << fixed << setprecision(2) << *storeBalance << endl << endl;

}
// 7. endOfDayReport()
void endOfDayReport(const vector<Product>& storeItem, float storeBalance) {
    int remaining[storeItem.size()], dailySales[storeItem.size()];
    float revenue = 0;
    cout << "Simulating a day's worth of sales...\n\n";
    for (int i = 0; i < storeItem.size(); ++i) {
        dailySales[i] = (rand() % 100) + 1;
        remaining[i] = storeItem[i].quantity - dailySales[i];
        storeBalance += (storeItem[i].price * dailySales[i]);
        revenue += (storeItem[i].price * dailySales[i]);
        if (remaining[i] < 0 ) {
            remaining[i] = 0;
        }
    }
    cout << "====== END OF DAY REPORT ======\n";
    cout << "Product       Sold        Remaining\n";
    for (int i = 0; i < storeItem.size(); ++i) {
        cout << storeItem[i].name << "       " << dailySales[i] << "       " << remaining[i] << endl;
    }
    cout << "\nTotal revenue: $" << fixed << setprecision(2) << revenue << endl;
    cout << "\nStore Balance: $" << fixed << setprecision(2) << storeBalance << endl;
}

void clearScreen() {
    #ifdef _WIN32
    system("cls");
    #else
    cout << "\033[2J\033[1;1H";
    #endif
}
