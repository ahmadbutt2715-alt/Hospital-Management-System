#include<iostream>
#include<conio.h>
#include<exception>
#include <limits>
#include"Patient.h"
#include"Doctor.h"
#include"Appointment.h"
#include"Pharmacy.h"
using namespace std;

int main () {
    Patient p;
    Doctor d;
    Appointment a;
    Pharmacy py;

    int choice;
    do {
        cout << ".................................................." << endl;
        cout << "HOSPITAL MANAGEMENT SYSTEM" << endl << endl;
        cout << " 1. Add Patient" << endl;
        cout << " 2. View all Patients" << endl;
        cout << " 3. Check Patient" << endl;
        cout << " 4. Add Doctor (password required)" << endl;
        cout << " 5. View all Doctors (password required)" << endl;
        cout << " 6. Check Doctor" << endl;
        cout << " 7. Book Appointment" << endl;
        cout << " 8. View all Appointments" << endl;
        cout << " 9. Add Medicine" << endl;
        cout << "10. Update Medicine" << endl;
        cout << "11. View all Medicines" << endl << endl;
        cout << "99. Quite" << endl;
        cout << ".................................................." << endl << endl;

        try {
            cout << "Enter your choice: ";
            cin >> choice;
            if(cin.fail()) {
                cin.clear();    // clear error flags
                cin.ignore(numeric_limits<streamsize>::max(), '\n');    // discard invalid input, lib limits
                throw runtime_error("Please enter a number !");
            }
        } catch (const runtime_error &e) {
            cout << e.what() << endl;
            cout << "Press any key to see the menue again... ";
            getch();
            cout << endl;
            continue;   // skip rest of loop and re-show menu
        }

        switch(choice) {
            case 1:
                p.addPatient();
                cout << "Press any key to continue... ";
                getch();
                cout << endl;
                break;
            case 2:
                p.viewPatients();
                cout << "Press any key to continue... ";
                getch();
                cout << endl;
                break;
            case 3:
                p.checkPatient();
                cout << "Press any key to continue... ";
                getch();
                cout << endl;
                break;
            case 4:
                d.addDoctor();
                cout << "Press any key to continue... ";
                getch();
                cout << endl;
                break;
            case 5:
                d.viewDoctors();
                cout << "Press any key to continue... ";
                getch();
                cout << endl;
                break;
            case 6:
                d.checkDoctor();
                cout << "Press any key to continue... ";
                getch();
                cout << endl;
                break;
            case 7:
                a.bookAppointment();
                cout << "Press any key to continue... ";
                getch();
                cout << endl;
                break;
            case 8:
                a.viewAppointments();
                cout << "Press any key to continue... ";
                getch();
                cout << endl;
                break;
            case 9:
                py.addMedicine();
                cout << "Press any key to continue... ";
                getch();
                cout << endl;
                break;
            case 10:
                py.updateMedicine();
                cout << "Press any key to continue... ";
                getch();
                cout << endl;
                break;
            case 11:
                py.viewAllMedicines();
                cout << "Press any key to continue... ";
                getch();
                cout << endl;
                break;
            case 99:
                cout << "Quit Successfully !" << endl;
                break;
            default:
                cout << "Plz choose a valid option ! " << endl;
                cout << "Press any key to see the menue again... ";
                getch();
                cout << endl << endl;
        }
    } while (choice != 99);


    return 0;
}