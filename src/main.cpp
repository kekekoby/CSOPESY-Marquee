#include "App/Application.h"
#include <stdexcept>

int main(int, char **) {
    try {
        Application app;
        app.Run();
    } catch (const std::exception &e) {
        return 1;
    }

    return 0;
}