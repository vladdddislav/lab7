#include <iostream>
#include <cstring>  
#include <Windows.h>

using namespace std;

bool has0(const char* word) {
        for (int32_t i = 0; word[i] != '\0'; ++i) {
            if (word[i] == '0') {
                return true;
            }
    }
    return false;
}

bool isDigitsOnly(const char* word) {
    if (word == nullptr || *word == '\0') {
        return false;
    }

    for (int32_t i = 0; word[i] != '\0'; ++i) {
        if (!isdigit(word[i])) {
            return false;
        }
    }
    return true; 
}

int countZeros(const char* word) {
    int count = 0;
    for (int32_t i = 0; word[i] != '\0'; ++i) {
        if (word[i] == '0') {
            ++count;
        }
    }
    return count;
}

void outputWords(char* words[], int32_t size) {
    for (int32_t i = 0; i < size; ++i) {
        cout << words[i] << " ";
    }
    cout << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    try {
        char stroke[301]; 
        cout << "Input your string \n";
        cin.getline(stroke, 301);

        if (strlen(stroke) == 0) {
            throw "Your stroke is empty. Please, try to input something";
        }

        int maxZeros = 0;
        char temp[301];

        strcpy_s(temp, sizeof(temp), stroke);

        char* context = nullptr;
        char* token = strtok_s(temp, " ", &context);
        while (token != nullptr) {
            if (has0(token)) {
                int zeros = countZeros(token);
                if (zeros > maxZeros) {
                    maxZeros = zeros;
                }
            }
            token = strtok_s(nullptr, " ", &context);
        }

        char* neededWords[100];
        int32_t count = 0;
        context = nullptr;
        token = strtok_s(stroke, " ", &context);
        while (token != nullptr) {
            
            if (has0(token) && isDigitsOnly(token)) {
                    int32_t zeros = countZeros(token);
                    if (zeros == maxZeros) {
                        neededWords[count] = token;
                        ++count;
                    }
                }
            
            token = strtok_s(nullptr, " ", &context);
        }

        cout << "The only (or next-to-last) word with max quantity of 0 in it which consists only of digits\n";
        if (count == 0) {
            cout << "There are no words with zeros which consist only of digits";
        }
        else if (count == 1) {
                    cout << neededWords[0];
                }
        else if (count > 1) {
                    cout << neededWords[count - 2];
                }
            }
    catch (const char* msg) {
        cout << "Exception found: " << msg << endl;
    }

    return 0;
}
