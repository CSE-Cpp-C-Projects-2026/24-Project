#ifndef REPAIRJOB_H
#define REPAIRJOB_H

#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
using namespace std;

class RepairJob {
private:
    int jobId, customerId, itemId, technicianId;
    string issue, diagnosis, priority, status;
    string createdDate, estCompletion, remarks;
    bool approved;
    double labourCost, partsCost;

    inline static int jobCount = 0;

    static int statusIndex(const string& s) {
        static const char* flow[] = {"Received", "Diagnosed", "Awaiting Approval",
            "In Repair", "Testing", "Ready", "Delivered"};
        for (int i = 0; i < 7; i++)
            if (s == flow[i]) return i;
        return -1;
    }

    int priorityRank() const {
        if (priority == "High") return 0;
        if (priority == "Medium") return 1;
        return 2;
    }

public:
    RepairJob() : jobId(0), customerId(0), itemId(0), technicianId(0),
        issue(""), diagnosis(""), priority("Medium"), status("Received"),
        createdDate(""), estCompletion(""), remarks(""), approved(false),
        labourCost(0), partsCost(0) {}

    RepairJob(int cust, int item, const string& iss, const string& prio,
              const string& created, const string& est, const string& rem = "")
        : jobId(++jobCount), customerId(cust), itemId(item), technicianId(0),
          issue(iss), diagnosis(""), priority(prio), status("Received"),
          createdDate(created), estCompletion(est), remarks(rem),
          approved(false), labourCost(0), partsCost(0) {
        if (iss.empty()) throw invalid_argument("Issue cannot be empty");
        if (prio != "High" && prio != "Medium" && prio != "Low")
            throw invalid_argument("Priority must be High, Medium or Low");
        if (est < created)
            throw invalid_argument("Estimated date is before intake date");
    }

    RepairJob(const RepairJob& o) = default;

    static void syncCounter(int maxId) {
        if (maxId > jobCount) jobCount = maxId;
    }
    static int getJobCount() { return jobCount; }

    void diagnose(const string& d, double labour, double parts) {
        if (labour < 0 || parts < 0)
            throw invalid_argument("Costs cannot be negative");
        if (d.empty()) throw invalid_argument("Diagnosis cannot be empty");
        diagnosis = d;
        labourCost = labour;
        partsCost = parts;
        updateStatus("Diagnosed");
    }

    void assignTechnician(int techId) {
        if (status == "Delivered") throw logic_error("Job already delivered");
        if (techId <= 0) throw invalid_argument("Invalid technician ID");
        technicianId = techId;
    }

    void setApproval(bool a) { approved = a; }

    void updateStatus(const string& newStatus) {
        int cur = statusIndex(status), nxt = statusIndex(newStatus);
        if (nxt < 0) throw invalid_argument("Unknown status: " + newStatus);
        if (nxt != cur + 1)
            throw logic_error("Invalid transition: " + status + " -> " + newStatus);
        if (newStatus == "In Repair" && !approved)
            throw logic_error("Customer approval required before repair");
        status = newStatus;
    }

    void addPartsCost(double c) {
        if (c < 0) throw invalid_argument("Cost cannot be negative");
        partsCost += c;
    }

    double total() const { return labourCost + partsCost; }

    bool operator<(const RepairJob& o) const {
        if (priorityRank() != o.priorityRank())
            return priorityRank() < o.priorityRank();
        return jobId < o.jobId;
    }

    void display() const {
        cout << "Job " << jobId << " | Cust " << customerId << " | Item " << itemId
             << " | Tech " << technicianId << "\n  Issue: " << issue
             << " | Priority: " << priority << " | Status: " << status
             << "\n  Intake: " << createdDate << " | Due: " << estCompletion
             << " | Approved: " << (approved ? "Yes" : "No")
             << "\n  Labour: " << labourCost << " | Parts: " << partsCost
             << " | Total: " << total() << "\n";
    }

    string toLine() const {
        ostringstream o;
        o << jobId << '|' << customerId << '|' << itemId << '|' << technicianId
          << '|' << issue << '|' << diagnosis << '|' << priority << '|' << status
          << '|' << createdDate << '|' << estCompletion << '|' << remarks
          << '|' << approved << '|' << labourCost << '|' << partsCost;
        return o.str();
    }

    static RepairJob fromLine(const string& line) {
        istringstream in(line);
        string f[14];
        for (int i = 0; i < 14; i++)
            if (!getline(in, f[i], '|')) throw runtime_error("Corrupt job record");

        RepairJob j;
        j.jobId = stoi(f[0]); j.customerId = stoi(f[1]);
        j.itemId = stoi(f[2]); j.technicianId = stoi(f[3]);
        j.issue = f[4]; j.diagnosis = f[5]; j.priority = f[6]; j.status = f[7];
        j.createdDate = f[8]; j.estCompletion = f[9]; j.remarks = f[10];
        j.approved = (f[11] == "1");
        j.labourCost = stod(f[12]); j.partsCost = stod(f[13]);
        syncCounter(j.jobId);
        return j;
    }

    int getJobId() const { return jobId; }
    int getCustomerId() const { return customerId; }
    int getItemId() const { return itemId; }
    int getTechnicianId() const { return technicianId; }
    string getStatus() const { return status; }
    string getPriority() const { return priority; }
    string getEstCompletion() const { return estCompletion; }
    string getCreatedDate() const { return createdDate; }
    double getLabourCost() const { return labourCost; }
    double getPartsCost() const { return partsCost; }

    friend void printJobSummary(const RepairJob& j);
};

inline void printJobSummary(const RepairJob& j) {
    cout << "[Job " << j.jobId << "] " << j.issue << " - " << j.status
         << " - Rs." << j.total() << "\n";
}

#endif
