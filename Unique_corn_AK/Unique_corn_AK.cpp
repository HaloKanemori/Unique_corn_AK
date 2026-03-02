#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Unicorn {
private:
    string name;
    static vector<string> used;

    static bool name_taken(const string& n) {
        for (const auto& used_name : used)
            if (used_name == n) {
                return true;
            }
        return false;
    }

public:
    Unicorn(const string& newName) {
        if (name_taken(newName)) {
            cout << "A unicorn named \"" << newName << "\" exists" << endl;
            name = "";
        }
        else {
            name = newName;
            used.push_back(name);
            cout << "Unicorn " << name << " has been created." << endl;
        }
    }

    ~Unicorn() {
        if (name != "") {
            for (int i = 0; i < used.size(); i++) {
                if (used[i] == name) {
                    used.erase(used.begin() + i);
                    break;
                }
            }
            cout << "Unicorn " << name << " has lost magic." << endl;
        }
    }

    bool is_valid() const { return name != ""; }

    static bool is_name_taken(const string& n) {
        return name_taken(n);
    }
};

vector<string> Unicorn::used;

int main() {
    vector<Unicorn*> unicorns;
    string name;

    while (true) {
        cout << "input a unicorn name (quit to stop): ";
        cin >> name;
        if (name == "quit") {
            break;
        }

        if (!Unicorn::is_name_taken(name)) {
            Unicorn* uc = new Unicorn(name);
            if (uc->is_valid()) {
                unicorns.push_back(uc);
            }
            else {
                delete uc;
            }
        }
        else {
            cout << "no duplicate unicorn." << endl;
        }

        cout << endl;
    }

    for (Unicorn* uc : unicorns) {
        delete uc;
    }
}