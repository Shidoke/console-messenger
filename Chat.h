#ifndef CHAT_H
#define CHAT_H

#include <iostream>
#include <string>
#include <vector> /* для истории переписки*/
#include <map>
#include <stdexcept>


using std::string;
using std::map;

template <typename T> /* обьявляем тип данных */

class ChatHistory {
    public: 
        void Add (const T& item); /* лишний раз чтобы не копировать */
        void PrintAll() const;
    private:
        std::vector<T> records; 
};

class Message {
    public:
        string sender;
        string receiver;
        string text;
    
        Message (string WhoSended, string WhoReceived, string Text);
        string format() const;
};

class User {
    private:
        string Login;
        string Password;
        string Username;
    public:
        User();
        User(string WhatLogin, string WhatPass, string Name);
        string getLogin() const;
        string getName() const;
        bool authenticate(string PasswordInput) const;
};

class Chat {
    private:
        map<string, User> users;
        ChatHistory<string> GlobalHistory;
        map<string, ChatHistory<string>> privateHistory;
        User* CurrentUser;
    public:
        Chat();
        void UserRegister();
        void UserLogin();
        void MessageSend();
        void HistoryView();
        void logout();
        bool isLoggedIn() const;
};

#endif


