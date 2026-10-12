#ifndef AUTH_H
#define AUTH_H

#include "../storage/storage.h"

extern user *current_user;

void user_register(storage* stor);
int login(storage* stor);
void logout();
void profile();

#endif