#include <iostream>
#include <fstream>
#include <Windows.h>
using namespace std;

int edges[100][2];     // список ребер
int inDeg[50];         // вхідні степені
int outDeg[50];        // вихідні степені

void readGraph(int& n, int& m, int edges[][2], string filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Помилка відкриття файлу!\n";
        exit(1);
    }

    fin >> n >> m;
    for (int i = 0; i < m; i++) {
        fin >> edges[i][0] >> edges[i][1];
    }
    fin.close();
}

void analyzeGraph(int n, int m, int edges[][2]) {
    // 1. Обнулення масивів
    for (int i = 0; i < n; i++) {
        inDeg[i] = 0;
        outDeg[i] = 0;
    }

    // 2. Підрахунок степенів
    for (int k = 0; k < m; k++) {
        int v = edges[k][0] - 1; // вершина початку
        int u = edges[k][1] - 1; // вершина кінця
        outDeg[v]++;
        inDeg[u]++;
    }

    // 3. Виведення степенів вершин
    cout << "\nСтепені вершин:\n";
    for (int i = 0; i < n; i++) {
        cout << "Вершина " << i + 1
            << ": вихідна = " << outDeg[i]
            << ", вхідна = " << inDeg[i]
                << ", повна = " << outDeg[i] + inDeg[i] << endl;
    }

    // 4. Перевірка на однорідність
    int baseDegree = inDeg[0] + outDeg[0];
    bool regular = true;
    for (int i = 1; i < n; i++) {
        if ((inDeg[i] + outDeg[i]) != baseDegree) {
            regular = false;
            break;
        }
    }

    if (regular)
        cout << "\nГраф є однорідним зі степенем " << baseDegree << ".\n";
    else
        cout << "\nГраф не є однорідним.\n";

    // 5. Висячі та ізольовані вершини
    cout << "\nІзольовані вершини: ";
    bool iso = false;
    for (int i = 0; i < n; i++) {
        if (inDeg[i] + outDeg[i] == 0) {
            cout << i + 1 << " ";
            iso = true;
        }
    }
    if (!iso) cout << "немає";

    cout << "\nВисячі вершини: ";
    bool hang = false;
    for (int i = 0; i < n; i++) {
        if (inDeg[i] + outDeg[i] == 1) {
            cout << i + 1 << " ";
            hang = true;
        }
    }
    if (!hang) cout << "немає";
    cout << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string inputFile;
    cout << "Введіть ім'я вхідного файлу: ";
    cin >> inputFile;

    int n, m;
    readGraph(n, m, edges, inputFile);
    analyzeGraph(n, m, edges);

    return 0;
}
