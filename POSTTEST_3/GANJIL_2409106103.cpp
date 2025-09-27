#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Struktur item (Doubly Linked List)
struct Item {
    string namaItem;
    int jumlah;
    string tipe;
    Item* next;
    Item* prev;
};

// Fungsi validasi nama (kalau dipakai lagi)
bool isValidName(const string &nama) {
    if (nama.empty()) return false;
    for (char c : nama) {
        if (!isalpha((unsigned char)c) && !isspace((unsigned char)c)) return false;
    }
    return true;
}

// Fungsi validasi NIM (hanya angka, tidak kosong)
bool isValidNIM(const string &nim) {
    if (nim.empty()) return false;
    for (char c : nim) {
        if (!isdigit((unsigned char)c)) return false;
    }
    return true;
}

// Fungsi validasi menu
bool isValidMenu(const string &pilihStr, int min, int max) {
    if (pilihStr.empty()) return false;
    for (char c : pilihStr) {
        if (!isdigit((unsigned char)c)) return false;
    }
    int val = stoi(pilihStr);
    return (val >= min && val <= max);
}

// Tambah item di akhir (Doubly Linked)
void tambahItem(Item* &head, Item* &tail, const string &namaItem, const string &tipe, int jumlah) {
    Item* baru = new Item{namaItem, jumlah, tipe, nullptr, nullptr};
    if (!head) {
        head = tail = baru;
    } else {
        tail->next = baru;
        baru->prev = tail;
        tail = baru;
    }
    cout << "Item \"" << namaItem << "\" ditambahkan (jumlah awal: " << jumlah << ").\n";
}

// Hapus item terakhir
void hapusItemTerakhir(Item* &head, Item* &tail) {
    if (!tail) {
        cout << "Inventory kosong.\n";
        return;
    }
    cout << "Item terakhir \"" << tail->namaItem << "\" dihapus.\n";
    Item* temp = tail;
    tail = tail->prev;
    if (tail) tail->next = nullptr;
    else head = nullptr;
    delete temp;
}

// Gunakan item
void gunakanItem(Item* &head, Item* &tail, const string &namaItem) {
    Item* temp = head;
    while (temp) {
        if (temp->namaItem == namaItem) {
            temp->jumlah--;
            cout << "Menggunakan 1 " << temp->namaItem << ". Sisa: " << temp->jumlah << endl;
            if (temp->jumlah <= 0) {
                cout << temp->namaItem << " habis dan dihapus dari inventory.\n";
                // hapus node
                if (temp->prev) temp->prev->next = temp->next; else head = temp->next;
                if (temp->next) temp->next->prev = temp->prev; else tail = temp->prev;
                delete temp;
            }
            return;
        }
        temp = temp->next;
    }
    cout << "Item tidak ditemukan.\n";
}

// Tampilkan inventory dari depan
void tampilkanInventory(Item* head) {
    cout << "\n=== INVENTORY (Depan ke Belakang) ===\n";
    if (!head) {
        cout << "Kosong.\n";
        return;
    }
    int i = 1;
    Item* temp = head;
    while (temp) {
        cout << i++ << ". " << temp->namaItem << " (" << temp->tipe << ") - Jumlah: " << temp->jumlah << endl;
        temp = temp->next;
    }
}

// Tampilkan inventory dari belakang
void tampilkanInventoryBelakang(Item* tail) {
    cout << "\n=== INVENTORY (Belakang ke Depan) ===\n";
    if (!tail) {
        cout << "Kosong.\n";
        return;
    }
    int i = 1;
    Item* temp = tail;
    while (temp) {
        cout << i++ << ". " << temp->namaItem << " (" << temp->tipe << ") - Jumlah: " << temp->jumlah << endl;
        temp = temp->prev;
    }
}

// Cari detail berdasarkan nama
void tampilkanDetail(Item* head, const string &cari) {
    Item* temp = head;
    while (temp) {
        if (temp->namaItem == cari) {
            cout << "Detail Item: " << temp->namaItem << " (" << temp->tipe << ") - Jumlah: " << temp->jumlah << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Item \"" << cari << "\" tidak ditemukan.\n";
}

int main() {
    // Data login fixed
    string username = "Abhista Fijri Yudhanta Maulana";
    string nim = "2409106103";

    while (true) {
        cout << "\n=== MENU UTAMA ===\n";
        cout << "1. Login\n";
        cout << "0. Keluar\n";

        string input;
        do {
            cout << "Pilih: ";
            getline(cin, input);
            if (!isValidMenu(input, 0, 1)) {
                cout << "Input gak valid! Ulangi.\n";
            }
        } while (!isValidMenu(input, 0, 1));

        if (input == "1") {
            string namaLog, nimLog;
            cout << "Nama: ";
            getline(cin, namaLog);
            cout << "NIM: ";
            getline(cin, nimLog);

            if (namaLog == username && nimLog == nim) {
                cout << "Login berhasil.\n";

                // jumlah awal item = 2 digit terakhir nim
                int duaDigit = 0;
                if (nimLog.size() >= 2) {
                    duaDigit = stoi(nimLog.substr(nimLog.size() - 2));
                } else {
                    duaDigit = stoi(nimLog);
                }

                Item* head = nullptr;
                Item* tail = nullptr;
                int pilihan;

                do {
                    cout << "\n==============================\n";
                    cout << " Inventory User: " << username << " - " << nim << "\n";
                    cout << "==============================\n";

                    cout << "| 1. Tambah Item Baru              |\n";
                    cout << "| 2. Hapus Item Terakhir           |\n";
                    cout << "| 3. Gunakan Item                  |\n";
                    cout << "| 4. Tampilkan Inventory Depan      |\n";
                    cout << "| 5. Tampilkan Inventory Belakang   |\n";
                    cout << "| 6. Cari Detail Item               |\n";
                    cout << "| 0. Logout                        |\n";

                    string pilihStr;
                    do {
                        cout << "Pilih: ";
                        getline(cin, pilihStr);
                        if (!isValidMenu(pilihStr, 0, 6)) {
                            cout << "Input ga valid! Ulangi.\n";
                        }
                    } while (!isValidMenu(pilihStr, 0, 6));

                    pilihan = stoi(pilihStr);

                    if (pilihan == 1) {
                        string nItem, tipe;
                        cout << "Nama Item: ";
                        getline(cin, nItem);
                        if (nItem.empty()) {cout<<"ga boleh kosong yaw!\n";continue;}
                        cout << "Tipe Item: ";
                        getline(cin, tipe);
                        if (tipe.empty()) {cout<<"ga boleh kosong yaw!\n";continue;}
                        tambahItem(head, tail, nItem, tipe, duaDigit);
                    } 
                    else if (pilihan == 2) {
                        hapusItemTerakhir(head, tail);
                    } 
                    else if (pilihan == 3) {
                        string nItem;
                        cout << "Nama Item yang digunakan: ";
                        getline(cin, nItem);
                        if (nItem.empty()) {cout<<"ga boleh kosong yaw!\n";continue;}
                        gunakanItem(head, tail, nItem);
                    } 
                    else if (pilihan == 4) {
                        tampilkanInventory(head);
                    } 
                    else if (pilihan == 5) {
                        tampilkanInventoryBelakang(tail);
                    }
                    else if (pilihan == 6) {
                        string cari;
                        cout << "Masukkan Nama Item yang dicari: ";
                        getline(cin, cari);
                        if (cari.empty()) {cout<<"ga boleh kosong yaw!\n";continue;}
                        tampilkanDetail(head, cari);
                    }
                    else if (pilihan == 0) {
                        cout << "Logout...\n";
                    } 
                } while (pilihan != 0);

                // Bersihkan memory
                while (head) {
                    Item* temp = head;
                    head = head->next;
                    delete temp;
                }
                tail = nullptr;
            } else {
                cout << "Login gagal. Nama/NIM salah.\n";
                continue;
            }
        } 
        else if (input == "0") {
            cout << "Keluar program...\n";
            break;
        }
    }

    return 0;
}
