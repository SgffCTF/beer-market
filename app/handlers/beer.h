#ifndef BEER_H
#define BEER_H

void buy_beer(storage *stor, user *user, int beer_num);
void drink_beer(storage *stor, user *user, int beer_num);
void inventory(user *user);
void print_user_beer(user *user);
int new_beer(storage *stor, user *user);

#endif