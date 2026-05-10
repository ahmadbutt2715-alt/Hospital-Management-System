#include<iostream>
#include<string>
#include<fstream>
#include<sstream>
#include<iomanip>
using namespace std;

class Doctor {
public:
    string dFILE = "data/doctors.txt";

    void addDoctor () {
        string pass = "1234";
        string userPass;
        cout << "Enter your password: ";
        cin >> userPass;
        if (userPass == pass) {
            cin.ignore();   // ignore newline character cause in main while function call
            string name;
            cout << "Enter doctor name: ";
            getline(cin, name);

            string specialization;
            cout << "Enter doctor specialization: ";
            getline(cin, specialization);


            // making id for new doctor
            string line, lastLine = "0";
            int lastId = 0;
            ifstream in(dFILE);
            while(getline(in, line)) {
                if(!line.empty()) {
                    lastLine = line;
                }
            }
            in.close();
            stringstream s(lastLine);
            s >> lastId;
            int newId = lastId + 1;

            // writing data into file
            ofstream out(dFILE, ios :: app);   // open in append mode to save file from truncate
            out << newId << "," << name << "," << specialization << "\n"; 
            out.close();

            cout << "Doctor added successfully !" << endl << endl;
        } else {
            cout << "Wrong password !" << endl;
        }
    }   

    void viewDoctors () {
        string pass = "1234";
        string userPass;
        cout << "Enter your password: ";
        cin >> userPass;

        if (userPass == pass) {
            ifstream in;
            in.open(dFILE);
            if (in) {
                cout << "+------------+-------------------------+-------------------+" << endl;
                cout << "| Doctor Id  | Name                    | Specialization    |" << endl;    // 12, 25, 5, 19
                cout << "+------------+-------------------------+-------------------+" << endl;

                string data;
                stringstream s;
                string idStr, name, specialization;
                while(getline(in, data)) {
                    s.clear();
                    s.str(data);
                    getline(s, idStr, ',');
                    getline(s, name, ',');
                    getline(s, specialization, ',');

                    int id = stoi(idStr);


                    cout << "| " << left << setw(10) << id << " |";
                    cout << " " << left << setw(23) << name << " |";
                    cout << " " << left << setw(17) << specialization << " |" << endl;
                }
                cout << "+------------+-------------------------+-------------------+" << endl << endl;
                in.close();
            } else {
                cout << "No record to show yet !" << endl;
            }
        } else {
            cout << "Wrong password !" << endl;
        }
    }

    void checkDoctor () {
        ifstream in;
        in.open(dFILE);
        if (in) {
            int tarId;
            cout << "Enter doctor id to find: ";
            cin >> tarId;

            string idStr, name, specialization;
            string data;
            stringstream s;
            bool found = false;
            while (getline(in, data)) {
                s.clear();
                s.str(data);
                getline(s, idStr, ',');
                getline(s, name, ',');
                getline(s, specialization, ',');
                int id = stoi(idStr);

                if(tarId == id) {
                    found = true;
                    cout << "+------------+-------------------------+-------------------+" << endl;
                    cout << "| Doctor Id  | Name                    | Specialization    |" << endl;
                    cout << "+------------+-------------------------+-------------------+" << endl;

                    cout << "| " << left << setw(10) << id << " |";
                    cout << " " << left << setw(23) << name << " |";
                    cout << " " << left << setw(17) << specialization << " |" << endl;

                    cout << "+------------+-------------------------+-------------------+" << endl;
                } 
            }
            in.close();
            if(!found) {
            cout << "Doctor does not exist !" << endl;
            }
        } else {
            cout << "No recort to find yet !" << endl;
        }
    }
};