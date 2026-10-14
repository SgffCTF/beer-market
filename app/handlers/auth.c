#include "auth.h"
#include "../storage/storage.h"

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

user *current_user = NULL;

void user_register(storage* stor) {
    char username[32];
    char password[32];
    
    printf("Username (max 32): ");
    if (read(STDIN_FILENO, username, sizeof(username)-1) <= 0) {
        printf("error reading username\n");
        return;
    }
    username[31] = '\x00';
    username[strcspn(username, "\n")] = '\x00';
    printf("Password (max 32): ");
    if (read(STDIN_FILENO, password, sizeof(password)-1) <= 0) {
        printf("error reading password\n");
        return;
    }
    password[31] = '\x00';
    password[strcspn(password, "\n")] = '\x00';

    int rc = create_storage_user(stor, username, password, false);
    switch (rc)
    {
    case 0:
        printf("user successfully registered\n");
        break;
    case 1:
        printf("error: max count of users\n");
        break;
    case 2:
        printf("error: user with this username already exists\n");
        break;
    default:
        break;
    }
}

int login(storage* stor) {
    char username[32];
    char password[32];
    
    printf("Username (max 32): ");
    if (read(STDIN_FILENO, username, sizeof(username)-1) <= 0) {
        printf("error reading username\n");
        return 1;
    }
    username[31] = '\x00';
    username[strcspn(username, "\n")] = '\x00';
    printf("Password (max 32): ");
    if (read(STDIN_FILENO, password, sizeof(password)-1) <= 0) {
        printf("error reading password\n");
        return 2;
    }
    password[31] = '\x00';
    password[strcspn(password, "\n")] = '\x00';

    current_user = find_user(stor, username, password);
    if (!current_user) {
        printf("error: incorrect username or password\n");
        return 3;
    }

    printf("Successfully login to %s\n", current_user->username);
    return 0;
}

void logout() {
    printf("Logout from %s\n", current_user->username);
    current_user = NULL;
}

void profile() {
    printf("=== Profile ===\nUsername: %s\nBalance: %u\nBeer drunk: %u\n", current_user->username, current_user->balance, current_user->drunk);
}