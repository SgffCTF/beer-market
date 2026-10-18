#ifndef STORAGE_H
#define STORAGE_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

struct beer {
    char name[128];
    unsigned int cost;
    bool bought;
};
typedef struct beer beer;

struct beer_storage {
    beer **data;
    size_t size;
    size_t capacity;
};
typedef struct beer_storage beer_storage;

struct user {
    char *username;
    char password[32];
    unsigned int balance;
    unsigned int drunk;
    beer_storage *beers;
    
    bool is_admin;
};
typedef struct user user;

struct user_storage {
    user **data;
    size_t size;
    size_t capacity;
};
typedef struct user_storage user_storage;

struct storage {
    struct user_storage *users;
    struct beer_storage *beers;
};
typedef struct storage storage;

storage* storage_init();
int create_storage_user(storage *stor, char *username, char *password, bool is_admin);
void storage_free(storage *stor);
user* find_user(storage *stor, char *username, char *password);
user* find_user_by_username(storage *stor, char *username);
int add_beer_to_user(beer *beer, user *user);
int free_beer(storage *stor, int beer_index);
int create_beer(storage *stor, char *name, size_t name_len, int cost);

#endif
