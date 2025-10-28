#include <iostream>
using namespace std;

const int SIZE = 10;
struct Node {
    long long npm;
    int nilai;
    Node* next;
};

int hashFunction(long long npm) {
    return npm % SIZE;
}

void insert(Node* table[], long long npm, int nilai) {
    int index = hashFunction(npm);
    Node* cur = table[index];
    Node* prev = nullptr;
    if (nilai == -1) {
        while (cur != nullptr) {
            if (cur->npm == npm) {
                if (prev == nullptr)
                    table[index] = cur->next;
                else
                    prev->next = cur->next;
                delete cur;
                return;
            }
            prev = cur;
            cur = cur->next;
        }
        return;
    }

    while (cur != nullptr) {
        if (cur->npm == npm) {
            cur->nilai = nilai;
            return;
        }
        cur = cur->next;
    }

    Node* baru = new Node{npm, nilai, table[index]};
    table[index] = baru;
}

Node* search(Node* table[], long long npm) {
    int index = hashFunction(npm);
    Node* cur = table[index];
    while (cur != nullptr) {
        if (cur->npm == npm)
            return cur;
        cur = cur->next;
    }
    return nullptr;
}

void display(Node* table[]) {
    cout << "\nData Mahasiswa (NPM - Nilai):\n";
    for (int i = 0; i < SIZE; i++) {
        cout << i << ": ";
        Node* tmp = table[i];
        while (tmp != nullptr) {
            cout << "(" << tmp->npm << ", " << tmp->nilai << ") -> ";
            tmp = tmp->next;
        }
        cout << "NULL\n";
    }
}
int main() {
    Node* table[SIZE] = {nullptr}; 

    insert(table, 2415061037, 88);
    insert(table, 2415061038, 90);
    insert(table, 2415061039, 75);
    insert(table, 2415061040, 82);
    insert(table, 2415061041, 95);
    display(table);

    Node* hasil = search(table, 2415061038);
    if (hasil != nullptr)
        cout << "\nNPM 2415061038 ditemukan, Nilai = " << hasil->nilai << endl;
    else
        cout << "\nNPM 2415061038 tidak ditemukan\n";

    insert(table, 2415061038, -1); 
    cout << "\nSetelah menghapus NPM 2415061038:\n";
    display(table);
    return 0;
}