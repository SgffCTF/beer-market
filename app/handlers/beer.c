#include "auth.h"
#include "beer.h"
#include "../storage/storage.h"

#include <stdio.h>
#include <unistd.h>
#include <string.h>

void buy_beer(storage *stor, user *user, int beer_num) {
    if (beer_num < 1 || beer_num > stor->beers->size) {
        printf("error: incorrect beer number\n");
        return;
    }

    beer *beer = stor->beers->data[beer_num-1];
    int rc = add_beer_to_user(beer, user);
    switch (rc)
    {
    case 0:
        break;
    case 1:
        printf("error: beer limit\n");
        return;
    case 2:
        printf("error: beer already bought\n");
        return;
    case 3:
        printf("error: you already bought this beer\n");
        return;
    case 4:
        printf("error: not enough money\n");
        return;
    default:
        printf("error: unknown %d\n", rc);
        return;
    }
    beer->bought = true;
    user->balance -= beer->cost;
}

void drink_beer(storage *stor, user *user, int beer_num) {
    if (beer_num < 1 || beer_num > user->beers->size) {
        printf("error: incorrect beer number\n");
        return;
    }

    beer *beer = user->beers->data[beer_num-1];
    printf("Drinking beer %s...\n", beer->name);

    size_t market_index = 0;
    while (market_index < stor->beers->size &&
           stor->beers->data[market_index] != beer) {
        market_index++;
    }
    if (market_index == stor->beers->size) {
        printf("error: beer not found in market\n");
        return;
    }

    int rc = free_beer(stor, (int)market_index);
    if (rc) {
        printf("error: cannot free beer rc=%d\n", rc);
        return;
    }
    user->drunk++;
    printf("Beer has been drunk ;)\n");
}

void print_user_beer(user *user) {
    for (size_t i = 0; i < user->beers->size; ++i) {
        printf("%ld. %s\n", i + 1, user->beers->data[i]->name);
    }
}

void inventory(user *user) {
    if (user->beers->size == 0) {
        puts("Inventory is empty");
        return;
    }

    puts("=== INVENTORY ===");
    print_user_beer(user);
    puts("");
}

int new_beer(storage *stor, user *user) {
    char name[256] = { 0 };
    unsigned int cost;

    if (!user->is_admin) {
        printf("error: not admin\n");
        return 3;
    }
    
    printf("Name: ");
    int name_len = read(STDIN_FILENO, name, sizeof(name));
    if (name_len <= 0) {
        printf("error reading username\n");
        return 1;
    }
    name[name_len-1] = '\x00';

    printf("Cost: ");
    if (scanf("%u", &cost) <= 0) {
        printf("error reading cost\n");
        return 2;
    }
    getchar(); // read \n

    printf("Creating beer ");
    puts(name);
    int rc = create_beer(stor, name, name_len - 1, cost);
    if (rc) {
        printf("error creating beer rc=%d\n", rc);
        return rc;
    }

    printf("Beer %s successfully created\n", name);
    return 0;
}
