#pragma once

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>

#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <ctime> // Timestamp ke liye

using namespace std;

class HospitalException {
protected:
    char message[200];
public:
    HospitalException(const char* m) { strcpy(message, m); }
    virtual const char* what() const { return message; }
};

class InsufficientFundsException : public HospitalException {
public:
    InsufficientFundsException() : HospitalException("Error: Insufficient balance in patient account!") {}
};

class SlotUnavailableException : public HospitalException {
public:
    SlotUnavailableException() : HospitalException("Error: This time slot is already booked!") {}
};

class Person {
protected:
    int id;
    char name[50];
    char password[50];
public:
    virtual void displayInfo() = 0;
    virtual ~Person() {}

    const char* getName() const {
        return name;
    }

    int getId() const {
        return id;
    }

    const char* getPassword() const {
        return password;
    }
};
class Patient : public Person {
private:
    int age;
    char gender;
    char contact[12];
    float balance;

public:
    // Constructor
    Patient() : balance(0.0) {}

    // display Info 
    void displayInfo() override {
        cout << "ID: " << id << " | Name: " << name << " | Balance: PKR " << balance << endl;
    }

    int getAge() const {
        return age;
    }
    char getGender() const {
        return gender;
    }
    const char* getContact() const {
        return contact;
    }
    float getBalance() const {
        return balance;
    }

    // Operator Overloading 

    //  == to compare two patients by ID
    bool operator==(const Patient& other) const {
        return this->id == other.id;
    }

    // -= to deduct amount from balance
    void operator-=(float amount) {
        this->balance -= amount;
    }

    // += to add to balance (Top-up logic ke liye)
    void operator+=(float amount) {
        this->balance += amount;
    }

    // 4. << for formatted console output
    friend ostream& operator<<(ostream& os, const Patient& p) {
        os << "Patient ID: " << p.id << "\nName: " << p.name << "\nAge: " << p.age
            << "\nContact: " << p.contact << "\nBalance: PKR " << p.balance;
        return os;
    }

    // Getters aur Setters 
    int getId() const {
        return id;
    }

    void setData(int i, const char* n, int a, char g, const char* c, const char* p, float b) {
        id = i;
        strcpy(name, n);
        age = a;
        gender = g;
        strcpy(contact, c);
        strcpy(password, p);
        balance = b;
    }
    // Patient class ke andar add karein
    const char* getPassword() const {
        return password;
    }


};
class Admin : public Person {
public:
    Admin() {}

    void displayInfo() override {
        cout << "Admin Name: " << name << " | ID: " << id << endl;
    }

    // Login logic using getters
    int getId() const {
        return id;
    }
    const char* getPassword() const {
        return password;
    }

    void setData(int i, const char* n, const char* p) {
        id = i;
        strcpy(name, n);
        strcpy(password, p);
    }


};
class Doctor : public Person {
private:
    char specialization[50];
    float fee;
    char contact[12];

public:
    Doctor() : fee(0.0) {}


    void displayInfo() override {
        cout << "Dr. " << name << " | Specialization: " << specialization
            << " | Fee: PKR " << fee << endl;
    }

    //  Operator Overloading

    // == to compare doctors by ID
    bool operator==(const Doctor& other) const {
        return this->id == other.id;
    }

    const char* getContact() const {
        return contact;
    }

    // << for formatted console output
    friend ostream& operator<<(ostream& os, const Doctor& d) {
        os << "Doctor ID: " << d.id << "\nName: Dr. " << d.name
            << "\nSpecialization: " << d.specialization << "\nContact: " << d.contact
            << "\nFee: PKR " << d.fee;
        return os;
    }

    const char* getPassword() const {
        return password;
    }



    // Getters
    int getId() const {
        return id;
    }
    float getFee() const {
        return fee;
    }
    const char* getSpecialization() const {
        return specialization;
    }
    void setData(int i, const char* n, const char* s, const char* c, const char* p, float f) {
        id = i;
        strcpy(name, n);
        strcpy(specialization, s);
        strcpy(contact, c);
        strcpy(password, p);
        fee = f;
    }

};
class Appointment {
private:
    int appointmentID;
    int patientID;
    int doctorID;
    char date[15];     // DD-MM-YYYY
    char timeSlot[10]; //  "09:00"
    char status[15];   // pending, completed, cancelled, no-show

public:
    Appointment() {
        strcpy(status, "pending");
    }

    // Overloading == to check for conflicts (Same doctor, same date, same time)
    bool operator==(const Appointment& other) const {
        if (this->doctorID == other.doctorID &&
            strcmp(this->date, other.date) == 0 &&
            strcmp(this->timeSlot, other.timeSlot) == 0 &&
            strcmp(this->status, "cancelled") != 0 &&
            strcmp(other.status, "cancelled") != 0) {
            return true; // Conflict hai!
        }
        return false;
    }

    int getPatientId() const {
        return patientID;
    }
    // Overloading << for display1
    friend ostream& operator<<(ostream& os, const Appointment& a) {
        os << "Appt ID: " << a.appointmentID
            << " | Doctor ID: " << a.doctorID
            << " | Date: " << a.date
            << " | Slot: " << a.timeSlot
            << " | Status: " << a.status;
        return os;
    }

    // Getters aur setData zaroori hain FileHandler ke liye
    // getter and setData is necessary for the FileHandler to read/write appointments from/to file
    int getId() const {
        return appointmentID;
    }
    int getDoctorId() const {
        return doctorID;
    }
    const char* getDate() const {
        return date;
    }

    const char* getTimeSlot() const {
        return timeSlot;
    }

    const char* getStatus() const {
        return status;
    }

    void setData(int id, int pid, int did, const char* d, const char* t, const char* s) {
        appointmentID = id;
        patientID = pid;
        doctorID = did;
        strcpy(date, d);
        strcpy(timeSlot, t);
        strcpy(status, s);
    }
};

class Prescription {
private:
    int prescriptionID;
    int appointmentID;
    char medicines[500];
    char notes[300];
public:
    Prescription() {}
    void setData(int id, int apptID, const char* med, const char* n) {
        prescriptionID = id;
        appointmentID = apptID;
        strncpy(medicines, med, 499);
        strncpy(notes, n, 299);
    }
    int getId() const { return prescriptionID; }
    // FileHandler ke liye getters
    int getApptId() const { return appointmentID; }
    const char* getMedicines() const { return medicines; }
    const char* getNotes() const { return notes; }
};


template <typename T>
class Storage {
private:
    T* data;        // Pointer for dynamic array
    int count;      // Current items
    int capacity;   // Max items before needing more space

public:
    Storage(int cap = 200) : count(0), capacity(cap) {
        data = new T[capacity]; // Allocate heap memory
    }

    // Destructor is CRITICAL to free memory
    ~Storage() {
        delete[] data;
    }

    void add(T item) {
        if (count < capacity) {
            data[count] = item;
            count++;
        }
        else {
            cout << "Storage Full! (Limit reached)" << endl;
        }
    }

    bool removeByID(int searchID) {
        for (int i = 0; i < count; i++) {
            if (data[i].getId() == searchID) {
                for (int j = i; j < count - 1; j++) {
                    data[j] = data[j + 1];
                }
                count--;
                return true;
            }
        }
        return false;
    }

    T* findByID(int searchID) {
        for (int i = 0; i < count; i++) {
            if (data[i].getId() == searchID) {
                return &data[i];
            }
        }
        return nullptr;
    }

    int size() const { return count; }

    T& operator[](int index) { return data[index]; }
};

class Validator {
public:
    // Contact number must be of 11 digits
    static bool validateContact(const char* contact) {
        if (strlen(contact) != 11)
            return false;
        for (int i = 0; i < 11; i++) {
            if (!isdigit(contact[i]))
                return false;
        }
        return true;
    }

    // Password minimum 6 chars
    static bool validatePassword(const char* pass) {
        return strlen(pass) >= 6;
    }

    // Date validation (DD-MM-YYYY) 
    static bool validateDate(const char* date) {
        if (strlen(date) != 10)
            return false;
        if (date[2] != '-' || date[5] != '-')
            return false;
        return true;
    }
};

class FileHandler {
public:


    static float calculateDailyRevenue(const char* targetDate) {
        ifstream file("bills.txt");
        float total = 0.0;
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                if (line.empty()) continue;
                stringstream ss(line);
                string bid, pid, aid, amount, status, bdate;

                getline(ss, bid, ','); getline(ss, pid, ','); getline(ss, aid, ',');
                getline(ss, amount, ','); getline(ss, status, ','); getline(ss, bdate, ',');

                if (bdate == targetDate) {
                    total += stof(amount);
                }
            }
            file.close();
        }
        return total;
    }
    // function to load patients
    static void loadPatients(Storage<Patient>& storage) {
        ifstream file("patients.txt");
        if (!file.is_open())
            return; // ignore if no file

        string line;
        while (getline(file, line)) {
            if (line.empty())
                continue;

            stringstream ss(line);
            string tid, tname, tage, tgender, tcontact, tpass, tbal;

            getline(ss, tid, ',');
            getline(ss, tname, ',');
            getline(ss, tage, ',');
            getline(ss, tgender, ',');
            getline(ss, tcontact, ',');
            getline(ss, tpass, ',');
            getline(ss, tbal, ',');

            Patient p;
            // stoi aur stof for converting string into numbers
            p.setData(stoi(tid), tname.c_str(), stoi(tage), tgender[0],
                tcontact.c_str(), tpass.c_str(), stof(tbal));
            storage.add(p);
        }
        file.close();
    }
    static void viewPrescriptionsForPatient(int patientID, Storage<Appointment>& aStore) {
        ifstream file("prescriptions.txt");
        if (!file.is_open()) {
            cout << "No prescriptions found." << endl;
            return;
        }

        string line;
        bool found = false;
        while (getline(file, line)) {
            // Find the positions of our delimiters
            size_t apptPos = line.find("ApptID:");
            size_t medsPos = line.find("|Meds:");
            size_t notesPos = line.find("|Notes:");

            if (apptPos != string::npos && medsPos != string::npos) {
                // Extract the ID string and convert to integer
                int apptID = stoi(line.substr(apptPos + 7, medsPos - (apptPos + 7)));

                // Link back to the appointment storage to see who owns this
                Appointment* a = aStore.findByID(apptID);
                if (a != nullptr && a->getPatientId() == patientID) {
                    cout << "\n--- Prescription for Appt " << apptID << " ---" << endl;
                    cout << "Medicines: " << line.substr(medsPos + 6, notesPos - (medsPos + 6)) << endl;
                    cout << "Notes: " << line.substr(notesPos + 7) << endl;
                    found = true;
                }
            }
        }
        if (!found) cout << "No prescriptions found for your ID." << endl;
        file.close();
    }
    static void saveDoctorToFile(const Doctor& d) {
        ofstream file("doctors.txt", ios::app); // Use ios::app to add to the end of the file
        if (file.is_open()) {
            file << d.getId() << "," << d.getName() << "," << d.getSpecialization() << ","
                << d.getContact() << "," << d.getPassword() << "," << d.getFee() << "\n";
            file.close();
        }
    }
    static void updateAppointmentsFile(Storage<Appointment>& aStore) {
        ofstream file("appointments.txt", ios::trunc);
        if (file.is_open()) {
            for (int i = 0; i < aStore.size(); i++) {
                file << aStore[i].getId() << ","
                    << aStore[i].getPatientId() << "," // Fixed: Ab 0 nahi jayega
                    << aStore[i].getDoctorId() << ","
                    << aStore[i].getDate() << ","
                    << aStore[i].getTimeSlot() << ","
                    << aStore[i].getStatus() << "\n";
            }
            file.close();
        }
    }

    static void savePrescription(const Prescription& p) {
        ofstream file("prescriptions.txt", ios::app);
        if (file.is_open()) {
            file << p.getId() << "," << p.getApptId() << ","
                << p.getMedicines() << "," << p.getNotes() << "\n";
            file.close();
        }
    }

    static void loadAdmin(Admin& admin) {
        ifstream file("admin.txt");
        if (!file.is_open()) return;
        string line;
        if (getline(file, line)) {
            stringstream ss(line);
            string aid, aname, apass;
            getline(ss, aid, ',');
            getline(ss, aname, ',');
            getline(ss, apass, ',');
            admin.setData(stoi(aid), aname.c_str(), apass.c_str());
        }
        file.close();
    }

    static void loadAppointments(Storage<Appointment>& storage) {
        ifstream file("appointments.txt");
        if (!file.is_open())
            return;

        string line;
        while (getline(file, line)) {
            if (line.empty())
                continue;

            stringstream ss(line);
            string aid, pid, did, adate, aslot, astatus;

            getline(ss, aid, ',');
            getline(ss, pid, ',');
            getline(ss, did, ',');
            getline(ss, adate, ',');
            getline(ss, aslot, ',');
            getline(ss, astatus, ',');

            Appointment appt;
            appt.setData(stoi(aid), stoi(pid), stoi(did), adate.c_str(), aslot.c_str(), astatus.c_str());
            storage.add(appt);
        }
        file.close();
    }
    static void payBill(int patientID, int billID, Storage<Patient>& pStore) {
        ifstream file("bills.txt");
        ofstream tempFile("temp_bills.txt"); // Temporary file to update status
        string line;
        bool billFound = false;
        float billAmount = 0;

        Patient* p = pStore.findByID(patientID);
        if (!p) {
            cout << "Patient record not found in system." << endl;
            return;
        }

        if (file.is_open() && tempFile.is_open()) {
            while (getline(file, line)) {
                if (line.empty()) continue;
                stringstream ss(line);
                string bid, pid, aid, amt, stat, bdate;

                getline(ss, bid, ','); getline(ss, pid, ','); getline(ss, aid, ',');
                getline(ss, amt, ','); getline(ss, stat, ','); getline(ss, bdate, ',');

                // Check if this is the correct bill for the correct patient
                if (stoi(bid) == billID && stoi(pid) == patientID) {
                    billFound = true;
                    billAmount = stof(amt);

                    if (stat == "paid") {
                        cout << "This bill is already paid." << endl;
                        tempFile << line << "\n";
                    }
                    else if (p->getBalance() >= billAmount) {
                        // Success: Deduct from balance using overloaded -=
                        *p -= billAmount;
                        tempFile << bid << "," << pid << "," << aid << "," << amt << ",paid," << bdate << "\n";
                        cout << "Payment Successful! PKR " << amt << " deducted from your balance." << endl;

                        // Update patients.txt immediately to save the new balance
                        updatePatientsFile(pStore);
                    }
                    else {
                        cout << "Payment Failed: Insufficient funds in account." << endl;
                        tempFile << line << "\n";
                    }
                }
                else {
                    tempFile << line << "\n"; // Keep other bills as they are
                }
            }
            file.close();
            tempFile.close();

            // Finalize the file update
            remove("bills.txt");
            rename("temp_bills.txt", "bills.txt");

            if (!billFound) cout << "Bill ID not found for this patient." << endl;
        }
    }

    // function to load doctors
    static void loadDoctors(Storage<Doctor>& storage) {
        ifstream file("doctors.txt");
        if (!file.is_open())
            return;

        string line;
        while (getline(file, line)) {
            if (line.empty())
                continue;

            stringstream ss(line);
            string tid, tname, tspec, tcontact, tpass, tfee;

            getline(ss, tid, ',');
            getline(ss, tname, ',');
            getline(ss, tspec, ',');
            getline(ss, tcontact, ',');
            getline(ss, tpass, ',');
            getline(ss, tfee, ',');

            Doctor d;
            d.setData(stoi(tid), tname.c_str(), tspec.c_str(),
                tcontact.c_str(), tpass.c_str(), stof(tfee));
            storage.add(d);
        }
        file.close();
    }

    // Inside class FileHandler
    static void saveNewAppointment(const Appointment& appt, int pid, int did, float fee) {
        // 1. Save Appointment
        ofstream apptFile("appointments.txt", ios::app);
        if (apptFile.is_open()) {
            apptFile << appt.getId() << "," << pid << "," << did << ","
                << appt.getDate() << "," << appt.getTimeSlot() << ","
                << appt.getStatus() << "\n";
            apptFile.close();
        }

        // 2. Generate Bill using the specific doctor's fee
        ofstream billFile("bills.txt", ios::app);
        if (billFile.is_open()) {
            // Format: bill_id, patient_id, appt_id, fee, status, date
            billFile << appt.getId() << "," << pid << "," << appt.getId()
                << "," << fee << ",paid," << appt.getDate() << "\n";
            billFile.close();
        }
    }

    // 2. Poori Patients File ko update karna (Balance change hone par)
    static void updatePatientsFile(Storage<Patient>& pStore) {
        ofstream file("patients.txt", ios::trunc); // ios::trunc purana data delete karke naya likhta hai
        if (file.is_open()) {
            for (int i = 0; i < pStore.size(); i++) {
                file << pStore[i].getId() << ","
                    << pStore[i].getName() << ","
                    << pStore[i].getAge() << ","
                    << pStore[i].getGender() << ","
                    << pStore[i].getContact() << ","
                    << pStore[i].getPassword() << ","
                    << pStore[i].getBalance() << "\n";
            }
            file.close();
        }
    }
    // 3. Security Log Entry (Failed logins ke liye)
    static void logSecurityEvent(const char* dt, const char* role, int id, const char* result) {
        ofstream logFile("security_log.txt", ios::app);
        if (logFile.is_open()) {
            logFile << dt << "," << role << "," << id << "," << result << "\n";
            logFile.close();
        }
    }
};
void patientMenu(Patient& currentPatient, Storage<Doctor>& dStore, Storage<Appointment>& aStore, Storage<Patient>& pStore) {
    int choice;
    while (true) {
        cout << "\nWelcome, " << currentPatient.getName() << endl;
        currentPatient.displayInfo();
        cout << "========================" << endl;
        cout << "1. Book Appointment" << endl;
        cout << "2. View My Appointments" << endl;
        cout << "3. View My Prescriptions" << endl;
        cout << "4. Pay Bill" << endl;       // Renamed Choice 4
        cout << "5. Add Balance (Top-up)" << endl; // Renamed Choice 5
        cout << "6. Cancel Appointment" << endl;  // Renamed Choice 6
        cout << "7. Logout" << endl;              // Final Choice
        cout << "Selection: "; cin >> choice;



        if (choice == 1) {
            char searchSpec[50];
            cout << "Enter specialization to search (e.g. Cardiology): ";
            cin >> searchSpec;

            // 1. Manual Case-Insensitive Search
            bool found = false;
            cout << "\nAvailable Doctors:" << endl;
            for (int i = 0; i < dStore.size(); i++) {
                bool match = true;
                const char* docSpec = dStore[i].getSpecialization();

                // Manually comparing each character using tolower
                int j = 0;
                while (searchSpec[j] != '\0' || docSpec[j] != '\0') {
                    if (tolower(searchSpec[j]) != tolower(docSpec[j])) {
                        match = false;
                        break;
                    }
                    j++;
                }

                if (match) {
                    cout << dStore[i] << endl; // Overloaded << use ho raha hai
                    found = true;
                }
            }

            if (!found) {
                cout << "No doctors available for that specialization." << endl;
                continue;
            }

            // 2. Select Doctor
            int docID;
            cout << "\nEnter Doctor ID: ";
            cin >> docID;
            Doctor* selectedDoc = dStore.findByID(docID);
            if (selectedDoc == nullptr) {
                cout << "Doctor not found." << endl;
                continue;
            }

            // 3. Date Selection & Validation
            char dateStr[15];
            bool dateValid = false;
            for (int attempt = 1; attempt <= 3; attempt++) {
                cout << "Enter date (DD-MM-YYYY): ";
                cin >> dateStr;
                if (Validator::validateDate(dateStr)) {
                    dateValid = true;
                    break;
                }
                cout << "Invalid date format. Attempt " << attempt << "/3" << endl;
            }
            if (!dateValid) continue;

            // 4. Time Slot Selection
            const char* slots[] = { "09:00", "10:00", "11:00", "12:00", "13:00", "14:00", "15:00", "16:00" };
            cout << "\nAvailable Slots for " << dateStr << ":" << endl;

            for (int i = 0; i < 8; i++) {
                bool taken = false;
                // Conflict check using overloaded == in Appointment
                for (int j = 0; j < aStore.size(); j++) {
                    if (aStore[j].getDoctorId() == docID &&
                        strcmp(aStore[j].getDate(), dateStr) == 0 &&
                        strcmp(aStore[j].getTimeSlot(), slots[i]) == 0 &&
                        strcmp(aStore[j].getStatus(), "cancelled") != 0) {
                        taken = true;
                        break;
                    }
                }
                if (!taken) cout << "[" << slots[i] << "] ";
            }

            char selectedSlot[10];
            cout << "\nEnter time slot: ";
            cin >> selectedSlot;

            // 5. Balance Check
            try {
                if (currentPatient.getBalance() < selectedDoc->getFee()) {
                    throw InsufficientFundsException(); // Use your custom exception
                }
                // Finalizing Appointment logic goes here if balance is enough...
            }
            catch (const HospitalException& e) {
                cout << "\nAlert: " << e.what() << endl; // Uses your virtual what() function
                continue;
            }

            // 6. Finalizing Appointment
            // Deduct balance using overloaded -=
            currentPatient -= selectedDoc->getFee();

            // Create new appointment
            int newID = aStore.size() + 1; // Simplification for now
            Appointment newAppt;
            newAppt.setData(newID, currentPatient.getId(), docID, dateStr, selectedSlot, "pending");

            aStore.add(newAppt);

            FileHandler::saveNewAppointment(newAppt, currentPatient.getId(), docID, selectedDoc->getFee());

            // Note: Ideally, yahan FileHandler call hona chahiye files update karne ke liye
            cout << "Appointment booked successfully! ID: " << newID << endl;
        }
        else if (choice == 2) {
            cout << "\n--- Your Booked Appointments ---" << endl;
            bool found = false;
            for (int i = 0; i < aStore.size(); i++) {
                // We filter appointments by the current patient's unique ID
                if (aStore[i].getPatientId() == currentPatient.getId()) {
                    // This uses your overloaded << operator from the Appointment class
                    cout << aStore[i] << endl;
                    found = true;
                }
            }
            if (!found) {
                cout << "You have no appointments scheduled." << endl;
            }
        }
        else if (choice == 3) {
            // This calls the static function from FileHandler to read prescriptions.txt
            // It passes the logged-in patient's ID and the appointment storage for verification.

            FileHandler::viewPrescriptionsForPatient(currentPatient.getId(), aStore);

            // Optional: Add a pause so the user can read the prescription before the menu reappears
            cout << "\nPress Enter to return to menu...";
            cin.ignore();
            cin.get();
        }

        else if (choice == 4) {
            int bID;
            cout << "Enter Bill ID to Pay: ";
            cin >> bID;
            // Calling the function you just added
            FileHandler::payBill(currentPatient.getId(), bID, pStore);
        }
        else if (choice == 5) {
            float amount;
            cout << "Enter amount to add: PKR ";
            cin >> amount;
            if (amount > 0) {
                currentPatient += amount; // Uses your overloaded += operator
                FileHandler::updatePatientsFile(pStore); // Save changes to patients.txt
                cout << "Balance updated! New Balance: PKR " << currentPatient.getBalance() << endl;
            }
        }
        else if (choice == 6) {
            int apptID;
            cout << "Enter Appointment ID to cancel: ";
            cin >> apptID;

            Appointment* appt = aStore.findByID(apptID);
            if (appt != nullptr && appt->getPatientId() == currentPatient.getId()) {
                // Change status to cancelled
                appt->setData(appt->getId(), appt->getPatientId(), appt->getDoctorId(),
                    appt->getDate(), appt->getTimeSlot(), "cancelled");

                FileHandler::updateAppointmentsFile(aStore); // Sync with file
                cout << "Appointment #" << apptID << " cancelled successfully." << endl;
            }
            else {
                cout << "Error: Appointment not found or you are not authorized." << endl;
            }
        }
        if (choice == 7) {
            cout << "Logging out..." << endl;
            break;
        }
        else {
            cout << "Invalid selection! Please choose 1-7." << endl;
        }

    }
}
void doctorMenu(Doctor& currentDoc, Storage<Appointment>& aStore) {
    int choice;
    while (true) {
        cout << "\n===============================================" << endl;
        cout << "      Welcome Dr. " << currentDoc.getName() << endl;
        cout << "===============================================" << endl;
        cout << "1. View Today's Appointments" << endl;
        cout << "2. Update Appointmeint " << endl;
        cout << "3. Write Prescription" << endl;
        cout << "4. Logout" << endl;
        cout << "Selection: ";
        cin >> choice;

        if (choice == 4) break;

        // Aaj ki date manually handle kar rahe hain filhal (Requirement ke mutabiq)
        char today[15] = "02-05-2026";

        if (choice == 1) {
            cout << "\n--- Your Schedule for " << today << " ---" << endl;
            bool found = false;
            for (int i = 0; i < aStore.size(); i++) {
                // Filter by Doctor ID and Date
                if (aStore[i].getDoctorId() == currentDoc.getId() && strcmp(aStore[i].getDate(), today) == 0) {
                    cout << aStore[i] << endl;
                    found = true;
                }
            }
            if (!found) cout << "No appointments scheduled for today." << endl;
        }

        else if (choice == 2) {
            int apptID, statusChoice;
            cout << "\nEnter Appointment ID to update: ";
            cin >> apptID;

            Appointment* appt = aStore.findByID(apptID);
            if (appt != nullptr && appt->getDoctorId() == currentDoc.getId()) {
                cout << "Select New Status:\n1. Completed\n2. No-Show\n3. Cancelled\nChoice: ";
                cin >> statusChoice;

                string newStatus;
                if (statusChoice == 1) newStatus = "completed";
                else if (statusChoice == 2) newStatus = "no-show";
                else newStatus = "cancelled";

                // Update in RAM (setData use kar rahe hain)
                appt->setData(appt->getId(), appt->getPatientId(), appt->getDoctorId(), appt->getDate(), appt->getTimeSlot(), newStatus.c_str());

                // File Persistence (Save to file immediately)
                // Note: FileHandler::updateAppointmentsFile function define hona chahiye
                FileHandler::updateAppointmentsFile(aStore);

                cout << "Status updated to [" << newStatus << "] successfully!" << endl;
            }
            else {
                cout << "Error: Invalid ID or you are not authorized to edit this appointment." << endl;
            }
        }

        else if (choice == 3) {
            int apptID;
            cout << "\nEnter Appointment ID for Prescription: ";
            cin >> apptID;

            Appointment* appt = aStore.findByID(apptID);
            // Ensure appointment exists and is marked 'completed' before prescribing
            if (appt != nullptr && strcmp(appt->getStatus(), "completed") == 0) {
                string meds, instructions;
                cout << "Enter Medicines: ";
                cin.ignore();
                getline(cin, meds);
                cout << "Special Instructions: ";
                getline(cin, instructions);

                ofstream pFile("prescriptions.txt", ios::app);
                if (pFile.is_open()) {
                    // MATCH THIS FORMAT EXACTLY:
                    pFile << "ApptID:" << apptID << "|Meds:" << meds << "|Notes:" << instructions << endl;
                    pFile.close();
                    cout << "Prescription saved successfully!" << endl;
                }
            }
            else {
                cout << "Error: Prescription can only be written for 'completed' appointments." << endl;
            }
        }
    }
}
void adminMenu(Storage<Doctor>& dStore, Storage<Patient>& pStore, Storage<Appointment>& aStore) {
    int choice;
    while (true) {
        cout << "\n--- Admin Control Panel ---" << endl;
        cout << "1. Add New Doctor" << endl;
        cout << "2. View All Patients" << endl;
        cout << "3. View All Appointments" << endl;
        cout << "4. Generate Daily Revenue Report" << endl;
        cout << "5. Discharge Patient" << endl;
        cout << "6. Logout" << endl;
        cout << "Selection: ";
        cin >> choice;

        if (choice == 6) break;

        if (choice == 1) {
            int id;
            char n[50], s[50], c[12], p[50];
            float f;

            cout << "\n--- Add New Doctor ---" << endl;
            cout << "Enter ID: "; cin >> id;
            cout << "Enter Name: ";
            cin.ignore();
            cin.getline(n, 50);
            cout << "Enter Specialization: ";
            cin.getline(s, 50);
            cout << "Enter Contact (11 digits): ";
            cin >> c;
            cout << "Enter Password: ";
            cin >> p;
            cout << "Enter Fee: ";
            cin >> f;

            // Use your Validator class here
            if (Validator::validateContact(c)) {
                Doctor newDoc;
                newDoc.setData(id, n, s, c, p, f);

                dStore.add(newDoc);               // Add to RAM (Storage template)
                FileHandler::saveDoctorToFile(newDoc); // Save to doctors.txt

                cout << "Doctor [Dr. " << n << "] added successfully!" << endl;
            }
            else {
                cout << "Error: Invalid contact number. Must be 11 digits." << endl;
            }
        }
        else if (choice == 2) {
            cout << "\n--- Registered Patients ---" << endl;
            for (int i = 0; i < pStore.size(); i++) {
                pStore[i].displayInfo();
            }
        }
        else if (choice == 3) {
            cout << "\n--- All Appointments ---" << endl;
            for (int i = 0; i < aStore.size(); i++) {
                cout << aStore[i] << endl;
            }
        }
        else if (choice == 4) {
            char rDate[15];
            cout << "Enter Date (DD-MM-YYYY): "; cin >> rDate;
            float total = FileHandler::calculateDailyRevenue(rDate);
            cout << "\n******************************************" << endl;
            cout << "      TOTAL REVENUE (" << rDate << "): PKR " << total << endl;
            cout << "******************************************" << endl;
        }
        else if (choice == 5) {
            int pID;
            cout << "Enter Patient ID to Discharge: ";
            cin >> pID;

            Patient* p = pStore.findByID(pID);
            if (p != nullptr) {
                // 1. Log the discharge to a separate file (for hospital records)
                ofstream dFile("discharged_patients.txt", ios::app);
                if (dFile.is_open()) {
                    dFile << "ID:" << p->getId() << " | Name:" << p->getName()
                        << " | Discharged on: " << __DATE__ << endl;
                    dFile.close();
                }

                // 2. Remove from RAM (Storage template)
                string pName = p->getName(); // Keep name for the confirmation message
                pStore.removeByID(pID);

                // 3. Sync RAM back to the file (Overwrite patients.txt without this patient)
                FileHandler::updatePatientsFile(pStore);

                cout << "Patient [" << pName << "] has been discharged and records updated." << endl;
            }
            else {
                cout << "Error: Patient ID not found!" << endl;
            }
        }
    }
}
int failedAttempts = 0; // Global variable

void loginSystem(Storage<Patient>& pStore, Storage<Doctor>& dStore, Storage<Appointment>& aStore, Admin& adminAccount) {
    if (failedAttempts >= 3) {
        cout << "\n******************************************" << endl;
        cout << "ACCOUNT LOCKED. Please contact admin." << endl;
        cout << "******************************************" << endl;
        exit(0);
    }

    int choice;
    // Updated display to match logic
    cout << "\n1. Patient Login\n2. Doctor Login\n3. Admin Login\n4. Register New Patient\n5. Exit\nSelection: ";
    cin >> choice;

    if (choice == 5) exit(0);

    // --- REGISTRATION LOGIC MUST COME BEFORE ASKING FOR LOGIN ID ---
    if (choice == 4) {
        int id = pStore.size() + 101;
        char n[50], p[50], c[12], g;
        int a;
        float b = 0.0;

        cout << "\n--- Patient Registration ---" << endl;
        cout << "Enter Full Name: "; cin.ignore(); cin.getline(n, 50);
        cout << "Enter Age: "; cin >> a;
        cout << "Enter Gender (M/F): "; cin >> g;
        cout << "Enter Contact (11 digits): "; cin >> c;
        cout << "Create Password: "; cin >> p;

        if (Validator::validateContact(c) && Validator::validatePassword(p)) {
            Patient newPatient;
            newPatient.setData(id, n, a, g, c, p, b);
            pStore.add(newPatient);
            FileHandler::updatePatientsFile(pStore);
            cout << "Registration Successful! Your ID is: " << id << endl;
        }
        else {
            cout << "Registration Failed: Invalid contact or password (min 6 chars)." << endl;
        }
        return;
    }

    // --- NOW ASK FOR LOGIN CREDENTIALS ---
    int inputID; char inputPass[50];
    cout << "Enter ID: "; cin >> inputID;
    cout << "Enter Password: "; cin >> inputPass;

    bool loginSuccess = false;
    string role = "Unknown";

    if (choice == 1) {
        role = "Patient";
        Patient* p = pStore.findByID(inputID);
        if (p != nullptr && strcmp(p->getPassword(), inputPass) == 0) {
            loginSuccess = true;
            patientMenu(*p, dStore, aStore, pStore);
        }
    }
    else if (choice == 2) {
        role = "Doctor";
        Doctor* d = dStore.findByID(inputID);
        if (d != nullptr && strcmp(d->getPassword(), inputPass) == 0) {
            loginSuccess = true;
            doctorMenu(*d, aStore);
        }
    }
    else if (choice == 3) {
        role = "Admin";
        if (adminAccount.getId() == inputID && strcmp(adminAccount.getPassword(), inputPass) == 0) {
            loginSuccess = true;
            adminMenu(dStore, pStore, aStore);
        }
    }

    // Handling login result
    if (loginSuccess) {
        failedAttempts = 0;
    }
    else {
        failedAttempts++;
        cout << "\nInvalid Credentials! Attempts left: " << (3 - failedAttempts) << endl;
        time_t now = time(0);
        char* dt = ctime(&now);
        if (dt[strlen(dt) - 1] == '\n') dt[strlen(dt) - 1] = '\0';
        FileHandler::logSecurityEvent(dt, role.c_str(), inputID, "FAILED");
    }
}

