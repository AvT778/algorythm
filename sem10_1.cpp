#include <iostream>
#include <stack>

using namespace std;

int main() {
    stack<int> input;
    stack<int> temp;
    stack<int> output;
    int n, x;
    cout << "Enter the number of elements: ";
    cin >> n;
    cout << "Enter the elements: ";
    for (int i = 0; i < n; i++) {
        cin >> x;
        input.push(x);
    }
    while (!input.empty()) {
        temp.push(input.top());
        input.pop();
    }
    while (!temp.empty()) {
        output.push(temp.top());
        temp.pop();
    }
    cout << "Elements of the output stack: ";
    while (!output.empty()) {
        cout << output.top() << " ";
        output.pop();
    }
    cout << endl;
    return 0;
}