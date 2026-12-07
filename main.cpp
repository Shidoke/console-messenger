#include <iostream>
#include "Chat.h"

using namespace std;

int main() {
    Chat chat;
    int choice;

    while (true) {
        cout << "\n Welcome to Console Chat! \n";
        if (!chat.isLoggedIn()) {

            cout << "1. Register\n2. Login\n3. exit \nchoose: ";
            cin >> choice;

            if (choice == 1) chat.UserRegister();
            else if (choice == 2) chat.UserLogin();
            else if (choice == 3) break;
        }
        else {

            cout << "1. Send a message!\n2. View a history\n3. Logout\nchoose: ";
            cin >> choice;

            if (choice == 1) chat.MessageSend();
            else if (choice == 2) chat.HistoryView();
            else if (choice == 3) chat.logout();
        }
    }
     return 0;
}