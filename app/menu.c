#include "handlers/auth.h"
#include "handlers/beer.h"
#include "storage/storage.h"

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void app_exit() {
    exit(1);
}

void menu1() {
    printf("1. Login\n2. Register\n3. Exit\n");
}

int menu2(storage *stor) {
    int handler_num;

    printf("1. Buy beer\n2. Drink beer\n3. Inventory\n4. Profile\n5. Logout\n6. Exit\n");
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
        handler_num = choice(current_user->beers->size);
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
        return 1;
    case 6:
        app_exit();
    default:
        break;
    }
    return 0;
}

int menu2_admin(storage *stor) {
    int handler_num;

    printf("1. Create beer\n2. Logout\n3. Exit\n");
    putchar('>');

    handler_num = choice(3);
    switch (handler_num)
    {
    case 1:
        putchar('>');
        new_beer(stor, current_user);
        break;
    case 2:
        logout();
        return 1;
    case 3:
        app_exit();
    default:
        break;
    }
    return 0;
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
    int ch = getchar();
    size_t value = 0;
    int valid = 1;
    int has_digit = 0;

    while (ch != '\n' && ch != EOF) {
        if (ch < '0' || ch > '9') {
            valid = 0;
        } else {
            size_t digit = (size_t)(ch - '0');
            has_digit = 1;
            if (value > size / 10 ||
                (value == size / 10 && digit > size % 10)) {
                valid = 0;
            } else if (valid) {
                value = value * 10 + digit;
            }
        }
        ch = getchar();
    }

    if (!valid || !has_digit || value == 0 || value > size || value > INT_MAX) {
        return -1;
    }

    return (int)value;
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
        int ret;
        if (current_user->is_admin) {
            ret = menu2_admin(stor);
        } else {
            ret = menu2(stor);
        }
        
        if (ret == 1) {
            stage = 1;
            goto menu1_tag;
        }
    }
}
