#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <algorithm>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

const int TOTAL_SEATS = 10;


class Passenger {
public:
    int pnr;
    string name;
    int age;
    string gender;
    string train;
    int seat;       
    string status;   

    Passenger() : pnr(0), age(0), seat(-1), status("WAITING") {}

    Passenger(int pnr_, string name_, int age_, string gender_, string train_)
        : pnr(pnr_), name(name_), age(age_), gender(gender_), train(train_),
          seat(-1), status("WAITING") {}

    void print() const {
        cout << left
             << setw(8)  << pnr
             << setw(18) << name
             << setw(5)  << age
             << setw(8)  << gender
             << setw(24) << train
             << setw(6)  << (seat == -1 ? string("-") : to_string(seat))
             << setw(10) << status
             << "\n";
    }
};

class ReservationSystem {
private:
    vector<Passenger> confirmed;     
    queue<Passenger>  waitingList;   
    map<int, bool>    pnrExists;    
    int nextPnr;
    int nextSeat;

public:
    ReservationSystem() : nextPnr(1001), nextSeat(1) {}

    
    void bookTicket(const string& name, int age, const string& gender, const string& train) {
        Passenger p(nextPnr, name, age, gender, train);

        if ((int)confirmed.size() < TOTAL_SEATS) {
            p.status = "CONFIRMED";
            p.seat = nextSeat++;
            confirmed.push_back(p);          
            cout << "\n[OK] Ticket CONFIRMED. PNR: " << p.pnr << "  Seat: " << p.seat << "\n";
        } else {
            p.status = "WAITING";
            waitingList.push(p);             
            cout << "\n[WAITLIST] No seats available. Added to waiting list. PNR: "
                 << p.pnr << "  Queue position: " << waitingList.size() << "\n";
        }

        pnrExists[p.pnr] = true;            
    }

    
    void cancelTicket(int pnr) {
        if (pnrExists.find(pnr) == pnrExists.end()) {  
            cout << "\n[ERROR] No booking found for PNR " << pnr << ".\n";
            return;
        }

        
        auto it = find_if(confirmed.begin(), confirmed.end(),
                           [pnr](const Passenger& p) { return p.pnr == pnr; });

        if (it != confirmed.end()) {
            int freedSeat = it->seat;
            string name = it->name;
            confirmed.erase(it);             
            pnrExists.erase(pnr);
            cout << "\n[OK] Ticket " << pnr << " (" << name << ") cancelled.\n";

            if (!waitingList.empty()) {
                Passenger promoted = waitingList.front();
                waitingList.pop();           
                promoted.status = "CONFIRMED";
                promoted.seat = freedSeat;
                confirmed.push_back(promoted);
                cout << "[AUTO] Seat " << freedSeat << " assigned to " << promoted.name
                     << " (PNR " << promoted.pnr << ") from the waiting list.\n";
            }
            return;
        }

        
        queue<Passenger> temp;
        bool found = false;
        string name;
        while (!waitingList.empty()) {
            Passenger p = waitingList.front();
            waitingList.pop();
            if (p.pnr == pnr) { found = true; name = p.name; continue; }
            temp.push(p);
        }
        waitingList = temp;
        pnrExists.erase(pnr);

        if (found)
            cout << "\n[OK] Waiting-list ticket " << pnr << " (" << name << ") cancelled.\n";
    }

    
    void viewConfirmed() const {
        cout << "\n--- CONFIRMED PASSENGERS (vector, " << confirmed.size() << "/" << TOTAL_SEATS << ") ---\n";
        printHeader();
        for (const auto& p : confirmed) p.print();
        if (confirmed.empty()) cout << "(none)\n";
    }

    void viewWaitingList() const {
        cout << "\n--- WAITING LIST (queue, " << waitingList.size() << " waiting) ---\n";
        printHeader();
        queue<Passenger> temp = waitingList;   
        int pos = 1;
        while (!temp.empty()) {
            temp.front().print();
            temp.pop();
            pos++;
        }
        if (waitingList.empty()) cout << "(none)\n";
    }

   
  
    void searchByName(const string& query) const {
        string q = toLower(query);
        cout << "\n--- SEARCH RESULTS for \"" << query << "\" (linear search) ---\n";
        printHeader();
        bool any = false;
        for (const auto& p : confirmed) {          
            if (toLower(p.name).find(q) != string::npos) {
                p.print();
                any = true;
            }
        }
        if (!any) cout << "No matching passenger found.\n";
    }

    
    void searchByPNRBinary(int pnr) const {
        vector<Passenger> copy = confirmed;
        sort(copy.begin(), copy.end(),
             [](const Passenger& a, const Passenger& b) { return a.pnr < b.pnr; });

        int lo = 0, hi = (int)copy.size() - 1;
        cout << "\n--- BINARY SEARCH for PNR " << pnr << " ---\n";
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (copy[mid].pnr == pnr) {
                printHeader();
                copy[mid].print();
                return;
            } else if (copy[mid].pnr < pnr) {
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        cout << "PNR " << pnr << " not found among confirmed passengers.\n";
    }

   
    void sortByName() {
        sort(confirmed.begin(), confirmed.end(),
             [](const Passenger& a, const Passenger& b) { return a.name < b.name; });
        cout << "\n[SORTED] Confirmed passengers sorted by name.\n";
    }

    void sortByAge() {
        sort(confirmed.begin(), confirmed.end(),
             [](const Passenger& a, const Passenger& b) { return a.age < b.age; });
        cout << "\n[SORTED] Confirmed passengers sorted by age.\n";
    }

    void sortBySeat() {
        sort(confirmed.begin(), confirmed.end(),
             [](const Passenger& a, const Passenger& b) { return a.seat < b.seat; });
        cout << "\n[SORTED] Confirmed passengers sorted by seat number.\n";
    }

  
    void showStats() const {
        cout << "\n--- STATUS ---\n";
        cout << "Total seats   : " << TOTAL_SEATS << "\n";
        cout << "Confirmed     : " << confirmed.size() << "\n";
        cout << "Waiting       : " << waitingList.size() << "\n";
        cout << "Seats left    : " << max(0, TOTAL_SEATS - (int)confirmed.size()) << "\n";
    }

private:
    static string toLower(string s) {
        for (auto& c : s) c = tolower(c);
        return s;
    }

    static void printHeader() {
        cout << left
             << setw(8)  << "PNR"
             << setw(18) << "Name"
             << setw(5)  << "Age"
             << setw(8)  << "Gender"
             << setw(24) << "Train"
             << setw(6)  << "Seat"
             << setw(10) << "Status"
             << "\n";
        cout << string(79, '-') << "\n";
    }
};


void pause_() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

int main() {
    ReservationSystem rs;
    int choice;

    do {
        cout << "\n========== RAIL SARTHI - RESERVATION SYSTEM ==========\n";
        cout << "1. Book Ticket\n";
        cout << "2. Cancel Ticket\n";
        cout << "3. View Confirmed Passengers\n";
        cout << "4. View Waiting List\n";
        cout << "5. Search Passenger by Name (linear search)\n";
        cout << "6. Search Passenger by PNR (binary search)\n";
        cout << "7. Sort Confirmed Passengers (name / age / seat)\n";
        cout << "8. Show Seat Statistics\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                string name, gender, train;
                int age;
                cin.ignore();
                cout << "Name: "; getline(cin, name);
                cout << "Age: "; cin >> age;
                cin.ignore();
                cout << "Gender (Male/Female/Other): "; getline(cin, gender);
                cout << "Train (e.g. 12030 Shatabdi Express): "; getline(cin, train);
                rs.bookTicket(name, age, gender, train);
                break;
            }
            case 2: {
                int pnr;
                cout << "Enter PNR to cancel: "; cin >> pnr;
                rs.cancelTicket(pnr);
                break;
            }
            case 3:
                rs.viewConfirmed();
                break;
            case 4:
                rs.viewWaitingList();
                break;
            case 5: {
                string query;
                cin.ignore();
                cout << "Enter name (or part of it) to search: ";
                getline(cin, query);
                rs.searchByName(query);
                break;
            }
            case 6: {
                int pnr;
                cout << "Enter PNR to search: "; cin >> pnr;
                rs.searchByPNRBinary(pnr);
                break;
            }
            case 7: {
                int sortChoice;
                cout << "Sort by  1) Name  2) Age  3) Seat : ";
                cin >> sortChoice;
                if (sortChoice == 1) rs.sortByName();
                else if (sortChoice == 2) rs.sortByAge();
                else if (sortChoice == 3) rs.sortBySeat();
                else cout << "Invalid choice.\n";
                break;
            }
            case 8:
                rs.showStats();
                break;
            case 0:
                cout << "\nExiting Rail Sarthi. Goodbye!\n";
                break;
            default:
                cout << "\nInvalid choice, try again.\n";
        }

    } while (choice != 0);

    return 0;
}
