#include <iostream>
#include <string>

using namespace std;

// Структура предметной области (Вариант 5 Пациенты)
struct Patient {
    string fullName;        // ФИО
    int policyNumber;       // номер полиса
    double temperature;     // температура
    bool needsHospital;     // требуется госпитализация
};

// Структура узла односвязного списка
struct Node {
    Patient data;           // полезные данные
    Node* next;             // указатель на следующий узел
};
//Добавление элемента в начало списка
void pushFront(Node*& head, Patient newPatient) {
    Node* newNode = new Node{ newPatient, head };
    head = newNode;
}

//Вывод всего списка на экран
void printList(const Node* head) {
    if (head == nullptr) {
        cout << "Нету списков пациента" << endl;
        return;
    }

    const Node* current = head;
    int index = 1;

    cout << " Список всех пациентов " << endl;
    while (current != nullptr) {
        cout << index << ". ФИО: " << current->data.fullName
             << " | Полис: " << current->data.policyNumber
             << " | Температура: " << current->data.temperature << " °C"
             << " | Госпитализация: " << (current->data.needsHospital ? "Да" : "Нет") << endl;
        current = current->next;
        index++;
    }
    cout << " \n " << endl;
}

// Вывести список пациентов для госпитализации и посчитать их количество
void printHospitalizedPatients(const Node* head) {
    if (head == nullptr) {
        cout << "Список пуст" << endl;
        return;
    }

    const Node* current = head;
    int count = 0;

    cout << " Пациенты, которым требуется госпитализация в морг" << endl;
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
    cout << "Всего требуется госпитализировать в морг: " << count << " чел.\n" << endl;
}

//Полное освобождение динамической памяти
void deleteList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;  // запоминаем текущий узел
        head = head->next;  // сдвигаем голову на следующий
        delete temp;        // освобождаем память
    }
}
int main() {
    setlocale(LC_ALL, "rus");

    Node* head = nullptr; // изначально список пуст

    // Заполняем список 5 элементами
    pushFront(head, { "Чехов Антон Павлович", 102938, 36.6, false });
    pushFront(head, { "Лермантов Михаил Юрьевич", 482910, 39.2, true });
    pushFront(head, { "Пушкин Александр Сергеевич", 739104, 37.1, false });
    pushFront(head, { "Достоевский Федор Михайлович", 561029, 38.8, true });
    pushFront(head, { "Толстой Лев Николаевич", 918273, 40.1, true });

    // Вывод всего списка
    printList(head);


    // Выполнение индивидуального задания
    printHospitalizedPatients(head);

    // Обязательная очистка памяти
    deleteList(head);

    return 0;
}
