#include <iostream>
using namespace std;

int main() {
    int n;
    const int MAX_LEN = 100;

    cout << "Введите количество строк: ";
    cin >> n;
    cin.ignore();

    char** arr = new char*[n];
    for (int i = 0; i < n; i++) {
        arr[i] = new char[MAX_LEN];
    }

    cout << "Введите строки:" << endl;
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ": ";
        cin.getline(arr[i], MAX_LEN);
    }

    int new_n = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i][0] != 'a' && arr[i][0] != 'A') {
            new_n++;
        }
    }

    char** res = new char*[new_n];
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i][0] != 'a' && arr[i][0] != 'A') {
            res[j] = new char[MAX_LEN];
            for (int k = 0; k < MAX_LEN; k++) {
                res[j][k] = arr[i][k];
                if (arr[i][k] == '\0') break;
            }
            j++;
        }
    }

    cout << "\nНовый массив:" << endl;
    for (int i = 0; i < new_n; i++) {
        cout << res[i] << endl;
    }

    for (int i = 0; i < n; i++) {
        delete[] arr[i];
    }
    delete[] arr;

    for (int i = 0; i < new_n; i++) {
        delete[] res[i];
    }
    delete[] res;

    return 0;
}
