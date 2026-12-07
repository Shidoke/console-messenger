#include "Chat.h"

using namespace std;

/* Реализация Истории Переписок */

template <typename T>
void ChatHistory<T>::Add(const T& item) {
    records.push_back(item); /*закидываем результат T под конец вектора */ 
}

template <typename T>
void ChatHistory<T>::PrintAll() const {
    if (records.empty()) {
        cout << "[History is empty]\n";
        return;
    }

    for (const auto& item : records) { /* автоматически определяет тип, далее для каждого элемента item из records */ 
        cout << "  " << item << "\n";
    }
}

template class ChatHistory<string>; /* можно конечно использовать Message но нам достачно просто строки */

/* реализуем класс Message */

Message::Message(string WhoSended, string WhoReceived, string Text) : sender(WhoSended), receiver(WhoReceived), text(Text) {}
/* Инициализируем строки для сообщений */

string Message::format() const {
 

    if (receiver.empty()) {
        return "[Global] " + sender + ": " + text;
    } 
    else { 
        return "[Private] " + sender + " -> " + receiver + ": " + text;
    }
}

User::User() {}
User::User(string WhatLogin, string WhatPass, string name) : Login(WhatLogin), Password(WhatPass), Username(name) {}

string User::getLogin() const { return Login; }
string User::getName() const { return Username; }
bool User::authenticate(string PasswordInput) const { return Password == PasswordInput; }



Chat::Chat() : CurrentUser(nullptr) {}

void Chat::UserRegister() {
    string login, password, name;

    cout << "Enter your new login: "; cin >> login;

    if (users.find(login) != users.end()) {
        cout << "Err: User with that nickname already exists.\n";
        return;
    }

    cout << "Enter password: "; cin >> password;
    cout << "Enter your name: "; cin >> name;

    users[login] = User(login, password, name);
    cout << "registration is complete, now try to log in!\n";
}
/* строим процесс захода через*/
void Chat::UserLogin() {
    string login, password;
    cout << "Login: "; cin >> login;
    cout << "Password: "; cin >> password;

    try {
        if (users.find(login) == users.end()) throw runtime_error("User not found!");
        if (!users[login].authenticate(password)) throw runtime_error("Incorrect password!");

        CurrentUser = &users[login]; /* берется адрес юзера в памяти через оператор &*/
        cout << "Welcome back, " << CurrentUser->getName() << "!\n";
    } catch (const exception& e) {
        cout << "Login failed: " << e.what() << "\n";
    }
}

void Chat::MessageSend() {
    if (!CurrentUser) return;

    string type;
    cout << "Send to (1) Specific person or (2) Everyone? "; cin >> type;

    string text;
    cout << "enter message!: ";
    cin.ignore(); /* пропускаем строку чтобы бралось то, что нужно */
    getline(cin, text);

    if (type == "1") {
        string targetLogin;
        cout << "enter who you want to write it to (login): "; cin >> targetLogin;

        if (users.find(targetLogin) == users.end()) {
            cout << "Err: User not found.\n";
            return;
        }

        Message msg(CurrentUser -> getLogin(), targetLogin, text);
        privateHistory[CurrentUser -> getLogin()].Add(msg.format()); /* отправляем отформатированное сообщение в историю отправителя */
        cout << "Message was successfully sent.\n";
    }
    else {
        Message msg(CurrentUser -> getLogin(), "", text); 
        GlobalHistory.Add(msg.format());
        cout << "Message has been broadcasted to everyone.\n";
    }
}

void Chat::HistoryView() {
    if (!CurrentUser) return;

    cout << "\n GLOBAL  CHAT  \n";
    GlobalHistory.PrintAll();

    cout << "\n PRIVATE  CHATS  \n";
    privateHistory[CurrentUser -> getLogin()].PrintAll();
    cout << "-----------------------\n";
}

void Chat::logout() {
    CurrentUser = nullptr;
    cout << "Logged out.\n";
}

bool Chat::isLoggedIn() const { return CurrentUser != nullptr; } /* проверка авторизации до и после входа */