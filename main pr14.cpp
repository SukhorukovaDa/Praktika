#include <iostream>
#include <vector>
#include <limits>
#include <string>


int getSafeInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            if (std::cin.peek() == '\n' || std::cin.peek() == ' ') {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
        }
        std::cout << "[Îøèáêà]\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}


bool passesFilter(int x, int filterMode) {
    switch (filterMode) {
        case 1: return true;          // Áåç ôèëüòðà
        case 2: return x % 2 == 0;    // Òîëüêî ÷¸òíûå
        case 3: return x % 2 != 0;    // Òîëüêî íå÷¸òíûå
        case 4: return x > 0;         // Òîëüêî ïîëîæèòåëüíûå
        case 5: return x < 0;         // Òîëüêî îòðèöàòåëüíûå
        case 6: return x % 10;        //Òîëüêî êðàòíûå 10
        case 7: return x % 5;            // Òîëüêî êðàòíûå 5
        default: return true;
    }
}


int findMaxFiltered(const std::vector<int>& arr, int n, int filterMode) {
    // Áàçîâûé ñëó÷àé: äîøëè äî ïåðâîãî ýëåìåíòà
    if (n == 1) {
        return passesFilter(arr[0], filterMode) ? arr[0] : std::numeric_limits<int>::min();
    }

    // Ðåêóðñèâíûé øàã: èùåì ìàêñèìóì â ïðåäûäóùèõ (n - 1) ýëåìåíòàõ
    int maxOfRest = findMaxFiltered(arr, n - 1, filterMode);

    // Ïðîâåðÿåì òåêóùèé ýëåìåíò ÷åðåç ôèëüòð
    int currentVal = passesFilter(arr[n - 1], filterMode) ? arr[n - 1] : std::numeric_limits<int>::min();

    return (currentVal > maxOfRest) ? currentVal : maxOfRest;
}

int main() {
    setlocale(LC_ALL, "Russian");

    std::cout << "Ïîèñê ìàêñèìàëüíîãî ýëåìåíòà\n";

    while (true) {
        int n = getSafeInt("\nÂâåäèòå ðàçìåð ìàññèâà N: ");


        if (n < 0) {
            std::cout << "[Îøèáêà]\n";
            continue;
        }

        // Ââîä ìàññèâà
        std::vector<int> arr(n);
        for (int i = 0; i < n; ++i) {
            arr[i] = getSafeInt("  Ýëåìåíò [" + std::to_string(i + 1) + "/" + std::to_string(n) + "]: ");
        }


        std::cout << "\nÂûáåðèòå ôèëüòð äëÿ ïîèñêà ìàêñèìóìà:\n";
        std::cout << "  1 - Áåç ôèëüòðà\n";
        std::cout << "  2 - Òîëüêî ÷¸òíûå ÷èñëà\n";
        std::cout << "  3 - Òîëüêî íå÷¸òíûå ÷èñëà\n";
        std::cout << "  4 - Òîëüêî ïîëîæèòåëüíûå\n";
        std::cout << "  5 - Òîëüêî îòðèöàòåëüíûå\n";
        std::cout << "  6 - Òîëüêî êðàòíûå 10\n";
        std::cout << "  7 - Òîëüêî êðàòíûå 5\n";

        int mode;
        while (true) {
            mode = getSafeInt("Âàø âûáîð (1-7): ");
            if (mode >= 1 && mode <= 7) break;
            std::cout << "[Îøèáêà]\n";
        }

        // Çàïóñê
        int result = findMaxFiltered(arr, n, mode);


        if (result == std::numeric_limits<int>::min()) {
            std::cout << "\n>>> Â ìàññèâå íåò ýëåìåíòîâ, ïîäõîäÿùèõ ïîä âûáðàííûé ôèëüòð! <<<\n";
        } else {
            std::cout << "\n>>> Ìàêñèìàëüíûé ýëåìåíò: " << result << " <<<\n";
        }
        std::cout << "\n";
    }

    return 0;
}
