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
    int rc = free_beer(stor, beer_num-1);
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
    char name[150];
    unsigned int cost;

    if (!user->is_admin) {
        printf("error: not admin\n");
        return 3;
    }
    
    printf("Name: ");
    if (read(STDIN_FILENO, name, sizeof(name)-1) <= 0) {
        printf("error reading username\n");
        return 1;
    }
    name[149] = '\x00';
    name[strcspn(name, "\n")] = '\x00';

    printf("Cost: ");
    if (scanf("%u", &cost) <= 0) {
        printf("error reading cost\n");
        return 2;
    }

    int rc = create_beer(stor, name, cost);
    if (rc) {
        printf("error creating beer rc=%d\n", rc);
        return rc;
    }

    printf("Beer %s successfully created\n", name);
    return 0;
}