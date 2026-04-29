#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>

using namespace std;

// Struktura aprasanti viena meniu patiekala
struct menuItemType {
    string menuItem;   // Patiekalo pavadinimas
    double menuPrice;  // Patiekalo kaina

    int main() {
    vector<menuItemType> menuList;

    getData(menuList);
    showMenu(menuList);
    printCheck(menuList);

    cout << "\nSaskaita issaugota faile receipt.txt\n";
    return 0;
}
};
