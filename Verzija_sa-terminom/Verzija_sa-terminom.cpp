#include <iostream>
#include<string>
#include<vector>
#include<regex>
using namespace std;
const char* PORUKA = "\n-------------------------------------------------------------------------------\n"
"0. PROVJERITE DA LI PREUZETI ZADACI PRIPADAJU VASOJ GRUPI (G1/G2)\n"
"1. SVE KLASE TREBAJU POSJEDOVATI ADEKVATAN DESTRUKTOR\n"
"2. NAMJERNO IZOSTAVLJANJE KOMPLETNIH I/ILI POJEDINIH DIJELOVA DESTRUKTORA CE BITI OZNACENO KAO TM\n"
"3. SPASAVAJTE PROJEKAT KAKO BI SE SPRIJECILO GUBLJENJE URADJENOG ZADATKA\n"
"4. ATRIBUTI, NAZIVI METODA (SVE ISTO VAZI I ZA FUNKCIJE), TE BROJ I TIP PARAMETARA MORAJU BITI IDENTICNI "
"ONIMA KOJI SU KORISTENI U TESTNOM CODE - U, OSIM U SLUCAJU DA POSTOJI ADEKVATAN RAZLOG ZA NJIHOVU MODIFIKACIJU. "
"OSTALE POMOCNE METODE MOZETE IMENOVATI I DODAVATI PO ZELJI.\n"
"5. IZUZETAK BACITE SAMO U METODAMA U KOJIMA JE TO NAZNACENO.\n"
"6. SVE METODE POZVANE U MAIN-U ZADATKA TREBAJU POSTOJATI. UKOLIKO NISTE ZADOVOLJNI IMPLEMENTACIJOM "
"POTREBNO JE DA IMPLEMENTIRATE BAREM TIJELO TIH METODA (METODA MOZE BITI PRAZNA), "
"A AKO METODA TREBA VRATITI NEKI PODATAK ONDA MOZETE VRATITI BILO KOJU TJ.ZELJENU VRIJEDNOST ZAHTIJEVANOG TIPA.!\n"
"7. NA KRAJU ISPITA SVOJE RJESENJE KOPIRAJTE U .DOCX FAJL (IMENOVAN BROJEM INDEKSA npr.IB150051.docx)!\n"
"8. RJESENJA ZADATKA POSTAVITE NA FTP SERVER U ODGOVARAJUCI FOLDER!\n"
"9. NEMOJTE POSTAVLJATI VISUAL STUDIO PROJEKTE, VEC SAMO .DOCX FAJL SA VASIM RJESENJEM!\n"
"10.SVE NEDOZVOLJENE RADNJE TOKOM ISPITA CE BITI SANKCIONISANE!\n"
"11.ZA POTREBE TESTIRANJA, U MAIN-U, BUDITE SLOBODNI DODATI TESTNIH PODATAKA(POZIVA METODA) KOLIKO GOD SMATRATE DA JE POTREBNO!\n"
"12.ZA IZRADU ISPITNOG RJESENJA KORISTITI VISUAL STUDIO 2022 I RJESENJE TESTIRAJTE U OBA MODA(F5 i Ctrl + F5)!\n"
"13.NA KRAJU ISPITA PROVJERITE DA LI STE RJEŠENJE KOPIRALI U ADEKVATAN FOLDER NA FTP SERVERU\n"
"-------------------------------------------------------------------------------\n";

enum Specializacija { KARDIOLOGIJA, ORTOPEDIJA, DERMATOLOGIJA, PEDIJATRIJA, OPSTA_MEDICINA };
const char* SpecijalizacijaIspis[]{ "KARDIOLOGIJA", "ORTOPEDIJA", "DERMATOLOGIJA", "PEDIJATRIJA", "OPSTA_MEDICINA" };

const char* crt = "\n-------------------------------------------\n";
char* AlocirajNiz(const char* sadrzaj, bool dealociraj = false) {
	if (sadrzaj == nullptr)return nullptr;
	int vel = strlen(sadrzaj) + 1;
	char* temp = new char[vel];
	strcpy_s(temp, vel, sadrzaj);
	if (dealociraj)
		delete[]sadrzaj;
	return temp;
}
string GenerisiSifru(const char* imeprezime, int broj) {
	//trenutna godina
	time_t t = time(0);
	tm now;
	localtime_s(&now, &t);

	int punaGodina = 1900 + now.tm_year;
	string godina = to_string(punaGodina).substr(2, 2);

	// Inicijali
	if (imeprezime == nullptr) return "";
	char InicijalIme = imeprezime[0];
	const char* prezime = strchr(imeprezime, ' ');
	char inicijalPrezime = 'X';  // ako nema prezime

	if (prezime != nullptr && *(prezime + 1) != '\0') {
		inicijalPrezime = *(prezime + 1);
	}
	//pravimo velika slova od malih ako se pojave
	if (islower(InicijalIme))
		InicijalIme = toupper(InicijalIme);
	if (islower(inicijalPrezime))
		inicijalPrezime = toupper(inicijalPrezime);

	// Formatiramo broj na 3 cifre s vodecim nulama
	char brojStr[4];
	sprintf_s(brojStr, sizeof(brojStr), "%03d", broj);

	// Sastavljamo sifru
	return godina + "-" + InicijalIme + inicijalPrezime + "-" + brojStr;
}
// validacija sifre - dozvoljava '-' ili ' ' kao razdvajanje
bool ValidirajSifru(const string& sifra) {
	return regex_match(sifra, regex(R"(^25[- ][A-Z]{2}[- ]\d{3}$)"));
}

template<class T1, class T2, int max>
class KolekcijaG1 {
	T1* _elementi1[max];
	T2* _elementi2[max];
	int _trenutno;
public:
	KolekcijaG1() {
		_trenutno = 0;
		for (int i = 0; i < max; i++)
		{
			_elementi1[i] = nullptr;
			_elementi2[i] = nullptr;
		}
	}
	KolekcijaG1(const KolekcijaG1& obj) {
		_trenutno = obj._trenutno;
		for (int i = 0; i < _trenutno; i++)
		{
			_elementi1[i] = new T1(*obj._elementi1[i]);
			_elementi2[i] = new T2(*obj._elementi2[i]);
		}
	}
	KolekcijaG1& operator=(const KolekcijaG1& obj) {
		if (this != &obj) {
			for (int i = 0; i < max; i++)
			{
				delete _elementi1[i];
				delete _elementi2[i];
			}
			_trenutno = obj._trenutno;
			for (int i = 0; i < _trenutno; i++)
			{
				_elementi1[i] = new T1(*obj._elementi1[i]);
				_elementi2[i] = new T2(*obj._elementi2[i]);
			}
		}
		return *this;
	}
	~KolekcijaG1() {
		for (int i = 0; i < max; i++)
		{
			delete _elementi1[i];
			delete _elementi2[i];
		}
	}
	bool AddElement(const T1& el1, const T2& el2) {
		if (_trenutno >= max)
			return false;
		for (int i = 0; i < _trenutno; i++)
			if (*_elementi1[i] == el1 && *_elementi2[i] == el2)
				return false;
		_elementi1[_trenutno] = new T1(el1);
		_elementi2[_trenutno] = new T2(el2);
		_trenutno++;
		return true;
	}
	//radimo funkciju na ovaj nacin samo u slucaju ako lokacija nije 0
	KolekcijaG1<T1, T2, max> InsertAt(int lokacija, const T1& el1, const T2& el2) {
		KolekcijaG1 < T1, T2, max> nova;
		for (int i = 0; i < lokacija; i++)
		{
			nova.AddElement(*_elementi1[i], *_elementi2[i]);
		}
		nova.AddElement(el1, el2);
		for (int i = lokacija; i < _trenutno; i++)
		{
			nova.AddElement(*_elementi1[i], *_elementi2[i]);
		}
		return nova;
	}
	KolekcijaG1<T1, T2, max>* RemoveRange(int from, int to) {
		//provjera validsnosti opsega
		if (from<0 || to >= _trenutno || from>to)
			throw exception("Nevalidan opseg!");
		//kreiramo novu kolekciju za uklonjene elemente
		KolekcijaG1<T1, T2, max>* nova = new KolekcijaG1<T1, T2, max>();
		//kopiramo elemente koje uklanjamo u novu kolekciju
		for (int i = from; i <= to; i++)
		{
			nova->AddElement(*_elementi1[i], *_elementi2[i]);
		}
		int kolicina = to - from + 1;
		//pomjeramo preostale elemente da popune prazninu 
		for (int i = to + 1; i < _trenutno; i++)
		{
			_elementi1[i - kolicina] = _elementi1[i];
			_elementi2[i - kolicina] = _elementi2[i];
		}
		//smanjujemo broj trenutnih elemenata
		_trenutno -= kolicina;
		//da ne bi imali "visece pokazivace" zbog pomjeranja mjesta:
		for (int i = _trenutno; i < _trenutno + kolicina; i++) {
			_elementi1[i] = nullptr;
			_elementi2[i] = nullptr;
		}
		return nova;
	}
	T1& getElement1(int lokacija) const { return *_elementi1[lokacija]; }
	T2& getElement2(int lokacija) const { return *_elementi2[lokacija]; }
	int getTrenutno() const { return _trenutno; }
	friend ostream& operator<< (ostream& COUT, KolekcijaG1& obj) {
		for (size_t i = 0; i < obj._trenutno; i++)
			COUT << obj.getElement1(i) << " " << obj.getElement2(i) <<
			endl;
		return COUT;
	}
};
class Termin {
	int* _sati; int* _minute; int* _sekunde;
public:
	Termin(int s = 0, int m = 0, int k = 0) {
		_sati = new int(s);
		_minute = new int(m);
		_sekunde = new int(k);
	}
	Termin(const Termin& obj) {
		_sati = new int(*obj._sati);
		_minute = new int(*obj._minute);
		_sekunde = new int(*obj._sekunde);
	}
	Termin& operator=(const Termin& obj) {
		if (this != &obj) {
			*_sati = *obj._sati;
			*_minute = *obj._minute;
			*_sekunde = *obj._sekunde;
		}
		return *this;
	}
	~Termin() {
		delete _sati; delete _minute; delete _sekunde;
	}
	bool operator==(const Termin& obj)const {
		return getSati() == obj.getSati()
			&& getMinute() == obj.getMinute()
			&& getSekunde() == obj.getSekunde();
	}
	//da bi provjerili da li su dva termina ista,koristimo:
	int SumaSekundi() const {
		return *_sekunde + (*_minute) * 60 + (*_sati) * 3600;
	}
	bool operator<=(const Termin& obj) const {
		return SumaSekundi() <= obj.SumaSekundi();
	}
	bool operator==(const Termin& obj) {
		return *_sati == *obj._sati && *_minute == *obj._minute && *_sekunde == *obj._sekunde;
	}
	int getSati() const { return *_sati; }
	int getMinute() const { return *_minute; }
	int getSekunde() const { return *_sekunde; }
	friend ostream& operator<<(ostream& COUT, const Termin& t) {
		COUT << *t._sati << ":" << *t._minute << ":" << *t._sekunde;
		return COUT;
	}
};
class Dogadjaj {
protected:
	Termin _termin;
public:
	Dogadjaj(Termin termin) : _termin(termin) {}
	virtual ~Dogadjaj() {}
	virtual string Info() const = 0;
	const Termin& getTermin() const { return _termin; }
};
class Predavanje :public Dogadjaj {
	char* _tema{ nullptr };
	Specializacija _specijalizacija;
public:
	Predavanje(const Termin& termin, const char* tema, Specializacija specijalizacija) : Dogadjaj(termin) {
		_tema = AlocirajNiz(tema);
		_specijalizacija = specijalizacija;
	}
	Predavanje(const Predavanje& obj) :Dogadjaj(obj) {
		_tema = AlocirajNiz(obj._tema);
		_specijalizacija = obj._specijalizacija;
	}
	Predavanje& operator=(const Predavanje& obj) {
		if (this != &obj) {
			delete[] _tema;
			_tema = AlocirajNiz(obj._tema);
			_specijalizacija = obj._specijalizacija;
		}
		return *this;
	}
	bool operator==(const Predavanje& obj)const {
		return strcmp(_tema, obj._tema) == 0 &&
			_termin == obj._termin &&
			_specijalizacija == obj._specijalizacija;
	}
	//apstraktna klasa
	virtual string Info()const override {
		return string("Predavanje: ") + _tema;
	}
	~Predavanje() {
		delete[] _tema;
	}
	const char* GetTema() const { return _tema; }
	Specializacija GetSpecijalizacija() const {
		return _specijalizacija;
	}
};
class Ucesnik {
	static int _id;
	char* _sifra;
	char* _imePrezime;
	vector<Dogadjaj*> _prijavljeni;

public:
	Ucesnik(const char* imePrezime) {
		_imePrezime = AlocirajNiz(imePrezime);
		//zasto c_str ->  funckija GenerisiSifru vraca string, dok funckija AlocirajNiz ocekuje obicni	C-niz	
		// ona ne zna šta je string – ocekuje obicni C-niz (const char*), a string i const char* nisu isto
		_sifra = AlocirajNiz(GenerisiSifru(_imePrezime, _id).c_str());
		_id++;
	}

	Ucesnik(const Ucesnik& obj) {
		_imePrezime = AlocirajNiz(obj._imePrezime);
		_sifra = AlocirajNiz(obj._sifra);
		//Petlja prolazi kroz sve prijavljene dogadjaje iz objekta koji kopiramo.
		for (int i = 0; i < obj._prijavljeni.size(); i++) {
			//Ovdje koristimo dynamic_cast da "provjerim je li predavanje predavanje"
			auto predavanje = dynamic_cast<Predavanje*>(obj._prijavljeni[i]);
			if (predavanje != nullptr)
				_prijavljeni.push_back(new Predavanje(*predavanje));
		}
	}

	Ucesnik& operator=(const Ucesnik& obj) {
		if (this != &obj) {
			delete[] _imePrezime;
			delete[] _sifra;
			for (auto p : _prijavljeni)
				delete p;
			_prijavljeni.clear();
			_imePrezime = AlocirajNiz(obj._imePrezime);
			_sifra = AlocirajNiz(obj._sifra);
			for (int i = 0; i < obj._prijavljeni.size(); i++) {
				auto predavanje = dynamic_cast<Predavanje*>(obj._prijavljeni[i]);
				if (predavanje != nullptr)
					_prijavljeni.push_back(new Predavanje(*predavanje));
			}
		}
		return *this;
	}

	bool operator==(const Ucesnik& obj) const {
		return strcmp(_sifra, obj._sifra) == 0;
	}

	~Ucesnik() {
		delete[] _imePrezime;
		delete[] _sifra;
		for (auto p : _prijavljeni)
			delete p;
		_prijavljeni.clear();
	}
	//provjerava da li dva ucesnika imaju razlicite sifre, 
	// i to se koristi za identifikaciju da li su to razlicite osobe.
	bool operator!=(const Ucesnik& obj) const {
		return !(*this == obj);
	}
	bool PrijaviSe(const Predavanje& p) {
		//prolazi kroz sve dogadjaju na koje je ucesnik prijavljen
		for (Dogadjaj* d : _prijavljeni) {
			//pokusavamo da konvertujemo pokazivac d u pokazivac na Predavanje* koristeci dynamic_cast.
			//ako d stvarno pokazuje na objektu tipa Predavanje, konverzija uspijeva.
			//ako nije Predavanje, rezultat je nullptr.
			//cilja nam je	da ne pokušavamo porediti predavanja sa necim što nije predavanje
			Predavanje* predavanje = dynamic_cast<Predavanje*>(d);
			if (predavanje != nullptr && *predavanje == p)
				return false; // veæ prijavljen na isto predavanje
		}
		_prijavljeni.push_back(new Predavanje(p)); // kreiraj kopiju predavanja i dodaj
		return true;
	}
	const char* getImePrezime() const { return _imePrezime; }
	const char* getSifra() const { return _sifra; }
	//prvi put nemamo const jer  mozemo mijenjati ovaj dio ,a drugi put imamo const da bi mogli citati samo citati
	vector<Dogadjaj*>& getDogadjaji() { return _prijavljeni; }
	const vector<Dogadjaj*>& getDogadjaji() const { return _prijavljeni; }
};
// Inicijalizacija statickog clana,mora uvijek biti ispod klase u kojoj se nalazi
int Ucesnik::_id = 1;
class Tim {
	char* _naziv;
	vector<Ucesnik> _clanovi;

public:
	Tim(const char* naziv) {
		_naziv = AlocirajNiz(naziv);
	}
	~Tim() {
		delete[] _naziv;
	}
	// Provjera da li je naziv isti
	bool istiTim(const char* naziv) {
		return strcmp(_naziv, naziv) == 0;
	}
	Tim(const Tim& tim) {
		_naziv = AlocirajNiz(tim._naziv);
		_clanovi = tim._clanovi;
	}

	Tim& operator=(const Tim& tim) {
		if (this == &tim) return *this;
		delete[] _naziv;
		_naziv = AlocirajNiz(tim._naziv);
		_clanovi = tim._clanovi;
		return *this;
	}

	// Dodavanje ucesnika (ako vec nije dodat)
	void DodajUcesnika(const Ucesnik& ucesnik) {
		for (int i = 0; i < _clanovi.size(); i++) {
			if (_clanovi[i] == ucesnik)
				throw exception("Ucesnik vec dodat!");
		}
		_clanovi.push_back(ucesnik);
	}

	// Metoda GetClanNaOsnovuSifre pretrazuje sve clanove tima i vraca pokazivač na onog cija se sifa poklapa sa trazenom, ili nullptr ako ga nema
	Ucesnik* GetClanNaOsnovuSifre(const string& sifra) {
		for (int i = 0; i < _clanovi.size(); i++)
			if (string(_clanovi[i].getSifra()) == sifra)
				//ako smo nasli clana vratimo njegovu adresu
				return &_clanovi[i];

		return nullptr;
	}

	// dodani getteri koji su neophodni a nema ih u postavci zadatka
	const char* getNaziv() const { return _naziv; }
	const vector<Ucesnik>& getClanovi() const { return _clanovi; }


	friend ostream& operator<<(ostream& COUT, const Tim& obj) {
		COUT << obj._naziv << endl;
		for (int i = 0; i < obj._clanovi.size(); i++) {
			COUT << obj._clanovi[i].getImePrezime() << " | "
				<< obj._clanovi[i].getSifra() << endl;
		}
		return COUT;
	}
};

class Konferencija {
	char* _naziv;
	KolekcijaG1<Tim*, Tim*, 20> _timovi;
public:
	Konferencija(const char* naziv)
	{
		_naziv = AlocirajNiz(naziv);
	}
	Konferencija(const Konferencija& obj) {
		_naziv = AlocirajNiz(obj._naziv);
		_timovi = obj._timovi;
	}
	Konferencija& operator=(const Konferencija& obj) {
		if (this != &obj) {
			delete[] _naziv; _naziv = nullptr;
			_naziv = AlocirajNiz(obj._naziv);
			_timovi = obj._timovi;
		}
		return *this;
	}
	void DodajTimove(Tim& t1, Tim& t2) {
		_timovi.AddElement(&t1, &t2);
	}

	~Konferencija() {
		delete[] _naziv; _naziv = nullptr;
	}
	bool PrijaviDogadjaj(const char* nazivTima, const char* sifraUcesnika, const Predavanje& predavanje) {
		for (int i = 0; i < _timovi.getTrenutno(); i++) {
			Tim* t1 = _timovi.getElement1(i);
			Tim* t2 = _timovi.getElement2(i);

			if (t1->istiTim(nazivTima)) {
				Ucesnik* clan = t1->GetClanNaOsnovuSifre(sifraUcesnika);
				if (clan != nullptr)
					return clan->PrijaviSe(predavanje);
				else
					return false;
			}

			if (t2->istiTim(nazivTima)) {
				Ucesnik* clan = t2->GetClanNaOsnovuSifre(sifraUcesnika);
				if (clan != nullptr)
					return clan->PrijaviSe(predavanje);
				else
					return false;
			}
		}
		return false; // Ako tim nije pronaðen
	}
	vector<Ucesnik*> operator()(Termin vrijemeOD, Termin vrijemeDO) {
		//kreiramo prazan vektor u kome cemo cuvati sve ucesnike koji zadovolje uslov
		vector<Ucesnik*> ucesnici;

		for (size_t i = 0; i < _timovi.getTrenutno(); i++) {
			Tim* tim1 = _timovi.getElement1(i);
			Tim* tim2 = _timovi.getElement2(i);
			//radi lakse obrade oba tima stavimo u vektor
			vector<Tim*> timovi = { tim1, tim2 };
			//sad prolazimo kroz oba tima
			for (size_t j = 0; j < timovi.size(); j++) {
				//uzimamo trenutni tim
				Tim* tim = timovi[j];
				//uzimamo sve clanove tog tima
				const vector<Ucesnik>& clanovi = tim->getClanovi();
				//prolazimo kroz clanove tima
				for (int k = 0; k < clanovi.size(); k++) {
					//uzimamo jednog od njih
					const Ucesnik& clan = clanovi[k];
					//svaki ucesnik ima listu dogadjaj na koje je prijavljen,a ovako dobijemo tu listu 
					const vector<Dogadjaj*>& dogadjaji = clan.getDogadjaji();
					//prolazimo krzo sve dogadjaju na koje se prijavio
					for (size_t l = 0; l < dogadjaji.size(); l++) {
						//uzmemo jedan dogadjaj
						Dogadjaj* dogadjaj = dogadjaji[l];
						//provjeravamo jer je apstraktna klasa(prebacujemo dogadjaj u predavanje)
						Predavanje* p = dynamic_cast<Predavanje*>(dogadjaj);
						//ako je dogadjaj predavanje prolazimo dalje 
						if (p != nullptr) {
							//dohvatimo termin tog dogadjaja
							Termin t = p->getTermin();
							//provjeravamo da li termin spada u zadani interval 
							if (vrijemeOD <= t && t <= vrijemeDO) {
								// provjera da li je već dodat,jer se jedan ucesnik smije pojaviti samo jednom 
								bool postoji = false;
								//prolazimo kroz sve ucesnike
								for (size_t m = 0; m < ucesnici.size(); m++) {
									if (*ucesnici[m] == clan) {
										//znaci ako vrati true da je ucesnik vec u listi sto se ne smije desiti,prekida se program
										postoji = true;
										break;
									}
								}
								//ako ucesnik jos nije dodan dodajemo ga u vektor
								if (!postoji)
									ucesnici.push_back(const_cast<Ucesnik*>(&clan));
							}
						}
					}
				}
			}
		}

		return ucesnici;
	}

	char* getNaziv() const { return _naziv; }
	KolekcijaG1<Tim*, Tim*, 20>& getTimovi() { return _timovi; }
	friend ostream& operator<<(ostream& COUT, Konferencija obj) {
		COUT << obj._naziv << endl;
		for (int i = 0; i < obj._timovi.getTrenutno(); i++) {
			COUT << *obj._timovi.getElement1(i) << *obj._timovi.getElement2(i);
		}

		return COUT;
	}
};

int main() {
	cout << PORUKA;
	cin.get();

	/* sifra korisnika treba biti u formatu GG-IN-BBB pri cemu su:
	GG - posljednje dvije cifre trenutne godine (npr.za 2025 -> 25), preuzeti vrijednost iz sistema
	IN - inicijali ucesnika, velika slova(prvo slovo imena i prezimena)
	BBB ? trocifreni redni broj ucesnika kreiran na osnovu _id-a (npr. 001, 023, 105)

	validnom sifrom treba smatrati i onu koja umjesto znaka crtica
	'-' ima znak razmak npr: 25 DM 003 ili 25 DM-003
	*/
	cout << GenerisiSifru("Denis Music", 3) << endl;//treba vratiti 25-DM-003
	cout << GenerisiSifru("Jasmin Azemovic", 14) << endl;//treba vratiti 25-JA-014
	cout << GenerisiSifru("Goran skondric", 156) << endl;//treba vratiti 25-GS-156
	cout << GenerisiSifru("emina junuz", 798) << endl;//treba vratiti 25-EJ-798
	//Za validaciju sifre koristiti funkciju ValidirajSifru koja treba, koristeci regex, osigurati postivanje osnovnih pravila
	//vezanih za format koja su definisana u prethodnom dijelu zadatka.Pored navedenih,
	if (ValidirajSifru("25-DM-003"))
		cout << "SIFRA VALIDNA" << endl;
	if (ValidirajSifru("25-JA-014") && ValidirajSifru("25-JA 014"))
		cout << "SIFRA VALIDNA" << endl;
	if (!ValidirajSifru("25-GS-15") || !ValidirajSifru("25-Gs-135") || !ValidirajSifru("25-GS-153G"))
		cout << "SIFRA NIJE VALIDNA" << endl;

	int kolekcijaTestSize = 9;
	KolekcijaG1<int, string, 10> kolekcija1;
	for (int i = 0; i < kolekcijaTestSize; i++)
		kolekcija1.AddElement(i, "Vrijednost -> " + to_string(i));
	cout << kolekcija1 << crt;
	/* metoda InsertAt treba da doda vrijednosti drugog i treceg
   parametra na lokaciju koja je definisana prvim parametrom. Povratna
   vrijednost metode
	je objekat (pozivaoc metode, u konkretnom slucaju objekata
   kolekcija1) u okviru koga su, na definisanu lokaciju, dodati
   proslijedjeni parametri.
	Nakon izvrsenja metode InsertAt, oba objekta, parovi1 i parovi2,
   bi trebali posjedovati sljedeci sadrzaj:
	0 Vrijednost -> 0
	10 Vrijednost -> 10
	1 Vrijednost -> 1
	2 Vrijednost -> 2
	* ....
	*/
	KolekcijaG1<int, string, 10> kolekcija2 = kolekcija1.InsertAt(1, 10, "Vrijednost -> 10");
	cout << kolekcija2 << crt;
	/*Metoda RemoveRange kao prvi parametar prihvata pocetnu lokaciju
   a kao drugi parametar broj elemenata koje, od pocetne lokacije uklanja
   iz kolekcije koja je pozvala
	tu metodu. U slucaju da zahtijevani broj elemenata ne postoji u
   kolekciji metoda treba baciti izuzetak.
	Na kraju, metoda treba da vrati pokazivac na novi objekat tipa
   Kolekcija koji sadrzi samo uklonjene elemente*/
	KolekcijaG1<int, string, 10>* kolekcija3 = kolekcija1.RemoveRange(1, 3);//uklanja 3 elementa pocevsi od lokacije

	cout << "Uklonjeni:\n" << *kolekcija3;
	cout << "Preostali:\n" << kolekcija1;
	try {
		kolekcija3->RemoveRange(2, 3); //pokusavaju se ukloniti nepostojeæi elementi
	}
	catch (exception& e) {
		cout << "Exception: " << e.what() << crt;
	}
	delete kolekcija3;
	kolekcija1 = kolekcija2;

	Termin termin1(19, 02, 30), termin2(10, 30, 40), termin3(14, 15, 20), termin4(16, 45, 20);

	Predavanje oboljenja_srca(termin1, "Oboljenja srca", KARDIOLOGIJA);
	Predavanje uv_zracenja(termin2, "Uloga UV zracenja u koznim oboljenjima", DERMATOLOGIJA);
	Predavanje anemije(termin3, "Anemije u svakodnevnoj praksi", OPSTA_MEDICINA);
	Ucesnik emina("Emina Junuz"), goran("Goran Skondric"), azra("Azra Maric"), tajib("Tajib Hero");
	//metoda PrijaviSe dodaje prijavu na predavanje ucesniku, ukoliko je prijava uspjesna, vraca true, a usuprotnom false.
	//onemoguciti dupliranje prijava na isto predavanje emina.PrijaviSe(oboljenja_srca);
	emina.PrijaviSe(anemije);
	goran.PrijaviSe(oboljenja_srca);
	goran.PrijaviSe(uv_zracenja);
	tajib.PrijaviSe(uv_zracenja);
	//info metoda vraca sve detalje o dogadjaju u string formatu npr.: 19:02 : 30 Oboljenja srca KARDIOLOGIJA
	if (!emina.PrijaviSe(oboljenja_srca)) {
		cout << "Ucesnik " << emina.getImePrezime() << " vec prijavljen na predavanje " << oboljenja_srca.Info() << crt;
	}
	Tim timAlpha("Tim Alpha"), timBeta("Tim Beta");
	//metoda DodajUcesnika treba da doda ucesnika u tim, ukoliko ucesnik vec nije clan tima, u suprotnom treba baciti izuzetak.

	timAlpha.DodajUcesnika(emina); timAlpha.DodajUcesnika(goran);
	timBeta.DodajUcesnika(azra); timBeta.DodajUcesnika(tajib);
	try {
		timAlpha.DodajUcesnika(emina);//emina je vec clanica tima Alpha
	}
	catch (exception& e) {
		cout << "Exception: " << e.what() << "\n";
	}

	Konferencija savremena_medicina("Umjetna inteligencija u dijagnostici i lijecenju – novo lice medicine");
	savremena_medicina.DodajTimove(timAlpha, timBeta);
	//ispisuje naziv konferencije, nazive timova i podatke o svim clanovima tima
	cout << savremena_medicina;
	//metoda PrijaviDogadjaj treba omoguciti prijavu dogadjaja / predavanja ucesniku / clanu proslijedjenog tima.na osnovu poruka
	//koje se ispisuju u nastavku, implementirati metodu PrijaviDogadjaj tako da se prijave vrse samo na osnovu ispravnih podataka.

	if (savremena_medicina.PrijaviDogadjaj(timAlpha.getNaziv(), emina.getSifra(), uv_zracenja))
		cout << "Prijava uspjesna" << crt;
	if (!savremena_medicina.PrijaviDogadjaj("Tim Gamma", emina.getSifra(), anemije))
		cout << "Pokusaj prijave dogadjaja za nepostojeci tim" << crt;
	if (!savremena_medicina.PrijaviDogadjaj(timAlpha.getNaziv(), emina.getSifra(), uv_zracenja))
		cout << "Pokusaj dupliranja prijave predavanja" << crt;
	if (!savremena_medicina.PrijaviDogadjaj(timAlpha.getNaziv(), azra.getSifra(), uv_zracenja))
		cout << "Ucesnik nije clan proslijedjenog tima" << crt;
	if (!savremena_medicina.PrijaviDogadjaj(timAlpha.getNaziv(), "24-GX-002", anemije))
		cout << "Prijava sa nepostojecom sifrom nije uspjela." << crt;
	////metoda vraca sve ucesnike koji su se na odredjenoj konferenciji prijavili u proslijedjenom terminu
	vector<Ucesnik*> ucesnici = savremena_medicina(Termin(10, 30, 40), Termin(14, 15, 20));
	for (auto u : ucesnici)
		cout << "Ucesnik: " << u->getImePrezime() << ", Sifra: " << u->getSifra() << endl;
	cin.get();
	return 0;
}
