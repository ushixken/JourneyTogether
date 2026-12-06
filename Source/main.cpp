#include "Core/Application/Application.h"
#include <iostream>

int main() {
    Application app;

    if (!app.initApp()) {
        std::cout << "Failed to initialize application.\n";
        return 1;
    }

    app.runApp();

    return 0;
}
