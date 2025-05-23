
#include "../../src/Reception/KitchenManager.hpp"

int main() {
    KitchenManager manager(1, 5, 2000);

    for (int i = 0; i < 2; ++i) {
        manager.createKitchen();
    }
    // manager.waitAll();
}
