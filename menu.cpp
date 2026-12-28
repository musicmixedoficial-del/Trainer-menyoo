#include <string>
#include <vector>
#include <cstring>
#include <cstdio>
#include "daftar_ped.h"

// ===== SAMBUNGAN KE PORT (isi sesuai Gore.so) =====
static void gantiModel(const char* model) { printf("[TODO] ganti model: %s\n", model); }
static void godMode()   { printf("[TODO] god mode\n"); }
static void isiDarah()  { printf("[TODO] isi darah\n"); }

// ===== MENU =====
enum Hal { UTAMA, PLAYER, KATEGORI, PED };
static Hal hal = UTAMA;
static int pilih = 0;
static const char* kat = "";

static std::vector<std::string> isi() {
    std::vector<std::string> v;
    if (hal == UTAMA) v = {"Player"};
    else if (hal == PLAYER) v = {"God Mode", "Isi Darah", "Ganti Model"};
    else for (int i = 0; i < JUMLAH_PED; i++) {
        const Ped& p = DAFTAR_PED[i];
        if (hal == KATEGORI) { if (v.empty() || v.back() != p.kategori) v.push_back(p.kategori); }
        else if (!strcmp(p.kategori, kat)) v.push_back(p.nama);
    }
    return v;
}

void menuGeser(int arah) { int n = isi().size(); if (n) pilih = (pilih + arah + n) % n; }

void menuOk() {
    if (hal == UTAMA) { hal = PLAYER; pilih = 0; }
    else if (hal == PLAYER) {
        if (pilih == 0) godMode();
        else if (pilih == 1) isiDarah();
        else { hal = KATEGORI; pilih = 0; }
    } else if (hal == KATEGORI) {
        std::string s = isi()[pilih];
        for (const Ped& p : DAFTAR_PED) if (s == p.kategori) { kat = p.kategori; break; }
        hal = PED; pilih = 0;
    } else {
        int k = 0;
        for (const Ped& p : DAFTAR_PED)
            if (!strcmp(p.kategori, kat) && k++ == pilih) { gantiModel(p.model); break; }
    }
}

void menuBack() { if (hal != UTAMA) { hal = Hal(hal - 1); pilih = 0; } }

// Tampilan teks: 8 baris sekali tampil
void menuGambar() {
    std::vector<std::string> v = isi();
    int awal = pilih / 8 * 8;
    puts("=== TRAINER AGUS ===");
    for (int i = awal; i < (int)v.size() && i < awal + 8; i++)
        printf("%s %s\n", i == pilih ? ">" : " ", v[i].c_str());
}

#ifdef TES_PC
// w/s = geser, e = OK, q = balik, x = keluar
int main() {
    char c;
    menuGambar();
    while (scanf(" %c", &c) == 1 && c != 'x') {
        if (c == 'w') menuGeser(-1);
        if (c == 's') menuGeser(1);
        if (c == 'e') menuOk();
        if (c == 'q') menuBack();
        menuGambar();
    }
}
#endif
