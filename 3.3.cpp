#include <iostream>
#include <iomanip>

using namespace std;

typedef int Info;

struct Elem {
    Elem* next, * prev;
    Info info;
};


void CreateRecursive(Elem*& first, Elem*& last, int n, int i = 1) {
    if (i > n) return;

    Info value;
    cout << "Vvedit znachennya elementa " << i << ": ";
    cin >> value;

    Elem* tmp = new Elem;
    tmp->info = value;
    tmp->next = NULL;
    tmp->prev = last;

    if (last != NULL) last->next = tmp;
    last = tmp;
    if (first == NULL) first = tmp;

    CreateRecursive(first, last, n, i + 1);
}


void RemoveRecursive(Elem*& first, Elem*& last, Info target) {
    if (first == NULL) return; 

    if (first->info == target) {
        Elem* tmp = first;

        if (first->next != NULL) {
            first->next->prev = first->prev;
        }
        else {
            last = first->prev; 
        }

        first = first->next;

        delete tmp;

        RemoveRecursive(first, last, target);
    }
    else {
        RemoveRecursive(first->next, last, target);
    }
}

void PrintRecursive(Elem* L) {
    if (L == NULL) {
        cout << endl;
        return;
    }
    cout << setw(4) << L->info;
    PrintRecursive(L->next);
}

void ClearRecursive(Elem*& first) {
    if (first == NULL) return;
    Elem* tmp = first->next;
    delete first;
    first = tmp;
    ClearRecursive(first);
}

int main() {
    Elem* first = NULL, * last = NULL;
    int n;

    cout << "Vvedit kilkist elementiv: ";
    cin >> n;

    CreateRecursive(first, last, n);

    cout << "Spysok do vyluchennya:    ";
    PrintRecursive(first);

    Info target;
    cout << "Vvedit znachennya dlya vyluchennya: ";
    cin >> target;

    
    RemoveRecursive(first, last, target);

    cout << "Spysok pislaya vyluchennya: ";
    PrintRecursive(first);

    ClearRecursive(first);
    return 0;
}