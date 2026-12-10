#ifndef HELPERFUNCTIONS_CPP
#define HELPERFUNCTIONS_CPP
#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <algorithm>
#include <climits>
#include <ctime>
#include <string>
#include <stdexcept>
#include "RepairJob.cpp"
#include "PartUsage.cpp"
using namespace std;
inline int readInt(const string& prompt, int lo = INT_MIN, int hi = INT_MAX) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= lo && v <= hi) {
            cin.ignore(1000, '\n');
            return v;
        }
        cout << "Invalid input. Enter a number";
        if (lo != INT_MIN || hi != INT_MAX)
            cout << " between " << lo << " and " << hi;
        cout << ".\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}
inline double readDouble(const string& prompt, double lo = 0.0) {
    double v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= lo) {
            cin.ignore(1000, '\n');
            return v;
        }
        cout << "Invalid value. Must be a number >= " << lo << ".\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}
inline string readText(const string& prompt, bool mandatory = true) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        if (!s.empty() || !mandatory) return s;
        cout << "This field cannot be blank.\n";
    }
}
inline string todayDate() {
    time_t t = time(nullptr);
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&t));
    return string(buf);
}

// Recursion
inline void showJobRecursively(const vector<RepairJob>& v, size_t i = 0) {
    if (i >= v.size()) return;
    v[i].display();
    showJobRecursively(v, i + 1);
}
template <typename T, typename Pred>
const T* findRecord(const vector<T>& v, Pred p) {
    for (const T& x : v)
        if (p(x)) return &x;
    return nullptr;
}

// Function pointers and filters
typedef bool (*JobFilter)(const RepairJob&);

inline bool isOpenJob(const RepairJob& j) {
    return j.getStatus() != "Delivered";
}

inline bool isDelayedJob(const RepairJob& j) {
    return isOpenJob(j) && j.getEstCompletion() < todayDate();
}

inline bool isReadyJob(const RepairJob& j) {
    return j.getStatus() == "Ready";
}

inline void jobReport(const vector<RepairJob>& v, JobFilter f, const string& title) {
    cout << "\n===== " << title << " =====\n";
    int n = 0;
    for (const RepairJob& j : v)
        if (f(j)) { j.display(); n++; }
    if (n == 0) cout << "No matching records found.\n";
    else cout << "Total: " << n << "\n";
}

// Reports
inline void technicianWorkloadReport(const vector<RepairJob>& v) {
    map<int, int> load;
    for (const RepairJob& j : v)
        if (isOpenJob(j) && j.getTechnicianId() > 0)
            load[j.getTechnicianId()]++;

    cout << "\n===== Technician Workload =====\n";
    if (load.empty()) {
        cout << "No active assignments.\n";
        return;
    }

    for (auto& p : load)
        cout << "Technician " << p.first << ": "
             << p.second << " open job(s)\n";

    auto busiest = max_element(load.begin(), load.end(),
        [](const pair<const int,int>& a, const pair<const int,int>& b) {
            return a.second < b.second;
        });

    cout << "Busiest: Technician " << busiest->first << "\n";
}

inline void revenueReport(const vector<RepairJob>& v) {
    double sum = 0;
    int n = 0;

    for (const RepairJob& j : v)
        if (j.getStatus() == "Delivered") {
            sum += j.total();
            n++;
        }

    cout << "\n===== Revenue =====\nDelivered jobs: " << n
         << "\nRevenue: " << sum << "\n";
}

inline void customerHistory(const vector<RepairJob>& v, int custId) {
    cout << "\n===== Service History: Customer " << custId << " =====\n";
    int n = 0;

    for (const RepairJob& j : v)
        if (j.getCustomerId() == custId) {
            j.display();
            n++;
        }

    if (n == 0) cout << "No history found.\n";
}

inline void partsUsageReport(const vector<PartUsage>& u) {
    map<int, int> used;

    for (const PartUsage& p : u)
        if (p.isConfirmed())
            used[p.getPartId()] += p.getQtyUsed();

    cout << "\n===== Parts Usage (confirmed) =====\n";
    if (used.empty()) {
        cout << "No confirmed usage.\n";
        return;
    }

    for (auto& p : used)
        cout << "Part " << p.first << ": " << p.second << " used\n";
}

inline void sortJobsByPriority(vector<RepairJob>& v) {
    sort(v.begin(), v.end());
}

inline int countJobsWithStatus(const vector<RepairJob>& v, const string& s) {
    return (int)count_if(v.begin(), v.end(),
        [&s](const RepairJob& j) {
            return j.getStatus() == s;
        });
}

// Text file handling
inline void saveJobsText(const vector<RepairJob>& v, const string& file) {
    ofstream out(file);
    if (!out) throw runtime_error("Cannot open file for writing: " + file);

    for (const RepairJob& j : v)
        out << j.toLine() << "\n";

    if (!out) throw runtime_error("Write failed: " + file);
}

inline vector<RepairJob> loadJobsText(const string& file) {
    ifstream in(file);
    if (!in) throw runtime_error("Cannot open file for reading: " + file);

    vector<RepairJob> v;
    string line;

    while (getline(in, line))
        if (!line.empty())
            v.push_back(RepairJob::fromLine(line));

    return v;
}

inline void saveUsageBinary(const vector<PartUsage>& v, const string& file) {
    ofstream out(file, ios::binary);
    if (!out) throw runtime_error("Cannot open file for writing: " + file);

    size_t n = v.size();
    out.write(reinterpret_cast<const char*>(&n), sizeof(n));

    for (const PartUsage& p : v) {
        int a = p.getJobId(), b = p.getPartId(), c = p.getQtyUsed();
        bool d = p.isConfirmed();

        out.write(reinterpret_cast<const char*>(&a), sizeof(a));
        out.write(reinterpret_cast<const char*>(&b), sizeof(b));
        out.write(reinterpret_cast<const char*>(&c), sizeof(c));
        out.write(reinterpret_cast<const char*>(&d), sizeof(d));
    }

    if (!out) throw runtime_error("Write failed: " + file);
}
inline vector<PartUsage> loadUsageBinary(const string& file) {
    ifstream in(file, ios::binary);
    if (!in) throw runtime_error("Cannot open file for reading: " + file);

    size_t n = 0;
    in.read(reinterpret_cast<char*>(&n), sizeof(n));
    if (!in) throw runtime_error("Corrupt or empty file: " + file);

    vector<PartUsage> v;

    for (size_t i = 0; i < n; i++) {
        int a, b, c;
        bool d;

        in.read(reinterpret_cast<char*>(&a), sizeof(a));
        in.read(reinterpret_cast<char*>(&b), sizeof(b));
        in.read(reinterpret_cast<char*>(&c), sizeof(c));
        in.read(reinterpret_cast<char*>(&d), sizeof(d));

        if (!in) throw runtime_error("Unexpected end of file: " + file);

        PartUsage p(a, b, c);
        if (d) p.confirm();
        v.push_back(p);
    }

    return v;
}

inline void saveAll(const vector<RepairJob>& jobs,
                    const vector<PartUsage>& usage) {
    try {
        saveJobsText(jobs, "jobs.txt");
        saveUsageBinary(usage, "usage.dat");
        cout << "All data saved.\n";
    }
    catch (const exception& e) {
        cerr << "Save error: " << e.what() << "\n";
        throw;
    }
}
inline void loadAll(vector<RepairJob>& jobs, vector<PartUsage>& usage) {
    try {
        jobs = loadJobsText("jobs.txt");
        usage = loadUsageBinary("usage.dat");

        cout << "Data loaded: " << jobs.size() << " job(s), "
             << usage.size() << " usage record(s).\n";
    }
    catch (const exception& e) {
        cerr << "Load error: " << e.what() << "\n";
        throw;
    }
}
#endif