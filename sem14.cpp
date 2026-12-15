#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

struct Tables {
    vector<vector<double>> C;
    vector<vector<int>> R;
};

Tables optimalBST(const vector<double>& p, bool fast) {
    int n = p.size() - 1;
    Tables t;
    t.C.assign(n + 2, vector<double>(n + 2, 0));
    t.R.assign(n + 2, vector<int>(n + 2, 0));
    vector<double> S(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        S[i] = S[i - 1] + p[i];
        t.C[i][i] = p[i];
        t.R[i][i] = i;
    }
    for (int len = 2; len <= n; len++) {
        for (int i = 1; i + len - 1 <= n; i++) {
            int j = i + len - 1;
            int l = i, r = j;
            if (fast) {
                l = t.R[i][j - 1];
                r = t.R[i + 1][j];
            }
            double best = numeric_limits<double>::infinity();
            for (int k = l; k <= r; k++) {
                double v = t.C[i][k - 1] + t.C[k + 1][j];
                if (v < best) {
                    best = v;
                    t.R[i][j] = k;
                }
            }
            t.C[i][j] = best + S[j] - S[i - 1];
        }
    }
    return t;
}

void printTables(const Tables& t, int n) {
    cout << fixed << setprecision(1);
    cout << "Table C:\n";
    for (int i = 1; i <= n + 1; i++) {
        for (int j = 0; j <= n; j++) {
            if (j < i - 1) cout << setw(5) << "-";
            else cout << setw(5) << t.C[i][j];
        }
        cout << '\n';
    }
    cout << "Table R:\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (j < i) cout << setw(5) << "-";
            else cout << setw(5) << t.R[i][j];
        }
        cout << '\n';
    }
}
void printTree(const Tables& t, int i, int j) {
    if (i > j) {
        cout << "-";
        return;
    }
    int k = t.R[i][j];
    cout << char('A' + k - 1) << "(";
    printTree(t, i, k - 1);
    cout << ",";
    printTree(t, k + 1, j);
    cout << ")";
}

int median(vector<int> a) {
    sort(a.begin(), a.end());
    return a[(a.size() - 1) / 2];
}

vector<int> intersectionBrute(const vector<int>& a, const vector<int>& b) {
    vector<int> c;
    for (int x : a)
        for (int y : b)
            if (x == y) {
                c.push_back(x);
                break;
            }
    return c;
}

vector<int> intersectionSort(vector<int> a, vector<int> b) {
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    vector<int> c;
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] < b[j]) i++;
        else if (a[i] > b[j]) j++;
        else {
            c.push_back(a[i]);
            i++;
            j++;
        }
    }
    return c;
}

void printVector(const vector<int>& a) {
    for (int x : a) cout << x << " ";
    cout << '\n';
}

int main() {
    vector<double> p = {0, 0.1, 0.2, 0.4, 0.3};
    Tables t1 = optimalBST(p, false);
    Tables t2 = optimalBST(p, true);
    cout << "Task 1\n";
    printTables(t1, 4);
    cout << "Cost: " << t1.C[1][4] << '\n';
    cout << "Tree: "; printTree(t1, 1, 4); cout << '\n';
    cout << "Task 2\n";
    printTables(t2, 4);
    cout << "Cost: " << t2.C[1][4] << '\n';
    cout << "Tree: "; printTree(t2, 1, 4); cout << '\n';
    cout << "Task 3\n";
    cout << "Median: " << median({9, 1, 5, 3, 7}) << '\n';
    cout << "Median (even n): " << median({9, 1, 5, 3}) << '\n';
    cout << "Task 4\n";
    vector<int> a = {7, 3, 1, 5}, b = {5, 2, 3, 8};
    cout << "Brute-force: "; printVector(intersectionBrute(a, b));
    cout << "Sort: "; printVector(intersectionSort(a, b));
    cout << "Empty intersection: ";
    printVector(intersectionSort({1, 2}, {3, 4}));
}