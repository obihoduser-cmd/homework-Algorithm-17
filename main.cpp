#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <stdexcept>

using namespace std;

class Sport {
protected:
    string name;
    int players;
    double popularity;

public:
    Sport(const string& n, int p, double pop) : name(n), players(p), popularity(pop) {}
    virtual ~Sport() {}

    string getName() const { return name; }
    int getPlayers() const { return players; }
    double getPopularity() const { return popularity; }

    virtual string getType() const = 0;
    virtual void print() const = 0;
    virtual string toLine() const = 0;
};

class Football : public Sport {
public:
    Football(const string& n, int p, double pop) : Sport(n, p, pop) {}
    string getType() const override { return "Football"; }
    void print() const override {
        cout << "[Футбол] " << name << ", игроков: " << players << ", популярность: " << popularity << "\n";
    }
    string toLine() const override {
        return "FOOTBALL " + name + " " + to_string(players) + " " + to_string(popularity);
    }
};

class Basketball : public Sport {
public:
    Basketball(const string& n, int p, double pop) : Sport(n, p, pop) {}
    string getType() const override { return "Basketball"; }
    void print() const override {
        cout << "[Баскетбол] " << name << ", игроков: " << players << ", популярность: " << popularity << "\n";
    }
    string toLine() const override {
        return "BASKETBALL " + name + " " + to_string(players) + " " + to_string(popularity);
    }
};

class Tennis : public Sport {
public:
    Tennis(const string& n, int p, double pop) : Sport(n, p, pop) {}
    string getType() const override { return "Tennis"; }
    void print() const override {
        cout << "[Теннис] " << name << ", игроков: " << players << ", популярность: " << popularity << "\n";
    }
    string toLine() const override {
        return "TENNIS " + name + " " + to_string(players) + " " + to_string(popularity);
    }
};

void saveFile(const vector<Sport*>& items, const string& file) {
    ofstream out(file);
    if (!out) throw runtime_error("Не удалось открыть файл для записи");
    out << items.size() << "\n";
    for (const Sport* s : items) out << s->toLine() << "\n";
}

void loadFile(vector<Sport*>& items, const string& file) {
    ifstream in(file);
    if (!in) throw runtime_error("Не удалось открыть файл для чтения");
    for (Sport* s : items) delete s;
    items.clear();

    int n;
    in >> n;
    for (int i = 0; i < n; i++) {
        string type, name;
        int players;
        double pop;
        in >> type >> name >> players >> pop;
        if (type == "FOOTBALL") items.push_back(new Football(name, players, pop));
        else if (type == "BASKETBALL") items.push_back(new Basketball(name, players, pop));
        else if (type == "TENNIS") items.push_back(new Tennis(name, players, pop));
    }
}

int main() {
    setlocale(LC_ALL, "ru");

    vector<Sport*> items = {
        new Football("Футбол", 11, 95.5),
        new Basketball("Баскетбол", 5, 82.0),
        new Tennis("Теннис", 2, 78.3)
    };

    int cmd = -1;
    while (cmd != 0) {
        cout << "\n1-Показать 2-Сорт. по игрокам 3-Поиск по виду 4-Сохранить 5-Загрузить 0-Выход: ";
        cin >> cmd;
        try {
            if (cmd == 1) {
                for (const Sport* s : items) s->print();
            } else if (cmd == 2) {
                sort(items.begin(), items.end(), [](Sport* a, Sport* b) {
                    return a->getPlayers() < b->getPlayers();
                });
                cout << "Отсортировано.\n";
            } else if (cmd == 3) {
                string t;
                cout << "Тип (Football/Basketball/Tennis): ";
                cin >> t;
                for (const Sport* s : items) {
                    if (s->getType() == t) s->print();
                }
            } else if (cmd == 4) {
                saveFile(items, "sport.txt");
                cout << "Сохранено.\n";
            } else if (cmd == 5) {
                loadFile(items, "sport.txt");
                cout << "Загружено.\n";
            }
        } catch (const exception& e) {
            cout << "Ошибка: " << e.what() << "\n";
        }
    }

    for (Sport* s : items) delete s;
    return 0;
}
