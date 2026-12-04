#include <iostream> // interagieren im terminal
#include <fstream> // zum einlesen der config
#include <string> // string als datentyp
#include <filesystem> // um den ordner zu durchsuchen etc
#include <vector> // vector als datentype
#include <cmath> // für PI
#include <algorithm>
#include <cctype>
#include <iomanip>

using namespace std;

// Variablen
bool Entwicklerversion;
double Pr, A, B, C;
string Pfad;
string configDatei = "Config.txt";
//Pfade
const string PFAD_T  = "T";
const string PFAD_V  = "V";
const string PFAD_D  = "d";
const string PFAD_Re = "Re";

class Tropfen {
    public:
        int hostID, tropfenID;
        double Q, Nu, h, Zelle, d;

        Tropfen(int tID, int hID){
            tropfenID =tID;
            hostID = hID;
        }

    void tropfenRechnungen(double d, double Re, double T, double Tc){
        Nu = 2 + 0.6 * pow(Re, 1.0/2) * pow(Pr, 1.0/3); //berechnen der Nußelt Zahl
        Zelle = (A * pow(Tc -273.15, 2) + B * (Tc - 273.15) + C) * 0.001; //Zelle ist die Wärmeleitfahigkeit lambda der jeweiligen Zelle
        h = (Nu * Zelle)/d; // berechnen des Wärmeübergangskoeffizient
        Q = h * M_PI * pow(d, 2) * (Tc - T); //berechnen der Wärmeübertragungsrate
    }

};

void leseConfig(string dateiName){
    // Config öffnen
    ifstream datei(dateiName);

    // Prüfe ob die Config geöffnet werden kann, wenn nicht --> Fehlermeldung
    if (!datei) {
        cerr << "Fehler: " << dateiName << " konnte nicht geoeffnet werden." << endl;
        exit(1); // abbruch der funktion
    }

    // jede Zeile einlesen und ausgaben im Terminal 
    string zeile;
    while(getline(datei, zeile)){

        //Kommentare und leere Zeilen ignorieren, checken was die ersten zwei Zeichen einer Zeile sind, wenn dort // steht wird die Zeile ignoriert
        if (zeile.empty() || zeile.substr(0, 2) == "//") {
            continue;
        }

        int pos = zeile.find('='); // position des = finden und in pos speichern
        string name = zeile.substr(0, pos - 1); // was vor dem = steht
        string wert = zeile.substr(pos + 2); // was nach dem = steht
        
        // Wert der passenden Variable zuordnen
        if (name == "Pfad") {
            Pfad = wert;
        }
        else if (name == "Entwicklerversion") {
            Entwicklerversion = (wert == "True");   // true, wenn in der Config "True" steht, man kann nicht direkt = wert machen da wert ein string ist und kein bool
        }
        else if (name == "Pr") {
            Pr = stod(wert);                        // Text zu Zahl durch stod (string to double)
        }
        else if (name == "A") {
            A = stod(wert);
        }
        else if (name == "B") {
            B = stod(wert);
        }
        else if (name == "C") {
            C = stod(wert);
        }
        else {
            cerr << "Warnung: unbekannter Eintrag in Config: " << name << endl; //error wenn irgendwas in der Config steht was da nicht hingehört
        }
    }
}

void erstelleZellIDVector(vector<int>& zielort, const string& basisPfad, const string& zeitordner){
    filesystem::path datei = filesystem::path(basisPfad) / zeitordner / "lagrangian" / "reactingCloud1" / "positions";
    ifstream f(datei); //Datei zum Lesen wird geöffnet
    string inhalt;
    while(getline(f, inhalt)){
        int pos = inhalt.find(")");
        if (pos == string::npos || pos == 0){
            continue;
        }
        zielort.push_back(stoi(inhalt.substr(pos + 1)));
    }
}

void erstelleTropfenVector(vector<double>& zielort, const string& basisPfad, const string& zeitordner, const string& zielPfad, int Anzahl){
    filesystem::path datei = filesystem::path(basisPfad) / zeitordner / "lagrangian" / "reactingCloud1" / zielPfad;
    ifstream f(datei); //Datei zum Lesen wird geöffnet
    string inhalt;
    int index = 0;
    while(getline(f, inhalt)){
        if (20 < index && index < (Anzahl + 21)){
            zielort.push_back(stod(inhalt));
        }
        index += 1;
    }
}

void erstelleZellenVector(vector<double>& zielort, const string& basisPfad, const string& zeitordner, const string& zielPfad){
    filesystem::path datei = filesystem::path(basisPfad) / zeitordner / zielPfad;
    ifstream f(datei); //Datei zum Lesen wird geöffnet
    string inhalt;
    int index = 0;
    while(getline(f, inhalt)){
        if (22 < index && index < 120023){
            zielort.push_back(stod(inhalt));
        }
        index += 1;
    }
}

void configAusgabe(bool EV){ //Funktion die die globelen Variabelen ausgibt die in der Config gespeichert waren zum testen
    if (EV){
        cout << "Pfad: " << Pfad << endl;
        cout << "Entwicklerversion: " << Entwicklerversion << endl;
        cout << "Pr: " << Pr << endl;
        cout << "A: " << A << endl;
        cout << "B: " << B << endl;
        cout << "C: " << C << endl;
    }
}

//Quicksort aus dem Praktikum im 2.Semester. Aufgabe 20
void quickSort(vector<string>& arr, int low, int high){ // & nach dem vector damit auch der "echte" Vector sortiert wird und keine kopie
        int i, j;
        if (low < high) {
            double pivot = stod(arr[low]);
            i = low;
            j = high;
            while( i <= j){
                while(stod(arr[i]) < pivot){
                    i++;
                }
                while(stod(arr[j]) > pivot){
                    j--;
                }
                if (i <= j){
                    string speicher = arr[i];
                    arr[i] = arr[j];
                    arr[j] = speicher;
                    i++;
                    j--;
                }
            }
            quickSort(arr, low, j);
            quickSort(arr, i, high);
        }
}

vector<string> leseZeitordner(string ordnerPfad){
    vector<string> ordnerliste; // vector mit dem namen ordnerliste und dem datentype string 
    for (filesystem::directory_entry eintrag : filesystem::directory_iterator(ordnerPfad)){ //Nimmt jeden eintrag aus dem ordner einer nach dem anderen und nennt ihn eintrag
        string name = eintrag.path().filename().string(); //.path() nimmt den Pfad des Eintrags, .filename() nimmt nur den Name am Ende des Pfads, .string() wandelt den Namen in ein string um 
        if(!isdigit(name[0])){ // checkt ob die erste stelle eine Zahl ist wenn nicht wird der eintraf übersprungen
            continue;
        }
        ordnerliste.push_back(name); //hängt den eintrag am ende der ordnerliste an 
    }
    quickSort(ordnerliste, 0, ordnerliste.size() - 1); //Quicksort aus dem letzten Semester wandelt die Ordnernamen in doubles und sortiert diese nach größe
    if(Entwicklerversion){ // checkt ob die Entwicklerversion true ist 
        for (int i = 0; i < ordnerliste.size(); i++){ // geht alle einträge des vectors ordnerliste durch
        cout << ordnerliste[i] << endl; // gibt jeden eintrag im terminal aus 
        }
    }
 return ordnerliste;
}

int leseAnzahlTropfen(const string& basisPfad, const string& zeitordner){ //Funktion um Anzahl Tropfen einzulesen, int wird zurückgegeben

    // Pfad zusammenbauen: <Pfad>/<Zeitordner>/lagrangian/reactingCloud1/T
    filesystem::path datei = filesystem::path(basisPfad) / zeitordner / "lagrangian" / "reactingCloud1" / "T";

    ifstream f(datei); //Datei zum Lesen wird geöffnet
    if (!f) {
        cerr << "Fehler: " << datei << " konnte nicht geoeffnet werden." << endl; //wenn Öffnen fehlgeschlagen, dann Fehlermedlung
        exit(1);
    }

    string zeile; //Variable um aktuell gelesene zeile zwischenzuspeichern
    
    while (getline(f, zeile)) { //Loop über alle Zeilen der Datei
        // Leerzeichen, Tabs und \r (Windows-Zeilenende) am Ende entfernen
        while (!zeile.empty() && isspace((unsigned char)zeile.back())) {
            zeile.pop_back();
        }
        // Erste Zeile, die ausschließlich aus Ziffern besteht, ist die Anzahl
        if (!zeile.empty() && all_of(zeile.begin(), zeile.end(), ::isdigit)) {
            int anzahl = stoi(zeile); //string to integer
            if (Entwicklerversion) {
                cout << "Zeitordner " << zeitordner << ": " << anzahl << " Tropfen" << endl;
            } //Kontrollausgabe, wenn Entwicklerversion= true
            return anzahl; //Anzahl wird zurückgegeben und Funktion beendet
        }
    }

    cerr << "Fehler: keine Anzahl in " << datei << " gefunden." << endl; // wenn ganze Datei durchlaufen, ohne Anzahl zu finden Programmabbruch
    exit(1);
}
 /*//Gleichungen 
    //Gleichung 1
    double Qd(double hd, double dd, double Tc, double Td){
    return (hd*dd*dd*M_PI*(Tc-Td));
}

    //Gleichung 3
    double Nud(double Red){
    return (2+0.6*pow(Red,0.5)*pow(Pr,1.0/3.0));
}

    //Gleichung 2
    double hd(double Nud, double dd, double lampdac){
    return ((Nud*lampdac)/dd);
}

    //Gleichung 4
    double lampdac(double A,double B, double C, double Tc){
    return (((A*pow((Tc-273.15),2)+B*(Tc-273.15)+C))*0.001);
}   */

    //Gleichung 5
    double qcconv(double VcGas, double *Q,int nTropfen){
    double qcconv=0.0;
    for(int i=0;i<nTropfen;i++){ // für die Summe von den Qds einer Zelle
        qcconv+=(1.0/VcGas)*(-1.0)*(Q[i]);
    }
    return qcconv;
}

    //Gleichung 6
    double VcGas(double Vc, double *d, int nTropfen){
    double VcGas=Vc;
    for (int i = 0; i<nTropfen;i++){ //für die Summe von dem Volumen der Tropfen einer Zelle
        VcGas-=(M_PI/6.0)*pow(d[i],3);
    }
    return VcGas;
}

    //Gleichung 7
    double qcsteam(double qcconv, double qT){
    return (qT-qcconv);
}

// Hilfsfunktion: schreibt ein Feld mit dem Header der Vorlage (T-Datei)
void schreibeFeld(const filesystem::path& ordner, const string& name,
                  const vector<double>& werte)
{
    ifstream in(ordner / "T");                 // Vorlage: Tropfen-T
    if (!in) { cerr << "Vorlage nicht lesbar: " << ordner / "T" << endl; exit(1); }

    ofstream out(ordner / name);               // Zieldatei, z.B. .../Nu
    if (!out) { cerr << "Datei nicht schreibbar: " << ordner / name << endl; exit(1); }

    string zeile;
    while (getline(in, zeile)) {
        while (!zeile.empty() && isspace((unsigned char)zeile.back())) zeile.pop_back();

        if (zeile.find("object") != string::npos) {      // Name im Header ersetzen
            out << "    object      " << name << ";\n";
            continue;
        }
        if (!zeile.empty() && all_of(zeile.begin(), zeile.end(), ::isdigit)) {
            break;                                       // Anzahlzeile: Header ist zu Ende
        }
        out << zeile << "\n";
    }

    out << werte.size() << "\n(\n" << setprecision(10);
    for (double w : werte) out << w << "\n";
    out << ")\n\n\n// ************************************************************************* //\n";

    if (Entwicklerversion) cout << "Geschrieben: " << ordner / name << " (" << werte.size() << " Werte)\n";
}

void schreibeDatenTropfen(const string& basisPfad, const string& zeitordner,
                          const vector<Tropfen>& tropfen)
{
    filesystem::path ordner = filesystem::path(basisPfad) / zeitordner / "lagrangian" / "reactingCloud1";

    vector<double> NuVec, QVec;
    for (const Tropfen& t : tropfen) {      // Werte aus den Objekten einsammeln
        NuVec.push_back(t.Nu);
        QVec.push_back(t.Q);
    }

    schreibeFeld(ordner, "Nu", NuVec);
    schreibeFeld(ordner, "Q",  QVec);
}

int main() {
    leseConfig(configDatei);
    configAusgabe(Entwicklerversion);

    vector <string> zeiten= leseZeitordner(Pfad);
    vector <int> ZellID; // Vector ZellID
    vector <double> tt; // Vector Temperatur Tropfen
    vector <double> td; // Vector Durchmesser Tropfen
    vector <double> tre; // Vector Reynoldszahl Tropfen
    vector <double> tz; // Vector Temperatur Zelle 
    vector <double> vz; // Vector Zelle Volumen

    int nTropfen = leseAnzahlTropfen(Pfad, zeiten[0]);

    vector<Tropfen> tropfen; // Vector Tropfen
    
    erstelleZellIDVector(ZellID, Pfad, zeiten[0]);
    erstelleTropfenVector(tt, Pfad, zeiten[0], PFAD_T, nTropfen);
    erstelleTropfenVector(td, Pfad, zeiten[0], PFAD_D, nTropfen);
    erstelleTropfenVector(tre, Pfad, zeiten[0], PFAD_Re, nTropfen);
    erstelleZellenVector(tz, Pfad, zeiten[0], PFAD_T);
    erstelleZellenVector(vz, Pfad, zeiten[0], PFAD_V);
    
    //cout << "Tropfen ID"<< " | " << "Zell ID"<< " | " << "Nu"<< " | " << "Lamda"<< " | " << "h"<< " | " << "Q" << endl;
    for(int i = 0; i < nTropfen; i++){
        Tropfen tr(i, ZellID[i]);
        tr.tropfenRechnungen(td[i], tre[i], tt[i], tz[ZellID[i]]);
        //cout << tr.tropfenID<< " | " << tr.hostID<< " | " << tr.Nu<< " | " << tr.Zelle<< " | " << tr.h<< " | " <<  tr.Q << endl;
        tropfen.push_back(tr);
    }

    if (Entwicklerversion){
    cout<<"Qvon Tropfen 0 [W]:" << tropfen[0].Q << endl;}

    vector<double> vt(vz.size());          
    for (int i = 0; i < nTropfen; i++){
        vt[ZellID[i]] += M_PI * pow(td[i], 3) / 6.0;
    }

    vector<double> vgas(vz.size());         
    vector<double> vratio(vz.size());         
    for (size_t c=0; c < vz.size(); c++){
        vgas[c]= vz[c]- vt[c];
        vratio[c] = vt[c] / vgas[c];
    }

    auto it =max_element (vratio.begin(), vratio.end()); // Iterator auf das größte Element im Vektor
    double maxvratio= *it; //liefert Wert von Zeile zuvor    
    int maxZellID= distance (vratio.begin(),it) ;// Anzahl Elemente zwischen Beginn des Vektors und maximalen Wert
    if (Entwicklerversion){
        cout <<"Maximales Wasser-Luft-Verhältnis beträgt: "<<maxvratio<<"in Zelle"<<maxZellID<<endl;
    }    

        
    
    /*double maxvratio = *max_element(vratio.begin(), vratio.end()); // funktio aus der bib algorithm
    cout << maxvratio << endl;*/

    schreibeDatenTropfen(Pfad, zeiten[0], tropfen);

    /*
    for (const string& t : zeiten) {
        int nTropfen = leseAnzahlTropfen(Pfad, t); // Pfad ist der Pfad aus der Config, t ist der aktuelle Zeitordner
        vector<Tropfen> tropfen(nTropfen);   // Vektor in Länge der Anzahl Tropfen wird erstellt 
        //  Werte einlesen und eintragen
    }
    */

    return 0; 
}


