
#include <bits/stdc++.h>
using namespace std;

struct Patient {
    string name;
    int age;
    string phone;
    string problem;
    int token;
};

struct Doctor {
    string id;
    string name;
    string specialization;
    string password;
    int fee;
    bool shiftOpen = false;
    int maxPatients = 0;
    int bookedCount = 0;
    int tokenCounter = 1;
    queue<Patient> patientQueue;
};

vector<Doctor> doctors;

void registerDoctor() {
    Doctor d;
    d.id = "DOC" + to_string(101 + doctors.size());

    cin.ignore();
    cout << "Doctor name: ";
    getline(cin, d.name);

    cout << "Specialization (e.g. General, Skin, Heart): ";
    getline(cin, d.specialization);

    cout << "Consultation fee: ";
    cin >> d.fee;

    cout << "Create password: ";
    cin >> d.password;

    doctors.push_back(d);

    cout << "\nRegistration successful!\n";
    cout << "Your Doctor ID: " << d.id << "\n";
    cout << "Remember this ID. You will need it to login.\n";
}

void viewQueue(int index) {
    if (doctors[index].patientQueue.empty()) {
        cout << "No patients in queue.\n";
        return;
    }
    queue<Patient> temp = doctors[index].patientQueue;
    cout << "\n--- Patient Queue ---\n";
    while (!temp.empty()) {
        Patient p = temp.front();
        temp.pop();
        cout << "Token " << p.token << " | " << p.name
             << " | Age " << p.age
             << " | " << p.phone
             << " | Problem: " << p.problem << "\n";
    }
}

void doctorDashboard(int index) {
    int choice;
    while (true) {
        cout << "\n===== Doctor Dashboard =====\n";
        cout << "Welcome, " << doctors[index].name << "\n";
        cout << "Doctor ID: " << doctors[index].id << "\n";
        cout << "Shift Status: " << (doctors[index].shiftOpen ? "OPEN" : "CLOSED") << "\n";
        cout << "Patients in queue: " << doctors[index].patientQueue.size() << "\n";
        cout << "1. Open Shift\n";
        cout << "2. Close Shift\n";
        cout << "3. View Patient Queue\n";
        cout << "4. Call Next Patient (Done)\n";
        cout << "5. Skip Current Patient\n";
        cout << "6. Logout\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "How many patients will you see today? ";
            cin >> doctors[index].maxPatients;
            doctors[index].bookedCount = 0;
            doctors[index].tokenCounter = 1;
            doctors[index].shiftOpen = true;
            cout << "Shift opened for " << doctors[index].maxPatients << " patients.\n";
        } else if (choice == 2) {
            doctors[index].shiftOpen = false;
            cout << "Shift closed.\n";
        } else if (choice == 3) {
            viewQueue(index);
        } else if (choice == 4) {
            if (doctors[index].patientQueue.empty()) {
                cout << "No patients in queue.\n";
            } else {
                Patient p = doctors[index].patientQueue.front();
                doctors[index].patientQueue.pop();
                cout << "Now seeing Token " << p.token << ": " << p.name << "\n";
                cout << "Consultation completed.\n";
            }
        } else if (choice == 5) {
            if (doctors[index].patientQueue.empty()) {
                cout << "No patients in queue.\n";
            } else {
                Patient p = doctors[index].patientQueue.front();
                doctors[index].patientQueue.pop();
                doctors[index].patientQueue.push(p);
                cout << "Token " << p.token << " (" << p.name << ") moved to the end of the queue.\n";
            }
        } else if (choice == 6) {
            cout << "Logged out successfully.\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

void loginDoctor() {
    string id, password;
    cout << "Enter Doctor ID: ";
    cin >> id;
    cout << "Enter password: ";
    cin >> password;

    for (int i = 0; i < (int)doctors.size(); i++) {
        if (doctors[i].id == id && doctors[i].password == password) {
            cout << "\nLogin successful!\n";
            doctorDashboard(i);
            return;
        }
    }
    cout << "Invalid Doctor ID or password.\n";
}

void searchDoctor() {
    if (doctors.empty()) {
        cout << "No doctors registered yet.\n";
        return;
    }
    string keyword;
    cin.ignore();
    cout << "Search by name or specialization: ";
    getline(cin, keyword);

    bool found = false;
    for (auto &d : doctors) {
        if (d.name.find(keyword) != string::npos ||
            d.specialization.find(keyword) != string::npos) {
            cout << d.id << " | " << d.name
                 << " | " << d.specialization
                 << " | Fee: Rs." << d.fee
                 << " | Shift: " << (d.shiftOpen ? "OPEN" : "CLOSED") << "\n";
            found = true;
        }
    }
    if (!found) cout << "No doctor found.\n";
}

void bookPatient() {
    cout << "\n--- Doctors with Open Shift ---\n";
    bool anyOpen = false;
    for (auto &d : doctors) {
        if (d.shiftOpen) {
            cout << d.id << " | " << d.name
                 << " | " << d.specialization
                 << " | Fee: Rs." << d.fee
                 << " | Slots left: " << (d.maxPatients - d.bookedCount) << "\n";
            anyOpen = true;
        }
    }
    if (!anyOpen) {
        cout << "No doctor has an open shift right now.\n";
        return;
    }

    string id;
    cout << "Enter Doctor ID to book: ";
    cin >> id;

    for (auto &d : doctors) {
        if (d.id == id && d.shiftOpen) {
            if (d.bookedCount >= d.maxPatients) {
                cout << "Sorry, all slots are full for this doctor.\n";
                return;
            }
            Patient p;
            cin.ignore();
            cout << "Patient name: ";
            getline(cin, p.name);
            cout << "Patient age: ";
            cin >> p.age;
            cout << "Phone number: ";
            cin >> p.phone;
            cin.ignore();
            cout << "Problem: ";
            getline(cin, p.problem);

            p.token = d.tokenCounter++;
            d.bookedCount++;
            d.patientQueue.push(p);

            cout << "\nBooking successful!\n";
            cout << "Doctor: " << d.name << " (" << d.id << ")\n";
            cout << "Patient: " << p.name << "\n";
            cout << "Your Token Number: " << p.token << "\n";
            cout << "Patients ahead of you: " << (d.patientQueue.size() - 1) << "\n";
            return;
        }
    }
    cout << "Doctor not found or shift is closed.\n";
}

int main() {
    int choice;
    while (true) {
        cout << "\n===== DOCTORUS =====\n";
        cout << "1. Doctor Register\n";
        cout << "2. Doctor Login\n";
        cout << "3. Patient Booking\n";
        cout << "4. Search Doctor\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            registerDoctor();
        } else if (choice == 2) {
            loginDoctor();
        } else if (choice == 3) {
            bookPatient();
        } else if (choice == 4) {
            searchDoctor();
        } else if (choice == 5) {
            cout << "Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}