

// ------------------------------
// Vending Machine
// ------------------------------
//
// - Uses a single, simple class (Item) to group data for each product.
// - No advanced STL containers beyond string; arrays + loops only.
// - Currency is Pounds (£); program stores values in pence (integers) to avoid decimals.
// - User pays in whole pounds (e.g., 1, 2, 5) to keep input extremely simple.
// - Item code matching is case-insensitive (so users can type h1 or H1).
// - Includes two “extra” features: categories + a tiny suggestion system.
//
// Build: g++ -std=c++17 -O2 -o vending main.cpp
// Run:   ./vending

#include <iostream>   // for input/output using cout/cin
#include <string>     // for std::string
#include <cctype>     // for toupper() to convert user input to uppercase
using namespace std;  // as requested: simplify std:: prefixes for very basic C++

// ------------------------------
// A very simple class for items
// ------------------------------
// We use a class to keep all item-related data together (code, name, category, price, stock).
// Why a class? It groups related values into one concept (an item), so we don’t have to manage
// multiple parallel arrays. This also makes the code easier to read and less error-prone.
class Item {
public:               // public so we can access fields directly in this very simple example
    string code;      // e.g., "H1" (the user's selection code)
    string name;      // e.g., "Coffee"
    string category;  // e.g., "Hot Drink" (helps show categories in the list)
    int price;        // price stored in pence (e.g., 180 means £1.80)
    int stock;        // how many units are available to buy

    // ------------------------------
    // Constructor
    // ------------------------------
    // The constructor initializes a new Item with all the needed values in one step.
    // Why do we need it? So that when we create an item, we can pass all fields at once,
    // keeping the code shorter and ensuring the item is always fully initialized.
    Item(string c, string n, string cat, int p, int s) {
        code = c;      // set item code
        name = n;      // set item name
        category = cat;// set item category
        price = p;     // set price in pence
        stock = s;     // set initial stock count
    }
};

// ------------------------------------------
// Helper function to make input case-insensitive
// ------------------------------------------
// Users were confusing "H1" with "h1". To make it easy and robust, we convert
// whatever they typed to uppercase before we compare with our stored codes.
// That way, "h1", "H1", or even "h1 " (after trimming) will match the same item.
string toUpper(string s) {
    for (int i = 0; i < (int)s.length(); i++) { // loop over each character in the string
        s[i] = toupper(s[i]);                   // convert each character to uppercase
    }
    return s;                                   // return the uppercase version
}

int main() {
    // ------------------------------------------
    // Create a small, fixed set of vending items
    // ------------------------------------------
    // We use an array of Item objects (6 items). This is very basic and easy to display.
    Item items[6] = {
        Item("H1","Coffee","Hot Drink",180,5),  // Coffee, £1.80, stock 5
        Item("H2","Tea","Hot Drink",150,5),     // Tea, £1.50, stock 5
        Item("S1","Biscuits","Snack",120,5),    // Biscuits, £1.20, stock 5
        Item("S2","Chips","Snack",150,5),       // Chips, £1.50, stock 5
        Item("C1","Water","Cold Drink",120,5),  // Water, £1.20, stock 5
        Item("C2","Cola","Cold Drink",180,5)    // Cola, £1.80, stock 5
    };

    bool done = false;                          // this flag keeps the main loop running

    // ------------------------------
    // Main loop
    // ------------------------------
    while (!done) {                             // keep offering purchases until user exits
        // Show a simple header to the user
        cout << "\n======= VENDING MACHINE =======\n";
        cout << "Code   Item        Category     Price   Stock\n";

        // Display the catalogue (each item on its own line)
        for (int i = 0; i < 6; i++) {
            // items[i].price is in pence; we show it as pounds by dividing by 100.0
            cout << items[i].code << "   "
                 << items[i].name << "    "
                 << items[i].category << "    "
                 << "£" << items[i].price / 100.0
                 << "   (" << items[i].stock << " left)\n";
        }

        // Ask the user for an item code or 0 to exit
        cout << "\nEnter code (or 0 to exit): ";
        string choice;                          // will store what the user typed (e.g., h1)
        cin >> choice;                          // read the input token (stops at whitespace)
        choice = toUpper(choice);               // convert to uppercase so h1 == H1

        // If the user typed 0, we set done to true and continue to exit the loop
        if (choice == "0") {
            done = true;                        // user wants to quit
            continue;                           // go to the next loop iteration (which ends)
        }

        // ------------------------------------------
        // Find the item by its code (linear search)
        // ------------------------------------------
        // We use a very simple method: loop over our array and compare each code.
        // Since the list is small, this is acceptable and extremely easy to understand.
        int index = -1;                         // -1 means "not found" initially
        for (int i = 0; i < 6; i++) {           // check every item
            if (choice == items[i].code) {      // if the code matches exactly
                index = i;                      // remember where it is
            }
        }

        // If index remained -1, the code does not exist
        if (index == -1) {
            cout << "Invalid code!\n";          // tell the user and go back to the top
            continue;                           // start the loop again
        }

        // Check if the chosen item is out of stock
        if (items[index].stock <= 0) {
            cout << "Sorry, out of stock!\n";   // inform the user
            continue;                           // back to the top of the loop
        }

        // Ask how many units they want to buy
        cout << "How many do you want? ";
        int qty;                                // quantity the user wants
        cin >> qty;                             // read the integer quantity

        // Validate the quantity: must be positive and not exceed available stock
        if (qty <= 0 || qty > items[index].stock) {
            cout << "Invalid quantity.\n";      // invalid amount
            continue;                           // start over
        }

        // ------------------------------------------
        // Compute total cost in pence (price * qty)
        // ------------------------------------------
        int total = items[index].price * qty;   // e.g., 180 * 2 = 360 pence = £3.60

        // Ask the user to pay at least the total, in whole pounds (simplest possible input)
        cout << "Please pay at least £" << total / 100.0
             << " (enter whole pounds): ";
        int pounds;                             // user pays with an integer number of pounds
        cin >> pounds;                          // read whole pounds (e.g., 2, 3, 5)

        // Convert those pounds to pence for easy comparison with "total"
        int pence = pounds * 100;               // e.g., 3 pounds -> 300 pence

        // If the user didn't pay enough, we cancel the transaction
        if (pence < total) {
            cout << "Not enough money. Transaction cancelled.\n";
            continue;                           // back to main menu
        }

        // ------------------------------------------
        // Successful purchase: update stock and print info
        // ------------------------------------------
        items[index].stock -= qty;              // reduce stock by the quantity purchased

        // Tell the user what they received
        cout << qty << " x " << items[index].name << " dispensed.\n";

        // Calculate and display change in pounds
        int change = pence - total;             // change in pence (what to return to user)
        cout << "Change: £" << change / 100.0 << "\n";

        // ------------------------------------------
        // Tiny suggestion system (extra feature)
        // ------------------------------------------
        // This is a simple “if you bought X, suggest Y” to show an extra feature.
        if (choice == "H1") cout << "Tip: Coffee goes well with Biscuits (S1)!\n";
        if (choice == "C2") cout << "Tip: Cola goes well with Chips (S2)!\n";

        // ------------------------------------------
        // Ask if they want to buy another item (loop again)
        // ------------------------------------------
        char again;                             // will store 'y' or 'n'
        cout << "\nDo you want to buy another item? (y/n): ";
        cin >> again;                           // read the response
        if (again == 'n' || again == 'N') {     // if they typed 'n' or 'N'
            done = true;                        // set flag to end the main loop
        }
    }

    // Print a friendly goodbye message when exiting
    cout << "\nThank you for using the vending machine!\n";
    return 0;                                   // end of program
}