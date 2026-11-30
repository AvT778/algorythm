#include <iostream>
#include <vector>

using namespace std;

int main() {
    vector<int> deck;
    int choice, x;
    while (true) {
        cout << "1 - add at the front" << endl;
        cout << "2 - add at the back" << endl;
        cout << "3 - remove from the front" << endl;
        cout << "4 - remove from the back" << endl;
        cout << "5 - show deque" << endl;
        cout << "0 - exit" << endl;
        cout << "Choose an action: ";
        cin >> choice;
        if (choice == 0) break;
        if (choice == 1) {
            cout << "Enter an element: ";
            cin >> x;
            deck.insert(deck.begin(), x);
            cout << "Element added at the front." << endl;
        } else if (choice == 2) {
            cout << "Enter an element: ";
            cin >> x;
            deck.push_back(x);
            cout << "Element added at the back." << endl;
        } else if (choice == 3) {
            if (deck.empty()) {
                cout << "Deque is empty." << endl;
            } else {
                cout << "Removed element: " << deck.front() << endl;
                deck.erase(deck.begin());
            }
        } else if (choice == 4) {
            if (deck.empty()) {
                cout << "Deque is empty." << endl;
            } else {
                cout << "Removed element: " << deck.back() << endl;
                deck.pop_back();
            }
        } else if (choice == 5) {
            if (deck.empty()) {
                cout << "Deque is empty." << endl;
            } else {
                cout << "Deque: ";
                for (int i = 0; i < deck.size(); i++) cout << deck[i] << " ";
                cout << endl;
            }
        } else {
            cout << "Invalid menu option." << endl;
        }
    }
    return 0;
}
