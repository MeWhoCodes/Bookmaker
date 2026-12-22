#include <conio.h>
#include <iostream>

int main() {
    std::cout << "Press any key (Ctrl+C to quit)\n";
    while (true) {
        int k = _getch();
        std::cout << k;
        if (k == 0 || k == 224)            // special key: read the second code
            std::cout << " " << _getch();
        std::cout << '\n';
    }
}