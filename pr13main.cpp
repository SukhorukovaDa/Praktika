#include <iostream>
#include <string>

using namespace std;

// Ñòðóêòóðà ïðåäìåòíîé îáëàñòè (Âàðèàíò 5 Ïàöèåíòû)
struct Patient {
    string fullName;        // ÔÈÎ
    int policyNumber;       // íîìåð ïîëèñà
    double temperature;     // òåìïåðàòóðà
    bool needsHospital;     // òðåáóåòñÿ ãîñïèòàëèçàöèÿ
};

// Ñòðóêòóðà óçëà îäíîñâÿçíîãî ñïèñêà
struct Node {
    Patient data;           // ïîëåçíûå äàííûå
    Node* next;             // óêàçàòåëü íà ñëåäóþùèé óçåë
};
//Äîáàâëåíèå ýëåìåíòà â íà÷àëî ñïèñêà
void pushFront(Node*& head, Patient newPatient) {
    Node* newNode = new Node{ newPatient, head };
    head = newNode;
}

//Âûâîä âñåãî ñïèñêà íà ýêðàí
void printList(const Node* head) {
    if (head == nullptr) {
        cout << "Íåòó ñïèñêîâ ïàöèåíòà" << endl;
        return;
    }

    const Node* current = head;
    int index = 1;

    cout << " Ñïèñîê âñåõ ïàöèåíòîâ " << endl;
    while (current != nullptr) {
        cout << index << ". ÔÈÎ: " << current->data.fullName
             << " | Ïîëèñ: " << current->data.policyNumber
             << " | Òåìïåðàòóðà: " << current->data.temperature << " °C"
             << " | Ãîñïèòàëèçàöèÿ: " << (current->data.needsHospital ? "Äà" : "Íåò") << endl;
        current = current->next;
        index++;
    }
    cout << " \n " << endl;
}

// Âûâåñòè ñïèñîê ïàöèåíòîâ äëÿ ãîñïèòàëèçàöèè è ïîñ÷èòàòü èõ êîëè÷åñòâî
void printHospitalizedPatients(const Node* head) {
    if (head == nullptr) {
        cout << "Ñïèñîê ïóñò" << endl;
        return;
    }

    const Node* current = head;
    int count = 0;

    cout << " Ïàöèåíòû, êîòîðûì òðåáóåòñÿ ãîñïèòàëèçàöèÿ â ìîðã" << endl;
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
    cout << "Âñåãî òðåáóåòñÿ ãîñïèòàëèçèðîâàòü â ìîðã: " << count << " ÷åë.\n" << endl;
}

//Ïîëíîå îñâîáîæäåíèå äèíàìè÷åñêîé ïàìÿòè
void deleteList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;  // çàïîìèíàåì òåêóùèé óçåë
        head = head->next;  // ñäâèãàåì ãîëîâó íà ñëåäóþùèé
        delete temp;        // îñâîáîæäàåì ïàìÿòü
    }
}
int main() {
    setlocale(LC_ALL, "rus");

    Node* head = nullptr; // èçíà÷àëüíî ñïèñîê ïóñò

    // Çàïîëíÿåì ñïèñîê 5 ýëåìåíòàìè
    pushFront(head, { "×åõîâ Àíòîí Ïàâëîâè÷", 102938, 36.6, false });
    pushFront(head, { "Ëåðìàíòîâ Ìèõàèë Þðüåâè÷", 482910, 39.2, true });
    pushFront(head, { "Ïóøêèí Àëåêñàíäð Ñåðãååâè÷", 739104, 37.1, false });
    pushFront(head, { "Äîñòîåâñêèé Ôåäîð Ìèõàéëîâè÷", 561029, 38.8, true });
    pushFront(head, { "Òîëñòîé Ëåâ Íèêîëàåâè÷", 918273, 40.1, true });

    // Âûâîä âñåãî ñïèñêà
    printList(head);


    // Âûïîëíåíèå èíäèâèäóàëüíîãî çàäàíèÿ
    printHospitalizedPatients(head);

    // Îáÿçàòåëüíàÿ î÷èñòêà ïàìÿòè
    deleteList(head);

    return 0;
}
