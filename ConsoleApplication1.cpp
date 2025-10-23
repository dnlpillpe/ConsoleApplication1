
#include <vector>
#include <iostream>
using namespace std;

struct Cuckoo {
    size_t cap;                  // capacidad por tabla
    vector<string> t1, t2;       // "" = vacío
    size_t n = 0;                // # claves totales
    size_t max_kicks;            // límite de expulsiones por inserción

    Cuckoo(size_t initial = 16)
        : cap(initial), t1(cap, ""), t2(cap, ""), max_kicks(2 * initial) {
    }

    // Hash 1: hash directo
    size_t h1(const string& s) const {
        return std::hash<string>{}(s) % cap;
    }
    // Hash 2: hash del string invertido (simple y diferente)
    size_t h2(const string& s) const {
        return std::hash<string>{}(string(s.rbegin(), s.rend())) % cap;
    }

    bool contains(const string& k) const {
        return t1[h1(k)] == k || t2[h2(k)] == k;
    }

    void rehash(size_t newcap) {
        vector<string> keys;
        keys.reserve(n);
        for (auto& x : t1) if (!x.empty()) keys.push_back(x);
        for (auto& x : t2) if (!x.empty()) keys.push_back(x);

        cap = newcap;
        t1.assign(cap, "");
        t2.assign(cap, "");
        max_kicks = 2 * cap;
        n = 0;

        for (auto& k : keys) insert(k);
    }

    void maybe_grow() {
        if (n >= cap) rehash(cap * 2); // crecer cuando se llena
    }

    void insert(const string& k) {
        if (contains(k)) return;
        maybe_grow();

        cout << "Insertando " << k
            << "  h1=" << h1(k)
            << "  h2=" << h2(k) << "\n";

        string cur = k;
        bool in_t1 = true;
        for (size_t kick = 0; kick < max_kicks; ++kick) {
            if (in_t1) {
                size_t i = h1(cur);
                if (t1[i].empty()) { t1[i] = cur; ++n; return; }
                cout << "  [kick] " << cur << " expulsa a " << t1[i]
                    << " de t1[" << i << "]\n";
                swap(cur, t1[i]);
                in_t1 = false;
            }
            else {
                size_t j = h2(cur);
                if (t2[j].empty()) { t2[j] = cur; ++n; return; }
                cout << "  [kick] " << cur << " expulsa a " << t2[j]
                    << " de t2[" << j << "]\n";
                swap(cur, t2[j]);
                in_t1 = true;
            }
        }
        rehash(cap * 2);
        insert(cur);
    }


    void debug_print() const {
        cout << "\nTabla 1\n";
        for (size_t i = 0; i < cap; ++i) cout << i << " | " << t1[i] << "\n";
        cout << "\nTabla 2\n";
        for (size_t i = 0; i < cap; ++i) cout << i << " | " << t2[i] << "\n";
    }
};

int main() {
    Cuckoo ht(10);
    vector<string> datos = { "Dato","Jorge","Cami","Nacho","Jas","Mati" };
    for (auto& s : datos) ht.insert(s);

    ht.debug_print();
    return 0;
}
