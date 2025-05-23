
#include "../../src/Reception/KitchenManager.hpp"

int main() {
    KitchenManager manager;

    for (int i = 0; i < 2; ++i) {
        manager.createKitchen();
    }
    manager.waitAll();
}
