#include <iostream>



const int MAX_SIZE = 256;

bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool isLower(char c) {
    return c >= 'a' && c <= 'z';
}

char toUpper(char c) {
    if (isLower(c)) {
        return c - ('a' - 'A'); 
    }
    return c;
}

void capitalizeWords(const char* input, char* output) {
    int i = 0;
    bool isNewWord = true; 

    while (input[i] != '\0') {
        char currentChar = input[i];

        if (isNewWord && isLower(currentChar)) {
            output[i] = toUpper(currentChar);
        }
        else {
            output[i] = currentChar;
        }

        
        if (isLetter(currentChar)) {
            isNewWord = false;
        }
        else {
            isNewWord = true;
        }

        i++;
    }
    output[i] = '\0'; 
}

int main() {
    char input[MAX_SIZE];
    char output[MAX_SIZE];

    std::cout << "Введите строку (латиница): ";
    std::cin.getline(input, MAX_SIZE);

    capitalizeWords(input, output);

    std::cout << "Результат: " << output << std::endl;

    return 0;
}
