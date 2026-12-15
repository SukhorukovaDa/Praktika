#include <iostream>
#include <vector>
#include <clocale>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int n;
    cout << "Ðàçìåð: ";
    cin >> n;

    if (n < 8) return 1;

    vector<int> v(n);
    cout << "Ýëåìåíòû: ";
    for (auto it = v.begin(); it != v.end(); ++it) cin >> *it;

    for (auto rit = v.rbegin(); rit != v.rend(); ++rit) {
        if (*rit < 0) {
            *rit = 100;
            break;
        }
    }

    cout << "Ðåçóëüòàò: ";
    for (auto cit = v.cbegin(); cit != v.cend(); ++cit) cout << *cit << " ";
    return 0;
}
