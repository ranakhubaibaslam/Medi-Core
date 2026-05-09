#define _CRT_SECURE_NO_WARNINGS
#include "HospitalLogic.h"
#include "GUIHandler.h"

int main() {
    // ── Storage objects (same as your original logic) ──────────────────────
    Storage<Patient>     patientList;
    Storage<Doctor>      doctorList;
    Storage<Appointment> appointmentList;
    Admin                hospitalAdmin;

    // Default admin in case admin.txt is missing
    hospitalAdmin.setData(1, "Admin", "admin123");

    // Load all data from files (existing FileHandler)
    FileHandler::loadPatients(patientList);
    FileHandler::loadDoctors(doctorList);
    FileHandler::loadAppointments(appointmentList);
    FileHandler::loadAdmin(hospitalAdmin);

    // ── Hand control to the GUI layer ─────────────────────────────────────
    // GUIHandler handles the SFML 3.0 window loop internally
    GUIHandler gui(patientList, doctorList, appointmentList, hospitalAdmin);

    gui.run();   // This will now use the 3.0 logic we put in GUIHandler.h

    return 0;
}