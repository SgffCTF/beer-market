#include "auth.h"
#include "../storage/storage.h"

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

user *current_user = NULL;

static char *read_username(void) {
    size_t capacity = 128;
    size_t length = 0;
    char *username = malloc(capacity);
    if (!username) {
        printf("error allocating username\n");
        return NULL;
    }

    for (;;) {
        int ch = getchar();
        if (ch == '\n' || ch == EOF) {
            if (ch == EOF && length == 0) {
                free(username);
                printf("error reading username\n");
                return NULL;
            }
            break;
        }

        if (length == 640) {
            while (ch != '\n' && ch != EOF) {
                ch = getchar();
            }
            free(username);
            printf("error: username is longer than 300 bytes\n");
            return NULL;
        }

        if (length + 1 >= capacity) {
            size_t new_capacity = capacity + 128;
            char *new_username = realloc(username, new_capacity);
            if (!new_username) {
                free(username);
                printf("error allocating username\n");
                return NULL;
            }
            username = new_username;
            capacity = new_capacity;
        }

        username[length++] = (char)ch;
    }

    username[length] = '\0';
    return username;
}

void user_register(storage* stor) {
    char *username;
    char password[32];
    
    printf("Username (max 300 bytes): ");
    username = read_username();
    if (!username) {
        return;
    }
    printf("Password (max 32): ");
    if (read(STDIN_FILENO, password, sizeof(password)-1) <= 0) {
        printf("error reading password\n");
        free(username);
        return;
    }
    password[31] = '\x00';
    password[strcspn(password, "\n")] = '\x00';

    int rc = create_storage_user(stor, username, password, false);
    free(username);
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
    char *username;
    char password[32];
    
    printf("Username (max 300 bytes): ");
    username = read_username();
    if (!username) {
        return 1;
    }
    printf("Password (max 32): ");
    if (read(STDIN_FILENO, password, sizeof(password)-1) <= 0) {
        printf("error reading password\n");
        free(username);
        return 2;
    }
    password[31] = '\x00';
    password[strcspn(password, "\n")] = '\x00';

    current_user = find_user(stor, username, password);
    free(username);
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
