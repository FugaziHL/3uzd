#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>

using namespace std;

// Struktura aprasanti viena meniu patiekala
struct menuItemType {
    string menuItem;   // Patiekalo pavadinimas
    double menuPrice;  // Patiekalo kaina
};

// Funkcija nuskaito meniu duomenis is failo menu.txt
void getData(vector<menuItemType>& menuList) {
    ifstream file("menu.txt");

    // Tikriname ar failas atsidare
    if (!file) {
        cout << "Klaida: nepavyko atidaryti menu.txt failo.\n";
        exit(1);
    }

    menuItemType item;

    // Skaitome meniu duomenis is failo
    while (getline(file, item.menuItem, ';')) {
        file >> item.menuPrice;
        file.ignore(); // Praleidziame eilutes pabaiga
        menuList.push_back(item);
    }

    file.close();
}

// Funkcija isveda visa pusryciu meniu i ekrana
void showMenu(const vector<menuItemType>& menuList) {
    cout << "=== PUSRYCIU MENIU ===\n";

    for (size_t i = 0; i < menuList.size(); i++) {
        cout << i + 1 << ". "
             << menuList[i].menuItem << " - "
             << fixed << setprecision(2)
             << menuList[i].menuPrice << " EUR\n";
    }

    cout << "0. Baigti uzsakyma\n\n";
}

// Funkcija priima uzsakyma ir generuoja saskaita
void printCheck(const vector<menuItemType>& menuList) {
    ofstream receipt("receipt.txt");
    double subtotal = 0.0;

    cout << "\nSveiki atvyke i restorana Rainbow and Sunshine\n";
    receipt << "Sveiki atvyke i restorana Rainbow and Sunshine\n\n";

    while (true) {
        int choice, quantity;

        cout << "Pasirinkite patiekala (0 - baigti): ";
        cin >> choice;

        if (choice == 0)
            break;

        if (choice < 1 || choice > menuList.size()) {
            cout << "Neteisingas pasirinkimas.\n";
            continue;
        }

        cout << "Iveskite porciju kieki: ";
        cin >> quantity;

        double sum = menuList[choice - 1].menuPrice * quantity;
        subtotal += sum;

        cout << quantity << " "
             << menuList[choice - 1].menuItem << " - "
             << fixed << setprecision(2)
             << sum << " EUR\n";

        receipt << quantity << " "
                << menuList[choice - 1].menuItem << " - "
                << fixed << setprecision(2)
                << sum << " EUR\n";
    }

    double vat = subtotal * 0.21;
    double total = subtotal + vat;

    cout << "\nMokesciai (21%)    " << fixed << setprecision(2) << vat << " EUR\n";
    cout << "Galutine suma     " << fixed << setprecision(2) << total << " EUR\n";

    receipt << "\nMokesciai (21%)    " << fixed << setprecision(2) << vat << " EUR\n";
    receipt << "Galutine suma     " << fixed << setprecision(2) << total << " EUR\n";

    receipt.close();
}

// Pagrindine programos funkcija
int main() {
    vector<menuItemType> menuList;

    getData(menuList);
    showMenu(menuList);
    printCheck(menuList);

    cout << "\nSaskaita issaugota faile receipt.txt\n";
    return 0;
}
