#include <bits/stdc++.h>
using namespace std;

struct Student {
    string name;
    char gender; // 'M' or 'F'
    int cls;
    int score[9]{};
    long long avg_floor = 0; // floor average
};

static inline long long avg_floor_of(const int s[9]) {
    long long sum = 0;
    for (int i = 0; i < 9; ++i) sum += s[i];
    return sum / 9; // floor
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, Student> mp;
    vector<string> ranking; // names in current ranking order
    unordered_map<string, int> pos; // name -> 1-based rank
    bool started = false;
    string cmd;
    while (cin >> cmd) {
        if (cmd == "ADD") {
            string name; char g; int cls; int sc[9];
            cin >> name >> g >> cls;
            for (int i = 0; i < 9; ++i) cin >> sc[i];
            if (started) {
                cout << "[Error]Cannot add student now." << '\n';
                continue;
            }
            if (mp.find(name) != mp.end()) {
                cout << "[Error]Add failed." << '\n';
                continue;
            }
            Student st;
            st.name = name;
            st.gender = g;
            st.cls = cls;
            for (int i = 0; i < 9; ++i) st.score[i] = sc[i];
            st.avg_floor = avg_floor_of(st.score);
            mp[name] = st;
        } else if (cmd == "START") {
            if (!started) {
                // build initial ranking
                ranking.clear();
                ranking.reserve(mp.size());
                for (auto &kv : mp) {
                    // ensure avg computed (already set on add)
                    ranking.push_back(kv.first);
                }
                auto better = [&](const string &a, const string &b){
                    const Student &A = mp[a];
                    const Student &B = mp[b];
                    if (A.avg_floor != B.avg_floor) return A.avg_floor > B.avg_floor;
                    for (int i = 0; i < 9; ++i) {
                        if (A.score[i] != B.score[i]) return A.score[i] > B.score[i];
                    }
                    return A.name < B.name;
                };
                sort(ranking.begin(), ranking.end(), better);
                pos.clear();
                pos.reserve(ranking.size()*2+1);
                for (size_t i = 0; i < ranking.size(); ++i) pos[ranking[i]] = (int)i + 1;
                started = true;
            }
        } else if (cmd == "UPDATE") {
            string name; int code, sc;
            cin >> name >> code >> sc;
            auto it = mp.find(name);
            if (it == mp.end()) {
                cout << "[Error]Update failed." << '\n';
                continue;
            }
            it->second.score[code] = sc;
            it->second.avg_floor = avg_floor_of(it->second.score);
            // ranking not auto-updated until FLUSH per statement
        } else if (cmd == "FLUSH") {
            if (!started) continue; // nothing to do until started
            // rebuild ranking efficiently: sort names using comparator
            auto better = [&](const string &a, const string &b){
                const Student &A = mp[a];
                const Student &B = mp[b];
                if (A.avg_floor != B.avg_floor) return A.avg_floor > B.avg_floor;
                for (int i = 0; i < 9; ++i) {
                    if (A.score[i] != B.score[i]) return A.score[i] > B.score[i];
                }
                return A.name < B.name;
            };
            if (ranking.size() != mp.size()) {
                // if ADD before START only, sizes match; safe rebuild
                ranking.clear();
                ranking.reserve(mp.size());
                for (auto &kv : mp) ranking.push_back(kv.first);
            }
            sort(ranking.begin(), ranking.end(), better);
            pos.clear();
            pos.reserve(ranking.size()*2+1);
            for (size_t i = 0; i < ranking.size(); ++i) pos[ranking[i]] = (int)i + 1;
        } else if (cmd == "PRINTLIST") {
            if (!started) continue;
            for (size_t i = 0; i < ranking.size(); ++i) {
                const Student &S = mp[ranking[i]];
                cout << (i+1) << ' ' << S.name << ' ' << (S.gender=='M'?"male":"female")
                     << ' ' << S.cls << ' ' << S.avg_floor << '\n';
            }
        } else if (cmd == "QUERY") {
            string name; cin >> name;
            auto it = mp.find(name);
            if (it == mp.end()) {
                cout << "[Error]Query failed." << '\n';
                continue;
            }
            auto pit = pos.find(name);
            if (pit == pos.end()) {
                // not started or not flushed yet: if not started, no ranking; but spec says START appears once, and QUERY after START likely.
                // We'll still handle: rebuild temporary rank if not exists.
                // However, to adhere strictly: before START, QUERY likely doesn't appear per statement, so we skip.
                cout << "[Error]Query failed." << '\n';
                continue;
            }
            cout << "STUDENT " << name << " NOW AT RANKING " << pit->second << '\n';
        } else if (cmd == "END") {
            break;
        }
    }
    return 0;
}

