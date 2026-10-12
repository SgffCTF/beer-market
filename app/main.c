#include "storage/storage.h"
#include "menu.h"

#include <stdio.h>

void init() {
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
}

void greetings() {
    puts("  ____                            __  __             _        _\n | __ )  ___  ___ _ __           |  \\/  | __ _ _ __ | | _____| |_\n |  _ \\ / _ \\/ _ \\ '__|  _____   | |\\/| |/ _` | '__|| |/ / _ \\ __|\n | |_) |  __/  __/ |     |_____| | |  | | (_| | |   |   <  __/ |_\n |____/ \\___|\\___|_|             |_|  |_|\\__,_|_|   |_|\\_\\___|\\__|\n\n                .=======================.\n                |  BEER MARKET PRESENTS |\n                '======================='\n\n                         .-~~~~~~~~-.\n                      .-'            '-.\n                     /   ~ ~ ~ ~ ~ ~    \n                    /  ~ ~ ~ ~ ~ ~ ~ ~   \\____\n                   |~~~~~~~~~~~~~~~~~~~~~~|    |\n                   |~~~~~~~~~~~~~~~~~~~~~~|    |\n                   |~~~~~~~~~~~~~~~~~~~~~~|    |\n                   |~~~~~~~~~~~~~~~~~~~~~~|    |\n                   |~~~~~~~~~~~~~~~~~~~~~~|    |\n                   |                      |    |\n                   |      BEER            |    |\n                   |     MARKET           |    |\n                   |                      |   /\n                   |                      |__/\n                   '----------------------'\n\n               ____                       __\n              |    |  GOOD BEER.          |\n              |____|  GOOD MARKET.        |\n                ||    GOOD MOOD.          |\n                ||\n             ___||___\n            /________");
}

int main() {
    init();
    greetings();
    storage *stor = storage_init();
    app_loop(stor);
    storage_free(stor);
}