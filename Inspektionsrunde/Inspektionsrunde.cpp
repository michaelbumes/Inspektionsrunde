#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Bereinigter Nachbereitungsstand: Konstruktoren, Getter, Fahren und Laden.
// Kein Mitschnitt des letzten Livecodes.

class Sensor {
private:
    int anzahl = 0;
    int maximum = 0;
public:
    void erfassen(int messwert);
    int getAnzahl() const;
    int getMaximum() const;
};

class Messpunkt {
private:
    string name;
    int grenzwert;
    int messwert;
public:
    Messpunkt(string startName, int startGrenzwert);
    string getName() const;
    int getGrenzwert() const;
    int getMesswert() const;
    void messen(int wert);
    bool istZuHoch() const;
};

class Bereichsmesspunkt : public Messpunkt {
private:
    int untergrenze;
public:
    Bereichsmesspunkt(string startName, int startUntergrenze, int startObergrenze);
    bool istZuNiedrig() const;
};

class Roboter {
private:
    string name;
    int position;
    int akku;
    Sensor sensor;
public:
    Roboter(string startName, int startAkku);
    Roboter(string startName);
    string getName() const;
    int getPosition() const;
    int getAkku() const;
    void fahren();
    void zurueckfahren();
    void laden();
    void pruefe(Messpunkt& punkt, int wert);
    int getAnzahlMessungen() const;
    int getHoechsterMesswert() const;
};

int waehleRoboter(vector<Roboter> flotte, int bedarf);

int main() {
    vector<Roboter> flotte;
    flotte.push_back(Roboter("Robert", 30));
    flotte.push_back(Roboter("Nova", 20));
    flotte.push_back(Roboter("Susi", 40));

    vector<Messpunkt> runde;
    runde.push_back(Messpunkt("Pumpe", 80));
    runde.push_back(Messpunkt("Motor", 90));

    // Der Roboter liefert die Messwerte der Runde als Liste.
    vector<int> werte = {75, 92};

    // Zwei Fahrten hin und zwei zurueck, je 10 Akkupunkte.
    int nr = waehleRoboter(flotte, 40);
    if (nr == -1) {
        cout << "Kein Roboter hat genug Akku.\n";
        return 0;
    }
    Roboter& gewaehlt = flotte.at(nr);

    for (int i = 0; i < runde.size(); i++) {
        gewaehlt.fahren();
        gewaehlt.pruefe(runde.at(i), werte.at(i));
    }

    // Bericht am Ende der Runde, direkt aus der Liste.
    for (int i = 0; i < runde.size(); i++) {
        cout << runde.at(i).getName() << ": " << runde.at(i).getMesswert();
        if (runde.at(i).istZuHoch()) {
            cout << " Warnung";
        }
        cout << "\n";
    }

    // Nach der Runde zur Ladestation zurueckkehren.
    gewaehlt.zurueckfahren();
    gewaehlt.zurueckfahren();
    gewaehlt.laden();
    cout << gewaehlt.getName() << ": Position " << gewaehlt.getPosition()
         << ", Akku " << gewaehlt.getAkku() << "\n";
    cout << gewaehlt.getName() << ": " << gewaehlt.getAnzahlMessungen()
         << " Messungen, hoechster Wert " << gewaehlt.getHoechsterMesswert() << "\n";

    // Flottenbericht: Zustand aller Roboter in der Liste.
    for (int i = 0; i < flotte.size(); i++) {
        cout << flotte.at(i).getName() << ": Akku " << flotte.at(i).getAkku()
             << ", Messungen " << flotte.at(i).getAnzahlMessungen() << "\n";
    }

    // Druckmessstelle: erlaubt sind 3 bis 8.
    Bereichsmesspunkt druck("Druck", 3, 8);
    vector<int> pruefwerte = {2, 3, 8, 9};
    for (int i = 0; i < pruefwerte.size(); i++) {
        druck.messen(pruefwerte.at(i));
        cout << druck.getName() << ": " << druck.getMesswert();
        if (druck.istZuNiedrig()) {
            cout << " zu niedrig";
        }
        if (druck.istZuHoch()) {
            cout << " zu hoch";
        }
        cout << "\n";
    }
    return 0;
}

Roboter::Roboter(string startName, int startAkku) {
    name = startName;
    position = 0;
    if (startAkku >= 0 && startAkku <= 100) {
        akku = startAkku;
    } else {
        akku = 0;
    }
}

Roboter::Roboter(string startName) {
    name = startName;
    position = 0;
    akku = 100;
}

string Roboter::getName() const {
    return name;
}
int Roboter::getPosition() const {
    return position;
}
int Roboter::getAkku() const {
    return akku;
}

void Roboter::fahren() {
    if (position >= 3) {
        cout << name << " bleibt stehen: Endposition erreicht.\n";
    }
    else if (akku < 10) {
        cout << name << " bleibt stehen: Akku reicht nicht.\n";
    }
    else {
        position = position + 1;
        akku = akku - 10;
        cout << name << " faehrt zu Position " << position << ".\n";
    }
}

void Roboter::zurueckfahren() {
    if (position <= 0) {
        cout << name << " bleibt stehen: Anfangsposition erreicht.\n";
    }
    else if (akku < 10) {
        cout << name << " bleibt stehen: Akku reicht nicht.\n";
    }
    else {
        position = position - 1;
        akku = akku - 10;
        cout << name << " faehrt zurueck zu Position " << position << ".\n";
    }
}

void Roboter::laden() {
    if (position == 0) {
        akku = 100;
    }
}

void Roboter::pruefe(Messpunkt& punkt, int wert) {
    sensor.erfassen(wert);
    punkt.messen(wert);
}

int Roboter::getAnzahlMessungen() const {
    return sensor.getAnzahl();
}

int Roboter::getHoechsterMesswert() const {
    return sensor.getMaximum();
}

Messpunkt::Messpunkt(string startName, int startGrenzwert) {
    name = startName;
    grenzwert = startGrenzwert;
    messwert = 0;
}

string Messpunkt::getName() const {
    return name;
}

int Messpunkt::getGrenzwert() const {
    return grenzwert;
}

int Messpunkt::getMesswert() const {
    return messwert;
}

void Messpunkt::messen(int wert) {
    messwert = wert;
}

bool Messpunkt::istZuHoch() const {
    return messwert > grenzwert;
}

Bereichsmesspunkt::Bereichsmesspunkt(string startName, int startUntergrenze, int startObergrenze)
    : Messpunkt(startName, startObergrenze) {
    untergrenze = startUntergrenze;
}

bool Bereichsmesspunkt::istZuNiedrig() const {
    return getMesswert() < untergrenze;
}

void Sensor::erfassen(int messwert) {
    if (anzahl == 0 || messwert > maximum) {
        maximum = messwert;
    }
    anzahl++;
}

int Sensor::getAnzahl() const {
    return anzahl;
}

int Sensor::getMaximum() const {
    return maximum;
}

int waehleRoboter(vector<Roboter> flotte, int bedarf) {
    for (int i = 0; i < flotte.size(); i++) {
        if (flotte.at(i).getAkku() >= bedarf) {
            return i;
        }
    }
    return -1;
}
