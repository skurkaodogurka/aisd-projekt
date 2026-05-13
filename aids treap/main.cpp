#include <iostream>

struct wezel {
	int id;
	long long cena;
	int priorytet;
	int rozmiar;
	long long suma_cen_poddrzewa;
	wezel* prawe_dziecko;
	wezel* lewe_dziecko;

	wezel(int _id, int _priorytet, long long _cena) {
		rozmiar = 1;
		lewe_dziecko = nullptr;
		prawe_dziecko = nullptr;
		cena = _cena;
		id = _id;
		priorytet = _priorytet;
		suma_cen_poddrzewa = _cena;
	}
};

class zarzadcaProduktow {
private:
	wezel* root;
	void update(wezel* n) {
		if (n == nullptr) {
			return;
		}
		n->rozmiar = 1;
		n->suma_cen_poddrzewa = n->cena;
		if (n->lewe_dziecko != nullptr) {
			n->rozmiar += n->lewe_dziecko->rozmiar;
			n->suma_cen_poddrzewa += n->lewe_dziecko->suma_cen_poddrzewa;
		}
		if (n->prawe_dziecko != nullptr) {
			n->rozmiar += n->prawe_dziecko->rozmiar;
			n->suma_cen_poddrzewa += n->prawe_dziecko->suma_cen_poddrzewa;
		}
	}

	void split(wezel* n, int granica_id, wezel*& l, wezel*& p) {
		if (n == nullptr) {
			l = nullptr;
			p = nullptr;
		}
		else if (n->id <= granica_id) {
			l = n;
			split(n->prawe_dziecko, granica_id, n->prawe_dziecko, p);
			update(l);
		}
		else if (n->id > granica_id) {
			p = n;
			split(n->lewe_dziecko, granica_id, l, n->lewe_dziecko);
			update(p);
		}
	}
	void merge(wezel*& n, wezel* l, wezel* p) {
		if (l == nullptr) {
			n = p;
			return;
		}
		if (p == nullptr) {
			n = l;
			return;
		}
		if (l->priorytet > p->priorytet) {
			n = l;
			merge(n->prawe_dziecko, l->prawe_dziecko, p);
		}
		if (l->priorytet <= p->priorytet) {
			n = p;
			merge(n->lewe_dziecko, l, p->lewe_dziecko);
		}
		update(n);
	}
public:
	
};