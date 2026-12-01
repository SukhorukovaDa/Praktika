#include <iostream>
#include <string>
#include <algorithm> // äëÿ çàìåíû çàïÿòîé íà òî÷êó

using namespace std;

// Ñòðóêòóðà ïðåäìåòíîé îáëàñòè (Âàðèàíò 5 Ïàöèåíòû)
struct Patient {
    string fullName;    // ÔÈÎ
    int policyNumber;   // íîìåð ïîëèñà
    double temperature; // òåìïåðàòóðà
    bool needsHospital; // òðåáóåòñÿ ãîñïèòàëèçàöèÿ
};

// Ñòðóêòóðà óçëà îäíîñâÿçíîãî ñïèñêà
struct Node {
    Patient data; // ïîëåçíûå äàííûå
    Node* next;   // óêàçàòåëü íà ñëåäóþùèé óçåë
};

// Äîáàâëåíèå ýëåìåíòà â êîíåö ñïèñêà (÷òîáû ïàöèåíòû øëè ïî ïîðÿäêó ââîäà)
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

// Áåçîïàñíûé ââîä äàííûõ îäíîãî ïàöèåíòà
Patient inputPatient() {
    Patient p;

    cout << "Ââåäèòå ÔÈÎ ïàöèåíòà: ";
    getline(cin >> ws, p.fullName);

    cout << "Ââåäèòå íîìåð ïîëèñà (òîëüêî öèôðû): ";
    while (!(cin >> p.policyNumber)) { // çàùèòà îò îøèáêè, åñëè ââåëè íå ÷èñëî
        cout << "Îøèáêà! Ââåäèòå ïîëèñ öèôðàìè: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    cout << "Ââåäèòå òåìïåðàòóðó (íàïðèìåð, 36.6): ";
    string tempStr;
    cin >> tempStr;
    // Ìåíÿåì çàïÿòóþ íà òî÷êó, åñëè ïîëüçîâàòåëü ââåë 36,6
    replace(tempStr.begin(), tempStr.end(), ',', '.');
    p.temperature = stod(tempStr);

    int hosp;
    cout << "Òðåáóåòñÿ ãîñïèòàëèçàöèÿ? (1 - Äà, 0 - Íåò): ";
    while (!(cin >> hosp) || (hosp != 0 && hosp != 1)) {
        cout << "Îøèáêà! Ââåäèòå 1 (Äà) èëè 0 (Íåò): ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    p.needsHospital = (hosp == 1);

    return p;
}

// Âûâîä âñåãî ñïèñêà íà ýêðàí
void printList(const Node* head) {
    if (head == nullptr) {
        cout << "Ñïèñîê ïàöèåíòîâ ïóñò." << endl;
        return;
    }

    const Node* current = head;
    int index = 1;
    cout << "\n=== Ñïèñîê âñåõ ïàöèåíòîâ ===" << endl;
    while (current != nullptr) {
        cout << index << ". ÔÈÎ: " << current->data.fullName
             << " | Ïîëèñ: " << current->data.policyNumber
             << " | Òåìïåðàòóðà: " << current->data.temperature << " °C"
             << " | Ãîñïèòàëèçàöèÿ: " << (current->data.needsHospital ? "Äà" : "Íåò") << endl;
        current = current->next;
        index++;
    }
    cout << "=============================\n" << endl;
}

// Âûâåñòè ñïèñîê ïàöèåíòîâ äëÿ ãîñïèòàëèçàöèè è ïîñ÷èòàòü èõ êîëè÷åñòâî
void printHospitalizedPatients(const Node* head) {
    if (head == nullptr) {
        cout << "Ñïèñîê ïóñò." << endl;
        return;
    }

    const Node* current = head;
    int count = 0;
    cout << "=== Ïàöèåíòû, êîòîðûì òðåáóåòñÿ ãîñïèòàëèçàöèÿ ===" << endl;
    while (current != nullptr) {
        if (current->data.needsHospital) {
            count++;
            cout << count << ". " << current->data.fullName
                 << " (Ïîëèñ: " << current->data.policyNumber
                 << ", Òåìïåðàòóðà: " << current->data.temperature << " °C)" << endl;
        }
        current = current->next;
    }

    if (count == 0) {
        cout << "Ïàöèåíòîâ, òðåáóþùèõ ãîñïèòàëèçàöèè, íåò." << endl;
    }
    cout << "Âñåãî òðåáóåòñÿ ãîñïèòàëèçèðîâàòü: " << count << " ÷åë.\n" << endl;
}

// Ïîëíîå îñâîáîæäåíèå äèíàìè÷åñêîé ïàìÿòè
void deleteList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    setlocale(LC_ALL, ""); // Óíèâåðñàëüíàÿ íàñòðîéêà ÿçûêà

    Node* head = nullptr;
    int n;

    cout << "Ñêîëüêî ïàöèåíòîâ âû õîòèòå äîáàâèòü? ";
    while (!(cin >> n) || n <= 0) {
        cout << "Ââåäèòå öåëîå ÷èñëî áîëüøå 0: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    for (int i = 0; i < n; i++) {
        cout << "\n--- Ïàöèåíò ¹" << i + 1 << " ---" << endl;
        Patient p = inputPatient();
        pushBack(head, p);
    }

    printList(head);
    printHospitalizedPatients(head);
    deleteList(head);

    return 0;
}
