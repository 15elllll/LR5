#include <clocale>
#include "UniversitySystem.h"
#include "Menu.h"

int main() {
    setlocale(LC_ALL, "Russian");
    UniversitySystem system;
    displayRoleSelection(system);
    return 0;
}

