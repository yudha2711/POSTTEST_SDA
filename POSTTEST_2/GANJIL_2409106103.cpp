#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Struktur item
struct Item {
    string namaItem;
    int jumlah;
    string tipe;
    Item* next;
};

// Fungsi validasi nama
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

// Fungsi validasi menu (hanya angka dan dalam range)
bool isValidMenu(const string &pilihStr, int min, int max) {
    if (pilihStr.empty()) return false;
    for (char c : pilihStr) {
        if (!isdigit((unsigned char)c)) return false;
    }
    int val = stoi(pilihStr);
    return (val >= min && val <= max);
}

// Tambah item di akhir
void tambahItem(Item* &head, const string &namaItem, const string &tipe, int jumlah) {
    Item* baru = new Item{namaItem, jumlah, tipe, nullptr};
    if (!head) {
        head = baru;
    } else {
        Item* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = baru;
    }
    cout << "Item \"" << namaItem << "\" ditambahkan (jumlah awal: " << jumlah << ").\n";
}

// Hapus item terakhir
void hapusItemTerakhir(Item* &head) {
    if (!head) {
        cout << "Inventory kosong.\n";
        return;
    }
    if (!head->next) {
        cout << "Item terakhir \"" << head->namaItem << "\" dihapus.\n";
        delete head;
        head = nullptr;
        return;
    }
    Item* temp = head;
    while (temp->next->next) temp = temp->next;
    cout << "Item terakhir \"" << temp->next->namaItem << "\" dihapus.\n";
    delete temp->next;
    temp->next = nullptr;
}

// Gunakan item
void gunakanItem(Item* &head, const string &namaItem) {
    Item* temp = head;
    Item* prev = nullptr;
    while (temp) {
        if (temp->namaItem == namaItem) {
            temp->jumlah--;
            cout << "Menggunakan 1 " << temp->namaItem << ". Sisa: " << temp->jumlah << endl;
            if (temp->jumlah <= 0) {
                cout << temp->namaItem << " habis dan dihapus dari inventory.\n";
                if (!prev) {
                    head = temp->next;
                } else {
                    prev->next = temp->next;
                }
                delete temp;
            }
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    cout << "Item tidak ditemukan.\n";
}

// Tampilkan inventory
void tampilkanInventory(Item* head) {
    cout << "\n=== INVENTORY ===\n";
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

int main() {
    string username, nim;
    bool registered = false;

    while (true) {
        cout << "\n=== MENU UTAMA ===\n";
        cout << "1. Registrasi\n";
        cout << "2. Login\n";
        cout << "0. Keluar\n";

        string input;
        do {
            cout << "Pilih: ";
            getline(cin, input);
            if (!isValidMenu(input, 0, 2)) {
                cout << "Input gak valdi! Ulangi.\n";
            }
        } while (!isValidMenu(input, 0, 2));

        if (input == "1") {
            // Registrasi
            string namaReg, nimReg;
            do {
                cout << "Masukkan Nama: ";
                getline(cin, namaReg);
                if (!isValidName(namaReg)) cout << "Nama gak valid! Ulangi.\n";
            } while (!isValidName(namaReg));
            do {
                cout << "Masukkan NIM: ";
                getline(cin, nimReg);
                if (!isValidNIM(nimReg)) cout << "NIM gak valid! Ulangi.\n";
            } while (!isValidNIM(nimReg));
            username = namaReg;
            nim = nimReg;
            registered = true;
            cout << "Registrasi berhasil.\n";
        } 
        else if (input == "2") {
            if (!registered) {
                cout << "Belum ada user terdaftar. Registrasi dulu.\n";
                continue;
            }
            string namaLog, nimLog;
            cout << "Nama: ";
            getline(cin, namaLog);
            cout << "NIM: ";
            getline(cin, nimLog);
            if (namaLog == username && nimLog == nim) {
                cout << "Login berhasil.\n";

                // Hitung jumlah awal berdasarkan 2 digit terakhir NIM
                int duaDigit = 0;
                if (nimLog.size() >= 2) {
                    duaDigit = stoi(nimLog.substr(nimLog.size() - 2));
                } else {
                    duaDigit = stoi(nimLog);
                }

                Item* head = nullptr;
                int pilihan;

                do {
                    // HEADER USER YANG LOGIN
                    cout << "\n==============================\n";
                    cout << " Inventory User: " << username << " - " << nim << "\n";
                    cout << "==============================\n";

                    cout << "| 1. Tambah Item Baru          |\n";
                    cout << "| 2. Hapus Item Terakhir       |\n";
                    cout << "| 3. Gunakan Item              |\n";
                    cout << "| 4. Tampilkan Inventory       |\n";
                    cout << "| 0. Logout                    |\n";

                    string pilihStr;
                    do {
                        cout << "Pilih: ";
                        getline(cin, pilihStr);
                        if (!isValidMenu(pilihStr, 0, 4)) {
                            cout << "Input ga valid! Ulangi.\n";
                        }
                    } while (!isValidMenu(pilihStr, 0, 4));

                    pilihan = stoi(pilihStr);

                    if (pilihan == 1) {
                        string nItem, tipe;
                        cout << "Nama Item: ";
                        getline(cin, nItem);
                        if (nItem.empty()) {cout<<"ga boleh kosong yaw!\n";continue;}
                        cout << "Tipe Item: ";
                        getline(cin, tipe);
                        if (tipe.empty()) {cout<<"ga boleh kosong yaw!\n";continue;}
                        tambahItem(head, nItem, tipe, duaDigit);
                    } 
                    else if (pilihan == 2) {
                        hapusItemTerakhir(head);
                    } 
                    else if (pilihan == 3) {
                        string nItem;
                        cout << "Nama Item yang digunakan: ";
                        getline(cin, nItem);
                        if (nItem.empty()) {cout<<"ga boleh kosong yaw!\n";continue;}
                        gunakanItem(head, nItem);
                    } 
                    else if (pilihan == 4) {
                        tampilkanInventory(head);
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
            } else {
                cout << "Login gagal.\n";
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
