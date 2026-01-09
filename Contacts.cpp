#include "PhoneBook.h"
#include <iostream>
#include <sstream>

using namespace std;

PhoneBook::PhoneBook(const string& file) : filename(file) {
    loadFromFile();
}

bool PhoneBook::Add(const Contact& contact) {
    if (!contact.getCheck()) {
        cout << "Данные указаны неверно!" << endl;
        return false;
    }
    contacts.push_back(contact);
    saveToFile();
    cout << "Контакт успешно добавлен!"<<endl;
    return true;
}

bool PhoneBook::Remove(const std::string& name, const std::string& surname) {
    auto it = remove_if(contacts.begin(), contacts.end(),
        [&](const Contact& c) {
            return c.getName() == name && c.getSurname() == surname;
        });

    if (it != contacts.end()) {
        contacts.erase(it, contacts.end());
        saveToFile();
        cout << "Контакт успешно удален!"<<endl;
        return true;
    }

    cout << "Контакт не найден!"<<endl;
    return false;
}



// Поиск
std::vector<Contact> PhoneBook::findByName(const std::string& name) const {
    std::vector<Contact> result;
    for (const auto& contact : contacts) {
        if (contact.getName() == name) {
            result.push_back(contact);
        }
    }
    return result;
}

vector<Contact> PhoneBook::findBySurname(const std::string& surname) const {
    vector<Contact> result;
    for (const auto& contact : contacts) {
        if (contact.getSurname() == surname) {
            result.push_back(contact);
        }
    }
    return result;
}

std::vector<Contact> PhoneBook::findByEmail(const std::string& email) const {
    std::vector<Contact> result;
    for (const auto& contact : contacts) {
        if (contact.getEmail() == email) {
            result.push_back(contact);
        }
    }
    return result;
}

std::vector<Contact> PhoneBook::search(const std::string& query) const {
    std::vector<Contact> result;
    for (const auto& contact : contacts) {
        if (contact.getName().find(query) != std::string::npos ||
            contact.getSurname().find(query) != std::string::npos ||
            contact.getEmail().find(query) != std::string::npos) {
            result.push_back(contact);
        }
    }
    return result;
}

// Сортировка
void PhoneBook::sortByName() {
    std::sort(contacts.begin(), contacts.end(),
        [](const Contact& a, const Contact& b) {
            return a.getName() < b.getName();
        });
}

void PhoneBook::sortBySurname() {
    std::sort(contacts.begin(), contacts.end(),
        [](const Contact& a, const Contact& b) {
            return a.getSurname() < b.getSurname();
        });
}

void PhoneBook::sortByEmail() {
    std::sort(contacts.begin(), contacts.end(),
        [](const Contact& a, const Contact& b) {
            return a.getEmail() < b.getEmail();
        });
}

// Работа с файлом
bool PhoneBook::saveToFile() const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Ошибка открытия файла для записи!\n";
        return false;
    }

    for (const auto& contact : contacts) {
        file << convertContactToString(contact) << "\n";
    }

    file.close();
    return true;
}
bool PhoneBook::loadFromFile() {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Файл не найден, будет создан новый.\n";
        return false;
    }

    contacts.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            Contact contact = parseContactFromString(line);
            if (contact.getCheck()) {
                contacts.push_back(contact);
            }
        }
    }

    file.close();
    std::cout << "Загружено контактов: " << contacts.size() << "\n";
    return true;
}

// Вспомогательные методы для сериализации
std::string PhoneBook::convertContactToString(const Contact& contact) const {
    std::stringstream ss;
    ss << contact.getName() << "|"
        << contact.getSurname() << "|"
        << contact.getMiddleName() << "|"
        << contact.getEmail() << "|"
        << contact.getAdress() << "|"
        << contact.getDateOfBirth();

    // Сериализация телефонов
    auto phones = contact.getAllPhones();
    ss << "|";
    for (size_t i = 0; i < phones.size(); ++i) {
        if (i > 0) ss << ";";
        ss << phones[i].first << ":" << phones[i].second;
    }

    return ss.str();
}

Contact PhoneBook::parseContactFromString(const std::string& line) const {
    std::stringstream ss(line);
    std::string name, surname, middlename, email, address, birthdate, phonesStr;

    std::getline(ss, name, '|');
    std::getline(ss, surname, '|');
    std::getline(ss, middlename, '|');
    std::getline(ss, email, '|');
    std::getline(ss, address, '|');
    std::getline(ss, birthdate, '|');
    std::getline(ss, phonesStr);

    // Создаем контакт с первым телефоном (берем первый из списка)
    std::string firstPhone = "";
    PhoneType firstType = PhoneType::work;

    if (!phonesStr.empty()) {
        std::stringstream phonesStream(phonesStr);
        std::string phoneEntry;
        if (std::getline(phonesStream, phoneEntry, ';')) {
            size_t colonPos = phoneEntry.find(':');
            if (colonPos != std::string::npos) {
                firstPhone = phoneEntry.substr(0, colonPos);
                std::string typeStr = phoneEntry.substr(colonPos + 1);
                // Преобразование строки типа в enum (упрощенно)
                if (typeStr == "Домашний") firstType = PhoneType::home;
                else if (typeStr == "Служебный") firstType = PhoneType::official;
                else firstType = PhoneType::work;
            }
        }
    }

    Contact contact(name, surname, email, firstPhone, firstType);

    // Устанавливаем остальные поля
    contact.setMiddleName(middlename);
    contact.setAdress(address);
    contact.setDateOfBirth(birthdate);

    // Добавляем остальные телефоны
    if (!phonesStr.empty()) {
        std::stringstream phonesStream(phonesStr);
        std::string phoneEntry;
        bool first = true;
        while (std::getline(phonesStream, phoneEntry, ';')) {
            if (first) {
                first = false;
                continue; // Первый телефон уже добавлен при создании
            }

            size_t colonPos = phoneEntry.find(':');
            if (colonPos != std::string::npos) {
                std::string phone = phoneEntry.substr(0, colonPos);
                std::string typeStr = phoneEntry.substr(colonPos + 1);

                PhoneType type = PhoneType::work;
                if (typeStr == "Домашний") type = PhoneType::home;
                else if (typeStr == "Служебный") type = PhoneType::official;

                contact.addNumber(phone, type);
            }
        }
    }

    return contact;
}

// Получение данных
std::vector<Contact> PhoneBook::getAllContacts() const {
    return contacts;
}

size_t PhoneBook::getContactCount() const {
    return contacts.size();
}
void PhoneBook::displayAll() const {
    if (contacts.empty()) {
        std::cout << "Телефонная книга пуста.\n";
        return;
    }

    std::cout << "=== ТЕЛЕФОННАЯ КНИГА ===\n";
    for (size_t i = 0; i < contacts.size(); ++i) {
        const auto& contact = contacts[i];
        std::cout << i + 1 << ". " << contact.getName() << " "
            << contact.getSurname() << " - " << contact.getEmail() << "\n";

        auto phones = contact.getAllPhones();
        for (const auto& phone : phones) {
            std::cout << "   " << phone.second << ": " << phone.first << "\n";
        }
        std::cout << "---\n";
    }
}