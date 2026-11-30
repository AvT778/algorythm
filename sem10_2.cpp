#include <iostream>
#include <vector>

using namespace std;

struct Element {
    int value;
    int priority;
};

int main() {
    vector<Element> queue;
    int choice;
    while (true) {
        cout << "1 - add element" << endl;
        cout << "2 - remove element with the highest priority" << endl;
        cout << "3 - show queue" << endl;
        cout << "0 - exit" << endl;
        cout << "Choose an action: ";
        cin >> choice;
        if (choice == 0) break;
        if (choice == 1) {
            Element e;
            cout << "Enter value: ";
            cin >> e.value;
            cout << "Enter priority: ";
            cin >> e.priority;
            queue.push_back(e);
            cout << "Element added." << endl;
        } else if (choice == 2) {
            if (queue.empty()) {
                cout << "Queue is empty." << endl;
            } else {
                int index = 0;
                for (int i = 1; i < queue.size(); i++) {
                    if (queue[i].priority > queue[index].priority) {
                        index = i;
                    }
                }
                cout << "Removed element: " << queue[index].value;
                cout << " with priority " << queue[index].priority << endl;
                queue.erase(queue.begin() + index);
            }
        } else if (choice == 3) {
            if (queue.empty()) {
                cout << "Queue is empty." << endl;
            } else {
                cout << "Queue:" << endl;
                for (int i = 0; i < queue.size(); i++) {
                    cout << "Value: " << queue[i].value;
                    cout << ", priority: " << queue[i].priority << endl;
                }
            }
        } else {
            cout << "Invalid menu option." << endl;
        }
    }
    return 0;
}
