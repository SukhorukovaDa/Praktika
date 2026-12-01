#include <iostream>
#include <string>
#include <algorithm> // для замены запятой на точку

using namespace std;

// Структура предметной области (Вариант 5 Пациенты)
struct Patient {
    string fullName;    // ФИО
    int policyNumber;   // номер полиса
    double temperature; // температура
    bool needsHospital; // требуется госпитализация
};

// Структура узла односвязного списка
struct Node {
    Patient data; // полезные данные
    Node* next;   // указатель на следующий узел
};

// Добавление элемента в конец списка (чтобы пациенты шли по порядку ввода)
void pushBack(Node*& head, Patient newPatient) {
    Node* newNode = new Node{ newPatient, nullptr };
    if (head == nullptr) {
        head = newNode;
        return;
    }
    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
}

// Безопасный ввод данных одного пациента
Patient inputPatient() {
    Patient p;

    cout << "Введите ФИО пациента: ";
    getline(cin >> ws, p.fullName);

    cout << "Введите номер полиса (только цифры): ";
    while (!(cin >> p.policyNumber)) { // защита от ошибки, если ввели не число
        cout << "Ошибка! Введите полис цифрами: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    cout << "Введите температуру (например, 36.6): ";
    string tempStr;
    cin >> tempStr;
    // Меняем запятую на точку, если пользователь ввел 36,6
    replace(tempStr.begin(), tempStr.end(), ',', '.');
    p.temperature = stod(tempStr);

    int hosp;
    cout << "Требуется госпитализация? (1 - Да, 0 - Нет): ";
    while (!(cin >> hosp) || (hosp != 0 && hosp != 1)) {
        cout << "Ошибка! Введите 1 (Да) или 0 (Нет): ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    p.needsHospital = (hosp == 1);

    return p;
}

// Вывод всего списка на экран
void printList(const Node* head) {
    if (head == nullptr) {
        cout << "Список пациентов пуст." << endl;
        return;
    }

    const Node* current = head;
    int index = 1;
    cout << "\n=== Список всех пациентов ===" << endl;
    while (current != nullptr) {
        cout << index << ". ФИО: " << current->data.fullName
             << " | Полис: " << current->data.policyNumber
             << " | Температура: " << current->data.temperature << " °C"
             << " | Госпитализация: " << (current->data.needsHospital ? "Да" : "Нет") << endl;
        current = current->next;
        index++;
    }
    cout << "=============================\n" << endl;
}

// Вывести список пациентов для госпитализации и посчитать их количество
void printHospitalizedPatients(const Node* head) {
    if (head == nullptr) {
        cout << "Список пуст." << endl;
        return;
    }

    const Node* current = head;
    int count = 0;
    cout << "=== Пациенты, которым требуется госпитализация ===" << endl;
    while (current != nullptr) {
        if (current->data.needsHospital) {
            count++;
            cout << count << ". " << current->data.fullName
                 << " (Полис: " << current->data.policyNumber
                 << ", Температура: " << current->data.temperature << " °C)" << endl;
        }
        current = current->next;
    }

    if (count == 0) {
        cout << "Пациентов, требующих госпитализации, нет." << endl;
    }
    cout << "Всего требуется госпитализировать: " << count << " чел.\n" << endl;
}

// Полное освобождение динамической памяти
void deleteList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    setlocale(LC_ALL, ""); // Универсальная настройка языка

    Node* head = nullptr;
    int n;

    cout << "Сколько пациентов вы хотите добавить? ";
    while (!(cin >> n) || n <= 0) {
        cout << "Введите целое число больше 0: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    for (int i = 0; i < n; i++) {
        cout << "\n--- Пациент №" << i + 1 << " ---" << endl;
        Patient p = inputPatient();
        pushBack(head, p);
    }

    printList(head);
    printHospitalizedPatients(head);
    deleteList(head);

    return 0;
}
