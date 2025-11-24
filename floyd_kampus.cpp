#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <algorithm>
#include <iomanip>

using namespace std;

// Definisi INF (Tak Terhingga)
// Catatan: Menggunakan nilai integer besar untuk kalkulasi Floyd-Warshall
const int INF = 999999; 

// ===================================================
// Fungsi: Implementasi Algoritma Floyd-Warshall
// ===================================================
void floydWarshallEngine(int V, vector<vector<int>>& D, vector<vector<int>>& P) {
    // Tahap 1: Inisialisasi D dan P dari Matriks Bobot Awal D (yang diisi dari input)
    // D sudah diinisialisasi dari input di main(), kita hanya inisialisasi P di sini
    P.assign(V, vector<int>(V, -1));

    for (int i = 0; i < V; ++i) {
        for (int j = 0; j < V; ++j) {
            if (i != j && D[i][j] != 0 && D[i][j] != INF) {
                P[i][j] = i; 
            }
            // Konversi 0 (input tidak terhubung) menjadi INF untuk Floyd-Warshall
            if (i != j && D[i][j] == 0) {
                D[i][j] = INF;
            }
        }
    }
    
    // Tahap 2: Loop Utama Floyd-Warshall (Relaksasi)
    for (int k = 0; k < V; ++k) {
        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < V; ++j) {
                // Periksa overflow sebelum penambahan
                if (D[i][k] != INF && D[k][j] != INF) {
                    if (D[i][j] > D[i][k] + D[k][j]) {
                        D[i][j] = D[i][k] + D[k][j];
                        P[i][j] = P[k][j]; // Update Predecessor
                    }
                }
            }
        }
    }
}

// ===================================================
// Fungsi: Rekonstruksi dan Cetak Jalur dari Matriks P
// ===================================================
string reconstructPath(int start, int end, const vector<vector<int>>& P, const vector<string>& campusNames) {
    if (P[start][end] == -1) {
        // Jika tidak ada predecessor, berarti jalur langsung atau tidak ada jalur.
        return campusNames[start] + " -> " + campusNames[end];
    }
    
    // Rekursif: Cari jalur dari start ke predecessor, lalu ke end.
    int predecessor = P[start][end];
    if (predecessor == -1) { // Jika jalur langsung/tidak ada perantara
        return campusNames[start] + " -> " + campusNames[end];
    }

    // Untuk Floyd-Warshall, P[i][j] adalah simpul tepat sebelum j pada jalur terpendek dari i.
    // Kita perlu merekonstruksi jalur dari i ke P[i][j] terlebih dahulu.
    string path = reconstructPath(start, predecessor, P, campusNames);
    
    // Cegah duplikasi node awal jika P[start][predecessor] adalah -1
    // Rekonstruksi yang benar:
    path = "";
    vector<int> pathIndices;
    int curr = end;
    
    // Lacak mundur dari tujuan ke asal
    while (curr != start && curr != -1) {
        pathIndices.push_back(curr);
        curr = P[start][curr];
        if (curr == 0 && P[start][end] == 0 && start != end) {
             pathIndices.push_back(start); // Kasus khusus jika start=0
             break;
        }
    }
    
    if (curr == start) {
        pathIndices.push_back(start);
    } else if (P[start][end] != -1) {
        // Jika loop berhenti tapi belum mencapai start, berarti jalur tidak ditemukan atau masalah loop
        return "Jalur tidak dapat direkonstruksi (Error rekursif atau INF).";
    }

    // Reverse untuk mendapatkan urutan dari asal ke tujuan
    reverse(pathIndices.begin(), pathIndices.end());

    // Format output string
    for (size_t i = 0; i < pathIndices.size(); ++i) {
        path += campusNames[pathIndices[i]];
        if (i < pathIndices.size() - 1) {
            path += " -> ";
        }
    }
    return path;
}

// ===================================================
// Fungsi Main: Input Dinamis dan Output Khusus
// ===================================================
int main() {
    int V;
    
    // b. Contoh Jalannya Program: Masukkan jumlah kampus
    cout << "==========================================" << endl;
    cout << "Implementasi Algoritma Floyd-Warshall" << endl;
    cout << "==========================================" << endl;
    cout << "Masukkan jumlah kampus (simpul): ";
    if (!(cin >> V) || V <= 1 || V > 20) {
        cerr << "Input tidak valid. Jumlah simpul harus antara 2 dan 20." << endl;
        return 1;
    }

    // Input Nama Kampus
    vector<string> campusNames(V);
    cout << "\n--- Masukkan Nama Kampus ---" << endl;
    for (int i = 0; i < V; ++i) {
        cout << "Masukkan nama kampus ke-" << i << ": ";
        cin >> campusNames[i];
    }
    
    // Input Matriks Bobot (Adjacency Matrix)
    vector<vector<int>> D(V, vector<int>(V));
    cout << "\n--- Masukkan jarak antar kampus (km) ---" << endl;
    cout << "Catatan: Jika tidak terhubung langsung, masukkan 0." << endl;

    // Ambil input untuk graf tak berarah (hanya setengah matriks)
    for (int i = 0; i < V; ++i) {
        for (int j = i + 1; j < V; ++j) {
            int distance;
            cout << "Jarak dari " << campusNames[i] << " ke " << campusNames[j] << ": ";
            if (!(cin >> distance)) {
                cerr << "Input jarak tidak valid." << endl;
                return 1;
            }
            
            // Karena graf tidak berarah (simetris)
            D[i][j] = distance;
            D[j][i] = distance;
        }
        D[i][i] = 0; // Jarak ke diri sendiri 0
    }

    // c. Input Node Asal dan Tujuan
    string startName, endName;
    cout << "\n--- Tentukan Jalur yang Dicari ---" << endl;
    cout << "Masukkan kampus asal: ";
    cin >> startName;
    cout << "Masukkan kampus tujuan: ";
    cin >> endName;

    // Konversi Nama Kampus ke Indeks
    int startIndex = -1, endIndex = -1;
    for (int i = 0; i < V; ++i) {
        if (campusNames[i] == startName) startIndex = i;
        if (campusNames[i] == endName) endIndex = i;
    }

    if (startIndex == -1 || endIndex == -1) {
        cerr << "Kampus asal atau tujuan tidak ditemukan dalam daftar." << endl;
        return 1;
    }
    
    // d. Proses di Balik Layar (Langkah Floyd-Warshall)
    vector<vector<int>> P;
    floydWarshallEngine(V, D, P); 

    // e. Hasil Output
    cout << "\n==========================================" << endl;
    cout << "Hasil Algoritma Floyd-Warshall" << endl;
    cout << "==========================================" << endl;
    cout << "Kampus asal \t: " << startName << endl;
    cout << "Kampus tujuan \t: " << endName << endl;
    
    // Ambil jarak terpendek dari Matriks D yang telah dihitung
    int totalDistance = D[startIndex][endIndex];

    cout << "\nTotal jarak\t: ";
    if (totalDistance >= INF) {
        cout << "Tidak ada jalur yang menghubungkan." << endl;
    } else {
        // Rekonstruksi jalur
        string path = reconstructPath(startIndex, endIndex, P, campusNames);
        cout << totalDistance << " km" << endl;
        cout << "Jalur terpendek\t: " << path << endl;
    }
    cout << "==========================================" << endl;

    return 0;
}