// airtel_ussd_sim.cpp
// Simple console simulation of an Airtel Uganda USSD first menu.
// Uses only the C++ standard library (C++11+).

#include <iostream>
#include <string>
#include <vector>
#include <limits>

// Helper to read an integer choice safely
int read_choice(int min_choice, int max_choice) {
    int choice;
    while (true) {
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter a number between " << min_choice << " and " << max_choice << ": ";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear rest of line
        if (choice < min_choice || choice > max_choice) {
            std::cout << "Please choose a number between " << min_choice << " and " << max_choice << ": ";
            continue;
        }
        return choice;
    }
}

void pause_and_clear() {
    std::cout << "\nPress Enter to continue...";
    std::cin.get();
    // Not clearing the terminal for portability; just add spacing
    std::cout << "\n\n";
}

void show_first_menu() {
    std::cout << "-------------------------------------\n";
    std::cout << "Airtel Uganda - USSD Menu (simulated)\n";
    std::cout << "-------------------------------------\n";
    std::cout << "1. Check Balance\n";
    std::cout << "2. Buy Data\n";
    std::cout << "3. Buy Airtime\n";
    std::cout << "4. Offers & Bundles\n";
    std::cout << "5. My Account\n";
    std::cout << "6. Help\n";
    std::cout << "7. Exit\n";
    std::cout << "Choose option (1-7): ";
}

void menu_check_balance() {
    std::cout << "\n--- Check Balance ---\n";
    // Static simulation; in reality USSD will show network-provided balances
    std::cout << "Airtime: UGX 4,520\n";
    std::cout << "Data balance: 1.2 GB (valid 3 days)\n";
    std::cout << "Valid bundles: None\n";
    pause_and_clear();
}

void menu_buy_data() {
    std::cout << "\n--- Buy Data ---\n";
    std::vector<std::string> bundles = {
        "100 MB - UGX 1,000 (valid 1 day)",
        "500 MB - UGX 3,000 (valid 7 days)",
        "1 GB   - UGX 5,000 (valid 30 days)",
        "Back"
    };

    for (;;) {
        for (size_t i = 0; i < bundles.size(); ++i) {
            std::cout << (i+1) << ". " << bundles[i] << '\n';
        }
        std::cout << "Choose bundle: ";
        int c = read_choice(1, static_cast<int>(bundles.size()));
        if (c == static_cast<int>(bundles.size())) { // Back
            std::cout << "Returning to main menu...\n\n";
            break;
        }
        std::cout << "You selected: " << bundles[c-1] << '\n';
        std::cout << "Confirm purchase? (1=Yes, 2=No): ";
        int conf = read_choice(1, 2);
        if (conf == 1) {
            std::cout << "Purchase successful. Thank you!\n";
        } else {
            std::cout << "Purchase cancelled.\n";
        }
        pause_and_clear();
    }
}

void menu_buy_airtime() {
    std::cout << "\n--- Buy Airtime ---\n";
    std::vector<std::string> options = {
        "Self (Buy airtime for yourself)",
        "Other (Buy airtime for another number)",
        "Back"
    };

    for (;;) {
        for (size_t i = 0; i < options.size(); ++i) {
            std::cout << (i+1) << ". " << options[i] << '\n';
        }
        std::cout << "Choose option: ";
        int c = read_choice(1, static_cast<int>(options.size()));
        if (c == static_cast<int>(options.size())) break; // Back
        if (c == 1) {
            std::cout << "Enter amount (UGX): ";
            int amt;
            while (!(std::cin >> amt) || amt <= 0) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Enter a valid positive amount: ";
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Charging UGX " << amt << " to your balance... Purchase successful.\n";
        } else {
            std::cout << "Enter recipient number (e.g. 2567XXXXXXXX): ";
            std::string number;
            std::getline(std::cin, number);
            std::cout << "Enter amount (UGX): ";
            int amt;
            while (!(std::cin >> amt) || amt <= 0) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Enter a valid positive amount: ";
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Sending UGX " << amt << " to " << number << " ... Purchase successful.\n";
        }
        pause_and_clear();
    }
}

void menu_offers() {
    std::cout << "\n--- Offers & Bundles ---\n";
    std::cout << "1. Weekend unlimited (UGX 2,000)\n";
    std::cout << "2. Social pack - 500MB for social apps (UGX 1,000)\n";
    std::cout << "3. Hot Deals\n";
    std::cout << "4. Back\n";
    std::cout << "Choose option: ";
    int c = read_choice(1, 4);
    if (c == 4) return;
    std::cout << "You chose option " << c << ". This is a simulated list of offers.\n";
    pause_and_clear();
}

void menu_my_account() {
    std::cout << "\n--- My Account ---\n";
    std::cout << "1. Check Profile\n";
    std::cout << "2. Change PIN\n";
    std::cout << "3. Back\n";
    std::cout << "Choose option: ";
    int c = read_choice(1, 3);
    if (c == 1) {
        std::cout << "Name: John Doe\n";
        std::cout << "Number: 25677XXXXXXX\n";
        std::cout << "Status: Active\n";
    } else if (c == 2) {
        std::cout << "Enter new 4-digit PIN: ";
        std::string pin;
        std::getline(std::cin, pin);
        if (pin.size() == 4) {
            std::cout << "PIN changed successfully.\n";
        } else {
            std::cout << "Invalid PIN format. PIN must be 4 digits.\n";
        }
    }
    pause_and_clear();
}

void menu_help() {
    std::cout << "\n--- Help ---\n";
    std::cout << "For assistance call 0800-AIRTEL or visit the nearest Airtel shop.\n";
    std::cout << "USSD Simulation: select menu numbers to navigate. This is not a live USSD.\n";
    pause_and_clear();
}

int main() {
    for (;;) {
        show_first_menu();
        int choice = read_choice(1, 7);
        switch (choice) {
            case 1:
                menu_check_balance();
                break;
            case 2:
                menu_buy_data();
                break;
            case 3:
                menu_buy_airtime();
                break;
            case 4:
                menu_offers();
                break;
            case 5:
                menu_my_account();
                break;
            case 6:
                menu_help();
                break;
            case 7:
                std::cout << "\nThank you for using Airtel USSD (simulated). Goodbye!\n";
                return 0;
            default:
                // shouldn't happen due to validation
                break;
        }
    }
    return 0;
}