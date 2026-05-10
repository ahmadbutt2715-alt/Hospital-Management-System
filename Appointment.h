#include<iostream>
#include<string>
#include<fstream>
#include<sstream>
#include<iomanip>
using namespace std;

class Appointment {
public:
    string pFILE = "data/patients.txt";
    string dFILE = "data/doctors.txt";
    string appFILE = "data/appointments.txt";

    bool validPatient (int pId) {
        ifstream in;
        in.open(pFILE);
        int id;
        string data;
        stringstream s; 
        while (getline(in, data)) {
            s.clear();
            s.str(data);
            s >> id; 

            if(pId == id) {
                in.close();
                return true;
            }    
        }
        in.close();
        cout << "Patient does not exist !" << endl;
        return false;
    }
 
    bool validDoctor (int dId) {
        ifstream in;
        in.open(dFILE);
        int id;
        string data;
        stringstream s;
        while (getline(in, data)) {
            s.clear();
            s.str(data);
            s >> id;

            if(dId == id) {
                in.close();
                return true;
            }    
        }
        in.close();
        cout << "Doctor does not exist !" << endl;
        return false;
    }

    void bookAppointment () {
        int pId, dId;
        string appDate;
        cout << "Enter doctor id: ";
        cin >> dId;
        cout << "Enter patient id: ";
        cin >> pId;
        
        // validating doctor and patient
        if (validDoctor(dId) && validPatient(pId)) {
            cout << "Enter appointment date (YYYY-MM-DD): ";
            cin >> appDate;

            // checkind doctor availability
            string data, idStr, date;
            stringstream s;
            ifstream in(appFILE);
            while(getline(in, data)) {
                s.clear();
                s.str(data);
                getline(s, idStr, ',');
                getline(s, date, ',');
                getline(s, date, ',');  //as date is on 3rd position
                int id = stoi(idStr);

                if(id == dId && date == appDate) {
                    cout << "Doctor not available on this date !" << endl;
                    cout << "Unable to book appointment !" << endl;
                    return;
                }
            }
            
            // booking appointment
            ofstream out(appFILE, ios :: app);
            out << dId << "," << pId << "," << appDate << "\n";
            out.close();
            cout << "Appointment booked !" << endl;
        } else {
            cout << "Unable to book appointment !" << endl;
        }
    }

    void viewAppointments () {
        ifstream in;
        in.open(appFILE);
        if(in) {
            cout << "+-----------+------------+------------------+" << endl;
            cout << "| Doctor Id | Patient Id | Appointment Date |" << endl;    // 11, 12, 18
            cout << "+-----------+------------+------------------+" << endl;

            string data;
            stringstream s;
            string pId, dId, appDate;
            while(getline(in, data)) {
                s.clear();
                s.str(data);    // get a row from file 

                getline(s, dId, ',');
                getline(s, pId, ',');        // separating columns from row 
                getline(s, appDate, ',');

                cout << "| " << left << setw(9) << dId << " |";
                cout << " " << left << setw(10) << pId << " |";
                cout << " " << left << setw(16) << appDate << " |" << endl;
            }
            cout << "+-----------+------------+------------------+" << endl << endl;
            in.close();
        } else {
            cout << "No recort to find yet !" << endl;
        }
    }
};