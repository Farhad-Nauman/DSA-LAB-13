#include <iostream>
#include <vector>
#include <string>
using namespace std;
struct Stu {
    string name;
    int marks;
};
struct Res {
    vector<Stu> arr;
    int c;
    int s;
};
template<typename T>
void swp(T &a, T &b) {
    T t = a; a = b; b = t;
}
Res bSort(vector<Stu> a) {
    int n = a.size(), c = 0, s = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            c++;
            if (a[j].marks < a[j + 1].marks) {
                swp(a[j], a[j + 1]);
                s++;
            }
        }
    }
    return {a, c, s};
}
Res sSort(vector<Stu> a) {
    int n = a.size(), c = 0, s = 0;
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) {
            c++;
            if (a[j].marks > a[m].marks) {
                m = j;
            }
        }
        if (m != i) {
            swp(a[i], a[m]);
            s++;
        }
    }
    return {a, c, s};
}
Res iSort(vector<Stu> a) {
    int n = a.size(), c = 0, s = 0;
    for (int i = 1; i < n; i++) {
        int j = i;
        while (j > 0) {
            c++;
            if (a[j - 1].marks < a[j].marks) {
                swp(a[j - 1], a[j]);
                s++;
            } else {
                break;
            }
            j--;
        }
    }
    return {a, c, s};
}
void print(const string& name, const Res& r) {
    cout << name << " Sorted List:\n";
    for (auto& x : r.arr) cout << x.name << " " << x.marks << "\n";
    cout << "Comparisons: " << r.c << "\n";
    cout << "Swaps: " << r.s << "\n\n";
}
int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;
    vector<Stu> data(n);
    for (int i = 0; i < n; i++) {
        cout << "Enter name and marks for student " << i + 1 << ": ";
        cin >> data[i].name >> data[i].marks;
    }
    cout << "\nOriginal List:\n";
    for (auto& x : data) cout << x.name << " " << x.marks << "\n";
    cout << "\n";
    Res b = bSort(data);
    Res s = sSort(data);
    Res i = iSort(data);
    print("Bubble Sort", b);
    print("Selection Sort", s);
    print("Insertion Sort", i);
    int minS = (b.s < s.s ? (b.s < i.s ? b.s : i.s) : (s.s < i.s ? s.s : i.s));
    int maxC = (b.c > s.c ? (b.c > i.c ? b.c : i.c) : (s.c > i.c ? s.c : i.c));
    string lowS = (minS == s.s) ? "Selection Sort" : (minS == i.s ? "Insertion Sort" : "Bubble Sort");
    string highC = (maxC == b.c) ? "Bubble Sort" : (maxC == s.c ? "Selection Sort" : "Insertion Sort");
    cout << "Conclusion:\n";
    cout << lowS << " required the least swaps.\n";
    cout << highC << " showed the largest number of comparisons.\n";
    cout << "When N is small, Bubble Sort or Insertion Sort may be preferred due to simplicity and low overhead.\n";
    return 0;
}