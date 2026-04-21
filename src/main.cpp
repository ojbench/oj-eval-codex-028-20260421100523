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
    vector<string> ranking; // names in current ranking order (last FLUSH/START)
    unordered_map<string, int> pos; // name -> 1-based rank (last FLUSH/START)
    // Live ordered set based on current scores; used to build ranking quickly on FLUSH
    struct Cmp {
        const unordered_map<string, Student>* pmp;
        bool operator()(const string &a, const string &b) const {
            if (a == b) return false;
            const Student &A = pmp->at(a);
            const Student &B = pmp->at(b);
            if (A.avg_floor != B.avg_floor) return A.avg_floor > B.avg_floor;
            for (int i = 0; i < 9; ++i) {
                if (A.score[i] != B.score[i]) return A.score[i] > B.score[i];
            }
            return A.name < B.name;
        }
    };
    Cmp cmp{&mp};
    std::set<string, Cmp> live(cmp);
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
                // build live set and initial ranking
                live.clear();
                for (auto &kv : mp) live.insert(kv.first);
                ranking.clear();
                ranking.reserve(live.size());
                for (const auto &name : live) ranking.push_back(name);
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
            // Maintain live set order: erase old before mutation, then insert new
            if (started) {
                auto sit = live.find(name);
                if (sit != live.end()) live.erase(sit);
            }
            it->second.score[code] = sc;
            it->second.avg_floor = avg_floor_of(it->second.score);
            if (started) live.insert(name);
            // ranking not auto-updated until FLUSH per statement
        } else if (cmd == "FLUSH") {
            if (!started) continue; // nothing to do until started
            // rebuild ranking efficiently from live set order
            ranking.clear();
            ranking.reserve(live.size());
            for (const auto &name : live) ranking.push_back(name);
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
