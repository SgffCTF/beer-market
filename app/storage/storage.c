#include "storage.h"

#include <stdbool.h>
#include <string.h>
#include <malloc.h>

static const int user_capacity = 10;
static const int beer_market_capacity = 100;
static const int user_beer_capacity = 10;
static const unsigned int initial_user_balance = 1337;

int create_beer(storage *stor, char *name, int cost) {
    if (stor->beers->size >= stor->beers->capacity) {
        return 1;
    }

    beer *new_beer = malloc(sizeof(beer));
    if (!new_beer) {
        printf("error: malloc\n");
        return 2;
    }
    strcpy(new_beer->name, name);
    new_beer->cost = cost;
    stor->beers->data[stor->beers->size] = new_beer;
    stor->beers->size++;
    return 0;
}

storage* storage_init() {
    storage *stor = malloc(sizeof(storage));
    
    stor->users = malloc(sizeof(user_storage));
    if (!stor->users) {
        printf("error: malloc\n");
        return NULL;
    }
    stor->users->data = malloc(sizeof(user) * user_capacity);
    if (!stor->users->data) {
        printf("error: malloc\n");
        return NULL;
    }
    stor->users->size = 0;
    stor->users->capacity = user_capacity;
    stor->beers = malloc(sizeof(beer_storage));
    if (!stor->beers) {
        printf("error: malloc\n");
        return NULL;
    }
    stor->beers->data = malloc(sizeof(beer) * beer_market_capacity);
    if (!stor->beers->data) {
        printf("error: malloc\n");
        return NULL;
    }
    stor->beers->size = 0;
    stor->beers->capacity = beer_market_capacity;

    int rc = create_beer(stor, "Baltika 9", 79);
    if (rc) {
        printf("error: create beer %d\n", rc);
        return NULL;
    }
    rc = create_beer(stor, "Franziskaner", 105);
    if (rc) {
        printf("error: create beer %d\n", rc);
        return NULL;
    }
    rc = create_beer(stor, "Baltika 3", 74);
    if (rc) {
        printf("error: create beer %d\n", rc);
        return NULL;
    }
    rc = create_beer(stor, "Houegarden", 80);
    if (rc) {
        printf("error: create beer %d\n", rc);
        return NULL;
    }
    rc = create_beer(stor, "Spaten", 119);
    if (rc) {
        printf("error: create beer %d\n", rc);
        return NULL;
    }
    rc = create_beer(stor, "Heineken", 119);
    if (rc) {
        printf("error: create beer %d\n", rc);
        return NULL;
    }
    rc = create_beer(stor, "Krusovice", 89);
    if (rc) {
        printf("error: create beer %d\n", rc);
        return NULL;
    }
    rc = create_beer(stor, "Miller", 89);
    if (rc) {
        printf("error: create beer %d\n", rc);
        return NULL;
    }
    rc = create_beer(stor, "Kozel temniy", 89);
    if (rc) {
        printf("error: create beer %d\n", rc);
        return NULL;
    }
    rc = create_beer(stor, "Kozel svetliy", 89);
    if (rc) {
        printf("error: create beer %d\n", rc);
        return NULL;
    }

    return stor;
}

int create_storage_user(storage *stor, char *username,
                        char *password, bool is_admin) {
    if (stor->users->size >= stor->users->capacity) {
        return 1;
    }

    if (find_user_by_username(stor, username)) {
        return 2;
    }

    user *created_user = calloc(1, sizeof *created_user);
    if (!created_user) {
        return 3;
    }

    created_user->beers = calloc(1, sizeof *created_user->beers);
    if (!created_user->beers) {
        free(created_user);
        return 3;
    }

    created_user->beers->data = calloc(
        user_beer_capacity,
        sizeof *created_user->beers->data
    );

    if (!created_user->beers->data) {
        free(created_user->beers);
        free(created_user);
        return 3;
    }

    created_user->beers->size = 0;
    created_user->beers->capacity = user_beer_capacity;
    created_user->balance = initial_user_balance;
    created_user->is_admin = is_admin;

    strcpy(created_user->username, username);
    strcpy(created_user->password, password);

    stor->users->data[stor->users->size] = created_user;
    stor->users->size++;

    return 0;
}

int add_beer_to_user(beer *new_beer, user *user) {
    if (user->beers->size >= user->beers->capacity) {
        return 1;
    }
    // check duplicate
    for (size_t i = 0; i < user->beers->size; ++i) {
        if (user->beers->data[i] == new_beer) {
            return 2;
        }
    }
    if (new_beer->bought) {
        return 3;
    }
    if (new_beer->cost > user->balance) {
        return 4;
    }

    user->beers->data[user->beers->size] = new_beer;
    user->beers->size++;
    return 0;
}

int free_beer(storage *stor, int beer_index) {
    if (beer_index < 0 || beer_index >= stor->beers->size) {
        return 1;
    }

    beer *beer_ptr = stor->beers->data[beer_index];

    if (beer_ptr->bought) {
        for (size_t i = 0; i < stor->users->size; ++i) {
            beer_storage *user_beer_storage = stor->users->data[i]->beers;
            for (size_t j = 0; j < user_beer_storage->size; ++j) {
                if (user_beer_storage->data[j] == beer_ptr) {
                    for (size_t k = j; k + 1 < user_beer_storage->size; ++k) {
                        user_beer_storage->data[k] = user_beer_storage->data[k + 1];
                    }
                    user_beer_storage->size--;
                    user_beer_storage->data[user_beer_storage->size] = NULL;
                    break;
                }
            }
        }
    }

    for (size_t i = (size_t)beer_index; i + 1 < stor->beers->size; ++i) {
        stor->beers->data[i] = stor->beers->data[i + 1];
    }
    stor->beers->size--;
    stor->beers->data[stor->beers->size] = NULL;

    free(beer_ptr);
    return 0;
}

user* find_user_by_username(storage *stor, char *username) {
    for (size_t i = 0; i < stor->users->size; ++i) {
        if (strcmp(stor->users->data[i]->username, username) == 0) {
            return stor->users->data[i];
        }
    }
    return NULL;
}

user* find_user(storage *stor, char *username, char *password) {
    for (size_t i = 0; i < stor->users->size; ++i) {
        user *u = stor->users->data[i];
        if (strcmp(u->username, username) == 0 && strcmp(u->password, password) == 0) {
            return u;
        }
    }
    return NULL;
}

void user_free(user *u) {
    free(u->beers->data);
    free(u->beers);
    free(u);
}

void storage_free(storage *stor) {
    for (size_t i = 0; i < stor->users->size; ++i) {
        user_free(stor->users->data[i]);
    }
    for (int i = 0; i < stor->beers->size; ++i) {
        free(stor->beers->data[i]);
    }
    free(stor->users);
    free(stor->beers);
    free(stor);
}
