#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

// ------------------------------------------------------------
// Функція, що рахує додатні, від’ємні, нульові числа та слова у рядку
// ------------------------------------------------------------
void analyzeLine(const string& line, int& pos, int& neg, int& zero, int& words) {
    pos = neg = zero = words = 0;

    stringstream ss(line);
    string token;

    while (ss >> token) {
        bool isNumber = true;
        int i = 0;

        // дозволити '-' на початку
        if (token[0] == '-' && token.size() > 1) i = 1;

        for (; i < token.size(); i++) {
            if (!isdigit(token[i])) {
                isNumber = false;
                break;
            }
        }

        if (isNumber) {
            int value = stoi(token);
            if (value > 0) pos++;
            else if (value < 0) neg++;
            else zero++;
        }
        else {
            words++;
        }
    }
}

// ------------------------------------------------------------
// Читання з файлу та запис аналізу в інший файл
// ------------------------------------------------------------
void processFile(const string& inputName, const string& outputName) {
    ifstream fin(inputName);
    ofstream fout(outputName);

    if (!fin) {
        cout << "Error opening inner file!\n";
        return;
    }
    if (!fout) {
        cout << "Error openin outer file!\n";
        return;
    }

    string line;
    int lineNum = 1;

    while (getline(fin, line)) {
        int pos, neg, zero, words;
        analyzeLine(line, pos, neg, zero, words);

        fout << "Row " << lineNum++ << ":\n";
        fout << "  Dodatni numbers: " << pos << "\n";
        fout << "  Videmni numbers: " << neg << "\n";
        fout << "  Nyliovy numbers: " << zero << "\n";
        fout << "  Words: " << words << "\n\n";
    }

    cout << "Result succesfully written in file: " << outputName << endl;
}

// ------------------------------------------------------------
// Створення текстового файлу вручну (користувач вводить рядки)
// ------------------------------------------------------------
void createFile(const string& fileName) {
    ofstream fout(fileName);
    if (!fout) {
        cout << "Error! Unable to create file.\n";
        return;
    }

    cout << "Enter text (to finish enter - END):\n";

    cin.ignore();
    string line;
    while (true) {
        getline(cin, line);
        if (line == "END") break;
        fout << line << "\n";
    }

    cout << "File succesfully created!\n";
}

// ------------------------------------------------------------
// Меню
// ------------------------------------------------------------
int menu() {
    cout << "\n========== M E N U ==========\n";
    cout << "1. Create txt file\n";
    cout << "2. Check file and enter result in other\n";
    cout << "0. Exit\n";
    cout << "Your choice: ";

    int m;
    cin >> m;
    return m;
}

// ------------------------------------------------------------
// Головна функція
// ------------------------------------------------------------
int main() {
    string inputFile, outputFile;

    int choice;
    do {
        choice = menu();

        switch (choice) {
        case 1:
            cout << "Enter filename to create: ";
            cin >> inputFile;
            createFile(inputFile);
            break;

        case 2:
            cout << "Enter filename to read: ";
            cin >> inputFile;
            cout << "Enter filename for zapis: ";
            cin >> outputFile;
            processFile(inputFile, outputFile);
            break;

        case 0:
            cout << "Exit...\n";
            break;

        default:
            cout << "Wrong choice!\n";
        }
    } while (choice != 0);

    return 0;
}
