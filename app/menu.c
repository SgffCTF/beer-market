#include "handlers/auth.h"
#include "handlers/beer.h"
#include "storage/storage.h"

#include <stdio.h>
#include <stdlib.h>

void app_exit() {
    exit(1);
}

void menu1() {
    printf("1. Login\n2. Register\n3. Exit\n");
}

void menu2() {
    printf("1. Buy beer\n2. Drink beer\n3. Inventory\n4. Profile\n5. Logout\n6. Exit\n");
}

void beer_menu(storage *stor) {
    for (size_t i = 0; i < stor->beers->size; ++i) {
        printf("%ld. %s", i + 1, stor->beers->data[i]->name);
        if (stor->beers->data[i]->bought) {
            printf(" [SOLD]\n");
        } else {
            puts("");
        }
    }
}

int choice(size_t size) {
    char ch = getchar();
    while (getchar() != '\n') {}
    
    int ch_num = ch - '0';
    if (ch_num < 1 || ch_num > size) {
        return -1;
    }

    return ch_num;
}

void app_loop(storage* stor) {
    int handler_num;
    int rc;
    int stage = 1;
menu1_tag:
    while (stage == 1) {
        menu1();
        putchar('>');

        handler_num = choice(3);
        switch (handler_num)
        {
        case 1:
            rc = login(stor);
            if (!rc) {
                stage = 2;
            }
            break;
        case 2:
            user_register(stor);
            break;
        case 3:
            app_exit();
        default:
            printf("error: incorrect menu choice\n");
            break;
        }
    }

    while (stage == 2) {
        menu2();
        putchar('>');
        
        handler_num = choice(6);
        switch (handler_num)
        {
        case 1:
            beer_menu(stor);
            putchar('>');
            handler_num = choice(stor->beers->size);
            buy_beer(stor, current_user, handler_num);
            break;
        case 2:
            print_user_beer(current_user);
            putchar('>');
            handler_num = choice(stor->beers->size);
            drink_beer(stor, current_user, handler_num);
            break;
        case 3:
            inventory(current_user);
            break;
        case 4:
            profile(current_user);
            break;
        case 5:
            logout();
            stage = 1;
            goto menu1_tag;
            break;
        case 6:
            app_exit();
        default:
            break;
        }
    }
}