#pragma once
#include "HospitalLogic.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <string>
#include <vector>
#include <functional>
#include <sstream>
#include <cstring>
#include <optional>
#include <memory>
#include <algorithm> // Needed for std::reverse

#ifdef _WIN32
#define strcasecmp _stricmp
#endif

// ─────────────────────────────────────────────
//  SCREEN STATES & COLOURS
// ─────────────────────────────────────────────
enum class Screen {
    MAIN_MENU, PATIENT_LOGIN, DOCTOR_LOGIN, ADMIN_LOGIN, PATIENT_REGISTER,
    PATIENT_DASHBOARD, DOCTOR_DASHBOARD, ADMIN_DASHBOARD, BOOK_APPOINTMENT,
    VIEW_APPOINTMENTS, VIEW_PRESCRIPTIONS, PAY_BILL, ADD_BALANCE,
    CANCEL_APPOINTMENT, ADMIN_ADD_DOCTOR, ADMIN_VIEW_PATIENTS,
    ADMIN_VIEW_APPOINTMENTS, ADMIN_REVENUE, ADMIN_DISCHARGE,
    DOCTOR_VIEW_SCHEDULE, DOCTOR_UPDATE_STATUS, DOCTOR_WRITE_PRESCRIPTION,
    ADMIN_VIEW_LOGS, EXIT // Added ADMIN_VIEW_LOGS here
};

// ─────────────────────────────────────────────
//  HIGH-CONTRAST MEDICAL THEME
// ─────────────────────────────────────────────
namespace Palette {
    const sf::Color BG = sf::Color(15, 18, 22);       // Deep dark background
    const sf::Color PANEL = sf::Color(25, 30, 38);       // Slightly lighter card
    const sf::Color ACCENT = sf::Color(0, 160, 255);      // Bright electric blue outline
    const sf::Color BTN_NORMAL = sf::Color(12, 50, 120);      // Deep royal navy blue
    const sf::Color BTN_HOVER = sf::Color(20, 80, 180);      // Brighter blue on hover
    const sf::Color BTN_DANGER = sf::Color(180, 30, 40);      // Darker, richer red
    const sf::Color BTN_SUCCESS = sf::Color(20, 130, 50);      // Richer green
    const sf::Color TEXT_MAIN = sf::Color(255, 255, 255);    // PURE WHITE
    const sf::Color TEXT_DIM = sf::Color(180, 190, 200);    // Brighter grey for hints
    const sf::Color INPUT_BG = sf::Color(10, 12, 16);       // Very dark input boxes
    const sf::Color INPUT_ACTIVE = sf::Color(15, 35, 70);       // Rich blue when typing
    const sf::Color DIVIDER = sf::Color(60, 70, 85);       // Clearer borders
}

// ─────────────────────────────────────────────
//  GUI COMPONENTS
// ─────────────────────────────────────────────
struct Button {
    sf::RectangleShape shape; sf::Text label; sf::Color normalColor, hoverColor;
    std::function<void()> onClick; bool isHovered = false;

    Button(const sf::Font& font) : label(font) {}
    void init(float x, float y, float w, float h, const std::string& text, bool danger = false) {
        normalColor = danger ? Palette::BTN_DANGER : Palette::BTN_NORMAL;
        hoverColor = danger ? sf::Color(220, 60, 80) : Palette::BTN_HOVER;
        shape.setPosition({ x, y }); shape.setSize({ w, h }); shape.setFillColor(normalColor);
        shape.setOutlineThickness(1.5f); shape.setOutlineColor(Palette::ACCENT);

        label.setString(text); label.setCharacterSize(15); label.setFillColor(Palette::TEXT_MAIN);
        sf::FloatRect tb = label.getLocalBounds();
        label.setOrigin({ tb.position.x + tb.size.x / 2.f, tb.position.y + tb.size.y / 2.f });
        label.setPosition({ x + w / 2.f, y + h / 2.f });
    }
    void update(sf::Vector2f mousePos) {
        isHovered = shape.getGlobalBounds().contains(mousePos);
        shape.setFillColor(isHovered ? hoverColor : normalColor);
    }
    void draw(sf::RenderWindow& win) const { win.draw(shape); win.draw(label); }
};

struct InputField {
    sf::RectangleShape box; sf::Text displayText, hintText;
    std::string value; bool isActive = false, isPassword = false;

    InputField(const sf::Font& font) : displayText(font), hintText(font) {}
    void init(float x, float y, float w, float h, const std::string& hintStr, bool password = false) {
        isPassword = password; box.setPosition({ x, y }); box.setSize({ w, h });
        box.setFillColor(Palette::INPUT_BG); box.setOutlineThickness(1.5f); box.setOutlineColor(Palette::DIVIDER);
        displayText.setCharacterSize(14); displayText.setFillColor(Palette::TEXT_MAIN);
        displayText.setPosition({ x + 10, y + h / 2.f - 10 });
        hintText.setString(hintStr); hintText.setCharacterSize(13);
        hintText.setFillColor(Palette::TEXT_DIM); hintText.setPosition({ x + 10, y + h / 2.f - 9 });
    }
    void handleEvent(const sf::Event& event) {
        if (!isActive) return;
        if (const auto* textEvent = event.getIf<sf::Event::TextEntered>()) {
            if (textEvent->unicode == 8 && !value.empty()) value.pop_back();
            else if (textEvent->unicode >= 32 && value.size() < 50) value += static_cast<char>(textEvent->unicode);
        }
    }
    void activate(sf::Vector2f mp) {
        isActive = box.getGlobalBounds().contains(mp);
        box.setOutlineColor(isActive ? Palette::ACCENT : Palette::DIVIDER);
        box.setFillColor(isActive ? Palette::INPUT_ACTIVE : Palette::INPUT_BG);
    }
    void draw(sf::RenderWindow& win) {
        win.draw(box);
        if (value.empty() && !isActive) win.draw(hintText);
        else {
            std::string shown = isPassword ? std::string(value.size(), '*') : value;
            if (isActive) shown += "|";
            displayText.setString(shown); win.draw(displayText);
        }
    }
};

struct ListView {
    sf::RectangleShape panel; sf::Font* font = nullptr;
    std::vector<std::string> items; int scrollOffset = 0, visibleRows = 8;
    float rowHeight = 36.f, x, y, w, h;

    void init(float px, float py, float pw, float ph, sf::Font& f) {
        x = px; y = py; w = pw; h = ph; font = &f;
        visibleRows = static_cast<int>(ph / rowHeight);
        panel.setPosition({ px, py }); panel.setSize({ pw, ph });
        panel.setFillColor(Palette::PANEL); panel.setOutlineThickness(1.f);
        panel.setOutlineColor(Palette::DIVIDER);
    }
    void setItems(const std::vector<std::string>& newItems) { items = newItems; scrollOffset = 0; }
    void scroll(float delta) {
        scrollOffset -= static_cast<int>(delta);
        if (scrollOffset < 0) scrollOffset = 0;
        int maxOff = static_cast<int>(items.size()) - visibleRows;
        if (scrollOffset > maxOff) scrollOffset = std::max(0, maxOff);
    }
    void draw(sf::RenderWindow& win) {
        win.draw(panel);
        int end = std::min(scrollOffset + visibleRows, (int)items.size());
        for (int i = scrollOffset; i < end; i++) {
            float ry = y + (i - scrollOffset) * rowHeight;
            sf::RectangleShape row({ w - 2, rowHeight - 2 });
            row.setPosition({ x + 1, ry + 1 }); row.setFillColor(i % 2 == 0 ? Palette::PANEL : sf::Color(22, 42, 75));
            win.draw(row);
            sf::Text t(*font, items[i], 13);
            t.setFillColor(Palette::TEXT_MAIN); t.setPosition({ x + 12, ry + 8 });
            win.draw(t);
        }
    }
};

struct Toast {
    sf::RectangleShape bg; sf::Text msg; sf::Clock timer; bool visible = false;
    Toast(const sf::Font& font) : msg(font) {}
    void init(float winW, float winH) {
        bg.setSize({ 420, 50 }); bg.setPosition({ winW / 2.f - 210, winH - 80 });
        bg.setOutlineThickness(1.5f); msg.setCharacterSize(14);
    }
    void show(const std::string& s, bool success = true) {
        bg.setFillColor(success ? sf::Color(20, 100, 50) : sf::Color(120, 20, 30));
        bg.setOutlineColor(success ? Palette::BTN_SUCCESS : Palette::BTN_DANGER);
        msg.setString(s); visible = true; timer.restart();
    }
    void draw(sf::RenderWindow& win) {
        if (visible && timer.getElapsedTime().asSeconds() < 3.f) {
            win.draw(bg); msg.setPosition({ bg.getPosition().x + 10, bg.getPosition().y + 15 }); win.draw(msg);
        }
        else visible = false;
    }
};

// ─────────────────────────────────────────────
//  MAIN GUI HANDLER 
// ─────────────────────────────────────────────
class GUIHandler {
public:
    GUIHandler(Storage<Patient>& p, Storage<Doctor>& d, Storage<Appointment>& a, Admin& adm)
        : patients(p), doctors(d), appointments(a), adminAccount(adm) {
        if (!font.openFromFile("assets/Montserrat-Regular.ttf")) font.openFromFile("C:/Windows/Fonts/arial.ttf");
        toast = std::make_unique<Toast>(font);
    }

    void run() {
        sf::RenderWindow window(sf::VideoMode({ 1024, 720 }), "MediCore HMS 3.0", sf::Style::Close | sf::Style::Titlebar);
        window.setFramerateLimit(60);
        toast->init(1024, 720);
        goTo(Screen::MAIN_MENU);

        while (window.isOpen()) {
            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) window.close();
                for (auto& inp : inputs) inp->handleEvent(*event);

                if (const auto* mb = event->getIf<sf::Event::MouseButtonReleased>()) {
                    if (mb->button == sf::Mouse::Button::Left) {
                        sf::Vector2f mp = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                        for (auto& inp : inputs) inp->activate(mp);

                        std::function<void()> pendingAction = nullptr;
                        for (auto& b : buttons) {
                            if (b->shape.getGlobalBounds().contains(mp) && b->onClick) {
                                pendingAction = b->onClick; break;
                            }
                        }
                        if (pendingAction) pendingAction();
                    }
                }
                if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
                    listView.scroll(wheel->delta);
                }
            }
            sf::Vector2f mPos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            for (auto& b : buttons) b->update(mPos);

            window.clear(Palette::BG);
            drawScreen(window);
            toast->draw(window);
            window.display();
        }
    }

private:
    Storage<Patient>& patients; Storage<Doctor>& doctors; Storage<Appointment>& appointments; Admin& adminAccount;
    sf::Font font; Screen currentScreen = Screen::MAIN_MENU;
    std::unique_ptr<Toast> toast;
    Patient* loggedPatient = nullptr; Doctor* loggedDoctor = nullptr; int failedAttempts = 0;

    std::vector<std::unique_ptr<Button>> buttons;
    std::vector<std::unique_ptr<InputField>> inputs;
    ListView listView; std::string statusMsg;

    void goTo(Screen s) {
        currentScreen = s; buttons.clear(); inputs.clear(); statusMsg.clear();
        listView.panel.setSize({ 0, 0 }); listView.items.clear();
        if (s == Screen::MAIN_MENU) failedAttempts = 0;
        buildUI();
    }

    void addBtn(float x, float y, float w, float h, std::string lbl, std::function<void()> act, bool danger = false) {
        auto b = std::make_unique<Button>(font); b->init(x, y, w, h, lbl, danger); b->onClick = act; buttons.push_back(std::move(b));
    }
    void addInp(float x, float y, float w, float h, std::string hint, bool isPass = false) {
        auto i = std::make_unique<InputField>(font); i->init(x, y, w, h, hint, isPass); inputs.push_back(std::move(i));
    }

    void buildUI() {
        switch (currentScreen) {
        case Screen::MAIN_MENU:
            addBtn(362, 260, 300, 48, "Patient Login", [this]() { goTo(Screen::PATIENT_LOGIN); });
            addBtn(362, 320, 300, 48, "Doctor Login", [this]() { goTo(Screen::DOCTOR_LOGIN); });
            addBtn(362, 380, 300, 48, "Admin Login", [this]() { goTo(Screen::ADMIN_LOGIN); });
            addBtn(362, 440, 300, 48, "Register as Patient", [this]() { goTo(Screen::PATIENT_REGISTER); });
            addBtn(362, 510, 300, 48, "Exit", []() { exit(0); }, true);
            break;
        case Screen::PATIENT_LOGIN: buildLoginScreen(1); break;
        case Screen::DOCTOR_LOGIN: buildLoginScreen(2); break;
        case Screen::ADMIN_LOGIN: buildLoginScreen(3); break;
        case Screen::PATIENT_REGISTER: buildRegisterScreen(); break;
        case Screen::PATIENT_DASHBOARD: buildPatientDash(); break;
        case Screen::DOCTOR_DASHBOARD: buildDoctorDash(); break;
        case Screen::ADMIN_DASHBOARD: buildAdminDash(); break;
        case Screen::BOOK_APPOINTMENT: buildBookAppt(); break;
        case Screen::VIEW_APPOINTMENTS: buildViewAppts(); break;
        case Screen::VIEW_PRESCRIPTIONS: buildViewPrescrips(); break;
        case Screen::PAY_BILL: buildPayBill(); break;
        case Screen::ADD_BALANCE: buildAddBalance(); break;
        case Screen::CANCEL_APPOINTMENT: buildCancelAppt(); break;
        case Screen::ADMIN_ADD_DOCTOR: buildAdminAddDoctor(); break;
        case Screen::ADMIN_VIEW_PATIENTS: buildAdminViewPatients(); break;
        case Screen::ADMIN_VIEW_APPOINTMENTS: buildAdminViewAppts(); break;
        case Screen::ADMIN_REVENUE: buildAdminRevenue(); break;
        case Screen::ADMIN_DISCHARGE: buildAdminDischarge(); break;
        case Screen::ADMIN_VIEW_LOGS: buildAdminViewLogs(); break;
        case Screen::DOCTOR_VIEW_SCHEDULE: buildDoctorSchedule(); break;
        case Screen::DOCTOR_UPDATE_STATUS: buildDoctorUpdate(); break;
        case Screen::DOCTOR_WRITE_PRESCRIPTION: buildDoctorPrescription(); break;
        default: break;
        }
    }

    void buildLoginScreen(int role) {
        addInp(362, 300, 300, 44, "Enter ID (numbers)"); addInp(362, 360, 300, 44, "Password", true);
        addBtn(362, 425, 300, 46, "Login", [this, role]() { doLogin(role); });
        addBtn(362, 485, 300, 40, "< Back", [this]() { goTo(Screen::MAIN_MENU); });
    }

    void doLogin(int role) {
        if (inputs[0]->value.empty() || inputs[1]->value.empty()) { statusMsg = "Fill all fields."; return; }
        int id = 0; try { id = std::stoi(inputs[0]->value); }
        catch (...) { statusMsg = "ID must be a number."; return; }

        std::string pStr = inputs[1]->value; while (!pStr.empty() && pStr.back() == ' ') pStr.pop_back();
        const char* pass = pStr.c_str();

        if (role == 1) {
            loggedPatient = patients.findByID(id);
            if (loggedPatient && strcmp(loggedPatient->getPassword(), pass) == 0) {
                failedAttempts = 0; toast->show("Welcome, " + std::string(loggedPatient->getName()) + "!"); goTo(Screen::PATIENT_DASHBOARD);
            }
            else loginFailed(id, "Patient");
        }
        else if (role == 2) {
            loggedDoctor = doctors.findByID(id);
            if (loggedDoctor && strcmp(loggedDoctor->getPassword(), pass) == 0) {
                failedAttempts = 0; toast->show("Welcome, Dr. " + std::string(loggedDoctor->getName()) + "!"); goTo(Screen::DOCTOR_DASHBOARD);
            }
            else loginFailed(id, "Doctor");
        }
        else {
            if (adminAccount.getId() == id && strcmp(adminAccount.getPassword(), pass) == 0) {
                failedAttempts = 0; toast->show("Admin access granted."); goTo(Screen::ADMIN_DASHBOARD);
            }
            else loginFailed(id, "Admin");
        }
    }

    void loginFailed(int id, const char* role) {
        failedAttempts++; inputs[1]->value.clear();
        statusMsg = "Invalid credentials! Attempts left: " + std::to_string(3 - failedAttempts);
        time_t now = time(0); char* dt = ctime(&now); if (dt[strlen(dt) - 1] == '\n') dt[strlen(dt) - 1] = '\0';
        FileHandler::logSecurityEvent(dt, role, id, "FAILED");
        if (failedAttempts >= 3) statusMsg = "ACCOUNT LOCKED. Restart App.";
    }

    void buildRegisterScreen() {
        addInp(362, 230, 300, 40, "Full Name"); addInp(362, 280, 140, 40, "Age");
        addInp(512, 280, 150, 40, "Gender (M/F)"); addInp(362, 330, 300, 40, "Contact (11 digits)");
        addInp(362, 380, 300, 40, "Password (min 6)", true);
        addBtn(362, 435, 300, 46, "Register", [this]() { doRegister(); });
        addBtn(362, 493, 300, 38, "< Back", [this]() { goTo(Screen::MAIN_MENU); });
    }

    void doRegister() {
        std::string n = inputs[0]->value, a = inputs[1]->value, g = inputs[2]->value, c = inputs[3]->value, p = inputs[4]->value;
        if (n.empty() || a.empty() || g.empty()) { statusMsg = "All fields required."; return; }
        if (!Validator::validateContact(c.c_str())) { statusMsg = "Contact must be 11 digits."; return; }
        if (!Validator::validatePassword(p.c_str())) { statusMsg = "Password min 6 chars."; return; }

        int id = patients.size() + 101;
        Patient pat; pat.setData(id, n.c_str(), std::stoi(a), g[0], c.c_str(), p.c_str(), 0.0f);
        patients.add(pat); FileHandler::updatePatientsFile(patients);
        toast->show("Registration Successful! ID: " + std::to_string(id)); goTo(Screen::PATIENT_LOGIN);
    }

    void buildPatientDash() {
        addBtn(100, 280, 380, 58, "Book Appointment", [this]() { goTo(Screen::BOOK_APPOINTMENT); });
        addBtn(520, 280, 380, 58, "View My Appointments", [this]() { goTo(Screen::VIEW_APPOINTMENTS); });
        addBtn(100, 360, 380, 58, "View Prescriptions", [this]() { goTo(Screen::VIEW_PRESCRIPTIONS); });
        addBtn(520, 360, 380, 58, "Pay Bill", [this]() { goTo(Screen::PAY_BILL); });
        addBtn(100, 440, 380, 58, "Add Balance (Top-up)", [this]() { goTo(Screen::ADD_BALANCE); });
        addBtn(520, 440, 380, 58, "Cancel Appointment", [this]() { goTo(Screen::CANCEL_APPOINTMENT); });
        addBtn(362, 540, 300, 44, "Logout", [this]() { loggedPatient = nullptr; goTo(Screen::MAIN_MENU); }, true);
    }

    void buildDoctorDash() {
        addBtn(312, 280, 400, 56, "View Today's Schedule", [this]() { goTo(Screen::DOCTOR_VIEW_SCHEDULE); });
        addBtn(312, 348, 400, 56, "Update Appointment Status", [this]() { goTo(Screen::DOCTOR_UPDATE_STATUS); });
        addBtn(312, 416, 400, 56, "Write Prescription", [this]() { goTo(Screen::DOCTOR_WRITE_PRESCRIPTION); });
        addBtn(362, 510, 300, 44, "Logout", [this]() { loggedDoctor = nullptr; goTo(Screen::MAIN_MENU); }, true);
    }

    void buildAdminDash() {
        addBtn(60, 240, 300, 60, "Add New Doctor", [this]() { goTo(Screen::ADMIN_ADD_DOCTOR); });
        addBtn(400, 240, 300, 60, "View All Patients", [this]() { goTo(Screen::ADMIN_VIEW_PATIENTS); });
        addBtn(740, 240, 300, 60, "View All Appointments", [this]() { goTo(Screen::ADMIN_VIEW_APPOINTMENTS); });
        addBtn(60, 324, 300, 60, "Daily Revenue Report", [this]() { goTo(Screen::ADMIN_REVENUE); });
        addBtn(400, 324, 300, 60, "Discharge Patient", [this]() { goTo(Screen::ADMIN_DISCHARGE); });

        // Security Logs Button!
        addBtn(740, 324, 300, 60, "View Security Logs", [this]() { goTo(Screen::ADMIN_VIEW_LOGS); }, true);

        addBtn(362, 530, 300, 44, "Logout", [this]() { goTo(Screen::MAIN_MENU); }, true);
    }

    // ─────────────────────────────────────────────
    // FULLY INTEGRATED LOGIC METHODS
    // ─────────────────────────────────────────────

    void buildBookAppt() {
        addInp(80, 100, 320, 44, "Search Specialization");
        addBtn(420, 100, 160, 44, "Search Doctors", [this]() {
            std::string spec = inputs[0]->value; std::vector<std::string> rows;
            for (int i = 0; i < doctors.size(); i++) {
                if (spec.empty() || strcasecmp(spec.c_str(), doctors[i].getSpecialization()) == 0) {
                    rows.push_back("ID: " + std::to_string(doctors[i].getId()) + " | Dr. " + doctors[i].getName() + " | Fee: PKR " + std::to_string((int)doctors[i].getFee()));
                }
            }
            listView.setItems(rows);
            if (rows.empty()) statusMsg = "No doctors found."; else statusMsg.clear();
            });

        listView.init(80, 160, 860, 220, font);

        addInp(80, 410, 200, 44, "Enter Doctor ID");
        addInp(300, 410, 240, 44, "Date (DD-MM-YYYY)");
        addInp(560, 410, 200, 44, "Time (e.g. 10:00)");

        addBtn(780, 410, 160, 44, "Book Appointment", [this]() {
            if (inputs[1]->value.empty() || inputs[2]->value.empty() || inputs[3]->value.empty()) { toast->show("Fill all fields!", false); return; }

            if (!Validator::validateDate(inputs[2]->value.c_str())) { toast->show("Invalid date! Use DD-MM-YYYY", false); return; }

            int dID = 0; try { dID = std::stoi(inputs[1]->value); }
            catch (...) { toast->show("Doctor ID must be a number.", false); return; }
            Doctor* selectedDoc = doctors.findByID(dID);
            if (!selectedDoc) { toast->show("Doctor not found.", false); return; }

            bool taken = false;
            for (int i = 0; i < appointments.size(); i++) {
                if (appointments[i].getDoctorId() == dID && strcmp(appointments[i].getDate(), inputs[2]->value.c_str()) == 0 &&
                    strcmp(appointments[i].getTimeSlot(), inputs[3]->value.c_str()) == 0 && strcmp(appointments[i].getStatus(), "cancelled") != 0) {
                    taken = true; break;
                }
            }
            if (taken) { toast->show("Error: This time slot is already booked!", false); return; }

            if (loggedPatient->getBalance() < selectedDoc->getFee()) { toast->show("Insufficient funds! Fee: PKR " + std::to_string((int)selectedDoc->getFee()), false); return; }

            *loggedPatient -= selectedDoc->getFee();
            FileHandler::updatePatientsFile(patients);

            int newId = appointments.size() > 0 ? appointments[appointments.size() - 1].getId() + 1 : 5001;
            Appointment a;
            a.setData(newId, loggedPatient->getId(), dID, inputs[2]->value.c_str(), inputs[3]->value.c_str(), "pending");
            appointments.add(a);

            FileHandler::saveNewAppointment(a, loggedPatient->getId(), dID, selectedDoc->getFee());

            toast->show("Success! Appt ID: " + std::to_string(newId) + " | Bill Generated.");
            for (int i = 1; i <= 3; i++) inputs[i]->value.clear();
            });

        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::PATIENT_DASHBOARD); });
    }

    void buildViewAppts() {
        std::vector<std::string> rows;
        for (int i = 0; i < appointments.size(); i++) {
            if (appointments[i].getPatientId() == loggedPatient->getId()) {
                rows.push_back("ApptID: " + std::to_string(appointments[i].getId()) + " | Date: " + appointments[i].getDate() + " | Slot: " + appointments[i].getTimeSlot() + " [" + appointments[i].getStatus() + "]");
            }
        }
        listView.init(80, 120, 860, 480, font); listView.setItems(rows);
        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::PATIENT_DASHBOARD); });
    }

    void buildViewPrescrips() {
        listView.init(80, 120, 860, 480, font); std::vector<std::string> rows;
        std::ifstream file("prescriptions.txt");
        if (file.is_open()) {
            std::string line;
            while (std::getline(file, line)) {
                size_t p1 = line.find("ApptID:"), p2 = line.find("|Meds:"), p3 = line.find("|Notes:");
                if (p1 != std::string::npos && p2 != std::string::npos) {
                    int apptID = std::stoi(line.substr(p1 + 7, p2 - (p1 + 7)));
                    Appointment* a = appointments.findByID(apptID);
                    if (a && a->getPatientId() == loggedPatient->getId()) {
                        rows.push_back("Appt#" + std::to_string(apptID) + " | Meds: " + line.substr(p2 + 6, p3 - (p2 + 6)));
                    }
                }
            } file.close();
        }
        listView.setItems(rows);
        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::PATIENT_DASHBOARD); });
    }

    void buildPayBill() {
        addInp(312, 300, 400, 44, "Enter Bill ID");
        addBtn(362, 360, 300, 46, "Pay Now", [this]() {
            if (inputs[0]->value.empty()) return;
            int bID = std::stoi(inputs[0]->value);
            std::ostringstream oss; std::streambuf* old = std::cout.rdbuf(oss.rdbuf());

            FileHandler::payBill(loggedPatient->getId(), bID, patients);

            std::cout.rdbuf(old); toast->show(oss.str()); inputs[0]->value.clear();
            });
        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::PATIENT_DASHBOARD); });
    }

    void buildAddBalance() {
        addInp(312, 300, 400, 44, "Amount (PKR)");
        addBtn(362, 360, 300, 46, "Add to Wallet", [this]() {
            if (inputs[0]->value.empty()) { toast->show("Enter an amount.", false); return; }
            try {
                float amt = std::stof(inputs[0]->value);
                if (amt <= 0) { toast->show("Amount must be > 0", false); return; }

                *loggedPatient += amt;
                FileHandler::updatePatientsFile(patients);

                toast->show("Balance Updated! New: PKR " + std::to_string((int)loggedPatient->getBalance()));
                inputs[0]->value.clear();
            }
            catch (...) { toast->show("Numbers only!", false); inputs[0]->value.clear(); }
            });
        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::PATIENT_DASHBOARD); });
    }

    void buildCancelAppt() {
        addInp(312, 300, 400, 44, "Appointment ID");
        addBtn(362, 360, 300, 46, "Cancel Appointment", [this]() {
            if (inputs[0]->value.empty()) return; int aID = std::stoi(inputs[0]->value);
            Appointment* a = appointments.findByID(aID);
            if (a && a->getPatientId() == loggedPatient->getId()) {
                a->setData(a->getId(), a->getPatientId(), a->getDoctorId(), a->getDate(), a->getTimeSlot(), "cancelled");
                FileHandler::updateAppointmentsFile(appointments);
                toast->show("Appointment Cancelled.");
            }
            else toast->show("Invalid Appointment.", false);
            }, true);
        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::PATIENT_DASHBOARD); });
    }

    void buildAdminAddDoctor() {
        addInp(120, 110, 340, 40, "Doctor ID"); addInp(490, 110, 340, 40, "Full Name");
        addInp(120, 162, 340, 40, "Specialization"); addInp(490, 162, 340, 40, "Contact");
        addInp(120, 214, 340, 40, "Password", true); addInp(490, 214, 340, 40, "Fee");
        addBtn(362, 340, 300, 48, "Add Doctor", [this]() {
            if (!Validator::validateContact(inputs[3]->value.c_str())) { toast->show("Contact must be 11 digits.", false); return; }
            Doctor d; d.setData(std::stoi(inputs[0]->value), inputs[1]->value.c_str(), inputs[2]->value.c_str(), inputs[3]->value.c_str(), inputs[4]->value.c_str(), std::stof(inputs[5]->value));
            doctors.add(d); FileHandler::saveDoctorToFile(d); toast->show("Doctor Added!");
            for (auto& i : inputs) i->value.clear();
            });
        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::ADMIN_DASHBOARD); });
    }

    void buildAdminViewPatients() {
        std::vector<std::string> rows;
        for (int i = 0; i < patients.size(); i++) rows.push_back("ID: " + std::to_string(patients[i].getId()) + " | " + patients[i].getName() + " | Bal: PKR " + std::to_string((int)patients[i].getBalance()));
        listView.init(80, 100, 860, 520, font); listView.setItems(rows);
        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::ADMIN_DASHBOARD); });
    }

    void buildAdminViewAppts() {
        std::vector<std::string> rows;
        for (int i = 0; i < appointments.size(); i++) rows.push_back("ApptID: " + std::to_string(appointments[i].getId()) + " | Doc: " + std::to_string(appointments[i].getDoctorId()) + " [" + appointments[i].getStatus() + "]");
        listView.init(80, 100, 860, 520, font); listView.setItems(rows);
        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::ADMIN_DASHBOARD); });
    }

    void buildAdminRevenue() {
        addInp(312, 280, 400, 44, "Date (DD-MM-YYYY)");
        addBtn(362, 340, 300, 46, "Calculate", [this]() {
            float rev = FileHandler::calculateDailyRevenue(inputs[0]->value.c_str());
            toast->show("Total Revenue: PKR " + std::to_string((int)rev));
            });
        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::ADMIN_DASHBOARD); });
    }

    void buildAdminDischarge() {
        addInp(312, 280, 400, 44, "Patient ID");
        addBtn(362, 340, 300, 46, "Discharge", [this]() {
            int pid = std::stoi(inputs[0]->value);
            Patient* p = patients.findByID(pid);
            if (p) {
                std::ofstream dFile("discharged_patients.txt", std::ios::app);
                if (dFile.is_open()) {
                    time_t now = time(0); char* dt = ctime(&now); if (dt[strlen(dt) - 1] == '\n') dt[strlen(dt) - 1] = '\0';
                    dFile << "ID:" << p->getId() << " | Name:" << p->getName() << " | Discharged on: " << dt << "\n";
                    dFile.close();
                }
                patients.removeByID(pid); FileHandler::updatePatientsFile(patients); toast->show("Patient Discharged.");
            }
            else toast->show("ID not found.", false);
            }, true);
        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::ADMIN_DASHBOARD); });
    }

    void buildAdminViewLogs() {
        std::vector<std::string> rows;
        std::ifstream file("security_log.txt");

        if (file.is_open()) {
            std::string line;
            while (std::getline(file, line)) {
                if (line.empty()) continue;
                size_t pos;
                while ((pos = line.find(',')) != std::string::npos) {
                    line.replace(pos, 1, "   |   ");
                }
                rows.push_back(line);
            }
            file.close();
        }

        if (rows.empty()) {
            rows.push_back("System Secure: No failed logins recorded.");
        }
        else {
            std::reverse(rows.begin(), rows.end());
        }

        listView.init(80, 100, 860, 520, font);
        listView.setItems(rows);

        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::ADMIN_DASHBOARD); });
    }

    void buildDoctorSchedule() {
        std::vector<std::string> rows;
        for (int i = 0; i < appointments.size(); i++) if (appointments[i].getDoctorId() == loggedDoctor->getId()) rows.push_back("Appt:" + std::to_string(appointments[i].getId()) + " Slot:" + appointments[i].getTimeSlot() + " [" + appointments[i].getStatus() + "]");
        listView.init(80, 100, 860, 480, font); listView.setItems(rows);
        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::DOCTOR_DASHBOARD); });
    }

    void buildDoctorUpdate() {
        addInp(312, 220, 400, 44, "Appointment ID");
        auto upd = [&](std::string s) {
            if (inputs[0]->value.empty()) return; int id = std::stoi(inputs[0]->value);
            Appointment* a = appointments.findByID(id);
            if (a && a->getDoctorId() == loggedDoctor->getId()) {
                a->setData(a->getId(), a->getPatientId(), a->getDoctorId(), a->getDate(), a->getTimeSlot(), s.c_str());
                FileHandler::updateAppointmentsFile(appointments); toast->show("Status Updated!");
            }
            else toast->show("Invalid Appointment.", false);
            };
        addBtn(362, 280, 300, 44, "Mark: Completed", [upd]() { upd("completed"); });
        addBtn(362, 336, 300, 44, "Mark: No-Show", [upd]() { upd("no-show"); });
        addBtn(362, 392, 300, 44, "Mark: Cancelled", [upd]() { upd("cancelled"); }, true);
        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::DOCTOR_DASHBOARD); });
    }

    void buildDoctorPrescription() {
        addInp(120, 160, 200, 44, "Appointment ID"); addInp(120, 220, 760, 44, "Medicines"); addInp(120, 280, 760, 44, "Instructions");
        addBtn(362, 340, 300, 46, "Save Prescription", [this]() {
            int id = std::stoi(inputs[0]->value); Appointment* a = appointments.findByID(id);
            if (a && strcmp(a->getStatus(), "completed") == 0) {
                std::ofstream f("prescriptions.txt", std::ios::app);
                if (f.is_open()) { f << "ApptID:" << id << "|Meds:" << inputs[1]->value << "|Notes:" << inputs[2]->value << "\n"; f.close(); }
                toast->show("Prescription Saved."); for (auto& i : inputs) i->value.clear();
            }
            else toast->show("Appt must be completed.", false);
            });
        addBtn(30, 660, 120, 38, "< Back", [this]() { goTo(Screen::DOCTOR_DASHBOARD); });
    }

    // ─────────────────────────────────────────────
    // RENDER HELPER
    // ─────────────────────────────────────────────
    void drawScreen(sf::RenderWindow& win) {
        auto drawHead = [&](const std::string& t, float x, float y, int s, sf::Color c = Palette::ACCENT) {
            sf::Text tx(font, t, s); tx.setFillColor(c); tx.setPosition({ x, y }); win.draw(tx);
            };
        auto drawPan = [&](float w, float h) {
            sf::RectangleShape p({ w, h }); p.setFillColor(Palette::PANEL); p.setOutlineThickness(1.5f); p.setOutlineColor(Palette::DIVIDER); win.draw(p);
            };

        if (currentScreen == Screen::MAIN_MENU) {
            drawHead("MediCore HMS", 362, 120, 52); drawHead("SFML 3.0 Edition", 362, 182, 16, Palette::TEXT_DIM);
            sf::RectangleShape sb({ 4, 720 }); sb.setFillColor(Palette::ACCENT); win.draw(sb);
        }
        else if (currentScreen == Screen::PATIENT_DASHBOARD && loggedPatient) {
            drawPan(1024, 70); drawHead("Patient Dashboard", 30, 15, 26);
            drawHead("Welcome, " + std::string(loggedPatient->getName()) + " | Bal: PKR " + std::to_string((int)loggedPatient->getBalance()), 30, 48, 13, Palette::TEXT_DIM);
        }
        else if (currentScreen == Screen::DOCTOR_DASHBOARD && loggedDoctor) {
            drawPan(1024, 70); drawHead("Doctor Dashboard", 30, 15, 26);
            drawHead("Dr. " + std::string(loggedDoctor->getName()) + " | " + loggedDoctor->getSpecialization(), 30, 48, 13, Palette::TEXT_DIM);
        }
        else if (currentScreen == Screen::ADMIN_DASHBOARD) {
            drawPan(1024, 70); drawHead("Admin Control Panel", 30, 15, 26);
        }
        else { drawPan(1024, 70); drawHead("MediCore Form", 30, 15, 26); }

        if (!statusMsg.empty() && currentScreen != Screen::MAIN_MENU) drawHead(statusMsg, 362, 540, 14, Palette::BTN_DANGER);
        for (const auto& i : inputs) i->draw(win);
        listView.draw(win);
        for (const auto& b : buttons) b->draw(win);
    }
};