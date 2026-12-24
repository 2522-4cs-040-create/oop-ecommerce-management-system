#include "Backend/ShoppingMenu.h"

int main(int argc, char* argv[]) {
    int result = startStore(argc, argv);
    if (result != -1) return result;
    return shoppingMenu(false);
}
