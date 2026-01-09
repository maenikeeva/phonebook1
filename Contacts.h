#pragma once
#include "Contact.h"
#include <fstream>
#include <algorithm>

using namespace std;

class PhoneBook {
private:
    vector<Contact> contacts;
    string filename;

public:
    PhoneBook(const string& file = "phonebook.txt");

    bool Add(const Contact& contact);
    bool Remove(const string& name, const string& surname);
    vector<Contact> search(const std::string& query) const;

    void sortByName();
    void sortBySurname();
    void sortByEmail();

    bool saveToFile() const;
    bool loadFromFile();

    vector<Contact> AllContacts() const;
    void ShowAll() const;

private:
    Contact parseContactFromString(const string& line) const;
    string convertContactToString(const Contact& contact) const;
};