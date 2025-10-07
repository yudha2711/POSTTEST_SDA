#include <iostream>
#include <string>
using namespace std;

// Struktur Node untuk stack (menggunakan linked list)
struct Node {
    char data;   // Menyimpan satu karakter
    Node* next;  // Pointer ke node berikutnya
};

// Fungsi untuk menambahkan elemen ke stack (push)
void push(Node*& top, char data) {
    // Buat node baru dengan data dan arahkan ke node sebelumnya (top lama)
    Node* newNode = new Node{data, top};
    // Jadikan node baru sebagai top yang baru
    top = newNode;
}

// Fungsi untuk menghapus elemen dari stack (pop)
char pop(Node*& top) {
    // Jika stack kosong, kembalikan karakter null
    if (top == nullptr) return '\0'; 

    // Simpan node teratas untuk dihapus
    Node* temp = top;
    // Ambil nilai datanya
    char poppedValue = temp->data;
    // Geser top ke node berikutnya
    top = top->next;
    // Hapus node lama untuk mencegah memory leak
    delete temp;

    // Kembalikan nilai karakter yang di-pop
    return poppedValue;
}

// Fungsi untuk membalik string menggunakan stack
string reverseString(string s) {
    Node* stackTop = nullptr;  // Pointer awal stack (kosong)
    string reversed = "";      // String hasil pembalikan

    // 1. Push setiap karakter string ke stack
    for (char c : s) {
        push(stackTop, c);
    }

    // 2. Pop semua karakter dari stack, lalu tambahkan ke string reversed
    // (Urutannya otomatis terbalik karena sifat stack = LIFO)
    while (stackTop != nullptr) {
        reversed += pop(stackTop);
    }

    return reversed; // Kembalikan string yang sudah terbalik
}

int main() {
    string text = "Abhista Fijri Yudhanta Maulana"; // Contoh teks
    cout << "Teks asli: " << text << endl;
    cout << "Teks terbalik: " << reverseString(text) << endl;
    return 0;
}
